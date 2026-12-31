// Exercise the deployed CodeMirror editor and Run button in a fresh Chrome profile.
import { spawn } from "node:child_process";
import { mkdtempSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { once } from "node:events";

export const url = "https://drecothedev.github.io/swim-site/";

export async function withPages(check) {
    const profile = mkdtempSync(join(tmpdir(), "swim-qa-"));
    const chrome = spawn(process.env.CHROME || "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome",
        ["--headless", "--no-first-run", "--no-default-browser-check", "--remote-debugging-pipe",
         "--user-data-dir=" + profile, "about:blank"], { stdio: ["ignore", "ignore", "ignore", "pipe", "pipe"] });
    const closed = once(chrome, "close");
    let id = 0, buffer = "";
    const pending = new Map();
    chrome.stdio[4].setEncoding("utf8").on("data", chunk => {
        const messages = (buffer + chunk).split("\0");
        buffer = messages.pop();
        for (const message of messages) {
            const reply = JSON.parse(message);
            pending.get(reply.id)?.(reply);
        }
    });
    function send(method, params = {}, sessionId) {
        return new Promise((resolve, reject) => {
            const key = ++id;
            const timer = setTimeout(() => {
                pending.delete(key);
                reject(new Error("Chrome timeout: " + method));
            }, 20000);
            pending.set(key, reply => {
                clearTimeout(timer);
                pending.delete(key);
                if (reply.error) reject(new Error(reply.error.message));
                else resolve(reply.result);
            });
            chrome.stdio[3].write(JSON.stringify({ id: key, method, params, sessionId }) + "\0");
        });
    }
    try {
        await once(chrome, "spawn");
        const { targetId } = await send("Target.createTarget", { url: "about:blank" });
        const { sessionId } = await send("Target.attachToTarget", { targetId, flatten: true });
        const evaluate = async expression => {
            const reply = await send("Runtime.evaluate", { expression, awaitPromise: true, returnByValue: true }, sessionId);
            if (reply.exceptionDetails) throw new Error(reply.exceptionDetails.exception?.description || "Page evaluation failed");
            return reply.result.value;
        };
        await send("Page.navigate", { url }, sessionId);
        for (let i = 0; i < 100; i++) {
            await new Promise(resolve => setTimeout(resolve, 150));
            if (await evaluate('document.querySelector(".cm-content") !== null')) {
                return await check(source => evaluate('(' + runInEditor + ')(' + JSON.stringify(source) + ')'));
            }
        }
        throw new Error("Pages editor unavailable");
    } finally {
        chrome.kill();
        await closed;
        rmSync(profile, { recursive: true, force: true, maxRetries: 3 });
    }
}

async function runInEditor(source) {
    const button = document.getElementById("run");
    const hash = "#" + new URLSearchParams({ code: source });
    if (location.hash !== hash) {
        const changed = new Promise(resolve => window.addEventListener("hashchange", resolve, { once: true }));
        location.hash = hash;
        await changed;
    }
    button.click();
    while (button.disabled) await new Promise(resolve => setTimeout(resolve, 20));
    return { output: document.getElementById("output").textContent,
             error: document.getElementById("error").textContent || null };
}
