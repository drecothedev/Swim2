import { execFileSync, spawnSync } from "node:child_process";
import { readFileSync, mkdirSync, writeFileSync } from "node:fs";
import { fileURLToPath, pathToFileURL } from "node:url";
import { join, resolve } from "node:path";
import { isDeepStrictEqual } from "node:util";
import { withPages, url } from "./pages.mjs";

const root = fileURLToPath(new URL("../../", import.meta.url));
const site = resolve(process.env.SWIM_SITE || join(root, "../SwimSite"));
const live = process.argv.includes("--live");
const read = path => readFileSync(path, "utf8");
const tests = [];
function add(name, source, output, error = null, known = null, browserOnly = false) {
    tests.push({ name, source, expected: { output, error }, known, browserOnly });
}
const undefinedName = name => "Swim error: Undefined variable '" + name + "'.";
add("A", "var x = 10\nprint(x)", "10\n");
add("B", "var x = 10\nvar y = 5\nprint(x + y)", "15\n");
add("C", "var x = 10\nvar y = 5\nvar result = x * y\nprint(result)", "50\n");
add("D", "var x = 3\nvar y = x + 4\nprint(y)", "7\n");
add("E", "var x = 5\nprint(x + 2 * 3)", "11\n");
add("F", "print(unknown)", "", undefinedName("unknown"));
add("G1", "var x = 10; print(x)", "10\n");
add("G2", "print(x)", "", undefinedName("x"));
add("H1", "print(2", "", "Swim error: Line 1: syntax error: Expects a ')' to close print statement.");
add("H2", "print(6 * 7)", "42\n");
const { examples } = await import(pathToFileURL(join(site, "examples.js")));
for (const item of examples) add(item.name, item.source, item.output, item.error);
for (const key of ["group_close", "print_open"]) {
    const base = join(root, "Tests/Negative/Syntax", key);
    const fixture = JSON.parse(read(base + ".expected"));
    add(fixture.issue || key, read(base + ".swim"), "", fixture.stderr.slice(0, -1),
        fixture.known_stderr?.slice(0, -1));
}
add("byte boundary", "print(1)".padEnd(65536), "1\n");
add("byte overflow", "print(1)".padEnd(65537), "", "Playground source exceeds 65536 UTF-8 bytes.", null, true);
const chain = n => "print(" + "-".repeat(n) + "1)";
add("token boundary and reset", chain(252) + ";" + chain(252), "1\n1\n");
add("token overflow", chain(253), "", "Line 1: playground limit of 256 tokens per statement exceeded.", null, true);
add("limit recovery", "print(8/2/2)", "2\n");

execFileSync("make", ["-C", join(root, "Swim2"), "Swim"], { stdio: "inherit" });
function native(source) {
    const r = spawnSync(join(root, "Swim2/Swim"), ["/dev/stdin"],
        { input: source, encoding: "utf8", timeout: 5000 });
    if (r.error || r.signal) throw r.error || new Error(r.signal);
    const [output, ast, extra] = r.stdout.split("---AST---\n");
    if (extra !== undefined || (r.status === 0 ? !ast || r.stderr :
        r.status !== 1 || ast !== undefined || !r.stderr.endsWith("\n"))) {
        throw new Error(JSON.stringify({ exit: r.status, stdout: r.stdout, stderr: r.stderr }));
    }
    return { output, error: r.status ? r.stderr.slice(0, -1) : null };
}

const results = {};
async function verify(target, run) {
    const rows = results[target] = [];
    for (const test of tests) {
        if (target === "native" && test.browserOnly) continue;
        const { name, source, expected, known } = test;
        let actual;
        try {
            actual = await run(source);
        } catch (error) {
            actual = { exception: String(error) };
        }
        let status = "failed";
        if (isDeepStrictEqual(actual, expected)) status = known ? "xpass" : "passed";
        else if (known && isDeepStrictEqual(actual, { output: "", error: known })) status = "xfail";
        rows.push({ name, expected, actual, status });
        if (status !== "passed") console.log(target, name, status, actual);
    }
    console.log(target, Object.fromEntries(["passed", "failed", "xfail", "xpass"].map(
        key => [key, rows.filter(row => row.status === key).length])));
}
await verify("native", native);
const modulePath = resolve(process.env.SWIM_MODULE || join(site, "public/wasm/swim.mjs"));
const { default: create } = await import(pathToFileURL(modulePath));
const runtime = await create();
await verify("wasm", source => runtime.runSwim(source));
if (live) await withPages(run => verify("pages", run));
const report = { timestamp: new Date().toISOString(), modulePath, sitePin: read(join(site, "SWIM_VERSION")).trim(),
    pages: live ? url : null, results };
mkdirSync(join(root, "Tests/Results"), { recursive: true });
writeFileSync(join(root, "Tests/Results/compatibility.json"), JSON.stringify(report, null, 2) + "\n");
if (Object.values(results).flat().some(row => ["failed", "xpass"].includes(row.status))) process.exitCode = 1;
