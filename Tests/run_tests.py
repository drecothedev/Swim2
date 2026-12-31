"""Run Swim CLI fixtures with only the Python standard library."""
import argparse
import json
import math
import subprocess
import sys
import tempfile
import time
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
SOURCE = HERE.parent / "Swim2"
SUITES = ("Integration", "Negative", "Regression")
STATES = ("passed", "failed", "xfail", "xpass", "skipped")


def git(*args):
    try:
        return subprocess.check_output(
            ["git", *args], cwd=HERE, stderr=subprocess.DEVNULL, text=True
        ).strip()
    except (OSError, subprocess.CalledProcessError):
        return None


def expectations(path):
    data = json.loads(path.with_suffix(".expected").read_text(encoding="utf-8"))
    if not isinstance(data, dict):
        raise ValueError("expected a JSON object")
    negative = path.relative_to(HERE).parts[0] == "Negative"
    keys = {"exit", "stderr"} if negative else {"output", "ast"}
    if not keys <= data.keys() or data.keys() - keys - {"known_stderr", "issue"}:
        raise ValueError(f"expected fields {sorted(keys)} and optional issue/known_stderr")
    if any(not isinstance(v, str) for k, v in data.items() if k != "exit"):
        raise ValueError("output and diagnostic fields must be strings")
    if negative and (type(data["exit"]) != int or not 1 <= data["exit"] <= 255
                     or not data["stderr"].strip()):
        raise ValueError("negative tests need a diagnostic and exit code 1..255")
    if "issue" in data or "known_stderr" in data:
        if not negative or not data.get("issue") or not data.get("known_stderr"):
            raise ValueError("expected failure requires issue and known_stderr")
    expected = dict(exit=0, stderr="", output="", ast=None)
    expected.update({k: data[k] for k in keys})
    return expected, data.get("issue"), data.get("known_stderr")


def run_case(path, timeout, built):
    start = time.monotonic()
    case = dict(name=path.relative_to(HERE).as_posix(), status="failed",
                expected=None, actual=None, reason="")
    try:
        if not built:
            case.update(status="skipped", reason="build failed")
            return case
        expected, issue, known = expectations(path)
        case.update(expected=expected, issue=issue)
        with tempfile.TemporaryDirectory() as directory:
            result = subprocess.run([str(SOURCE / "Swim"), str(path)], cwd=directory,
                                    capture_output=True, text=True, encoding="utf-8",
                                    timeout=timeout)
        output, marker, ast = result.stdout.partition("---AST---\n")
        actual = dict(exit=result.returncode, stderr=result.stderr,
                      output=output, ast=ast if marker else None)
        case["actual"] = actual
        differences = [k for k in expected if expected[k] != actual[k]]
        if result.returncode < 0:
            case["reason"] = f"terminated by signal {-result.returncode}"
        elif differences:
            case["reason"] = "mismatch in " + ", ".join(differences)
            if differences == ["stderr"] and actual["stderr"] == known:
                case.update(status="xfail", reason=issue)
        elif issue:
            case.update(status="xpass", reason=f"review resolved issue {issue}")
        else:
            case["status"] = "passed"
    except subprocess.TimeoutExpired as error:
        case.update(reason=f"timeout after {timeout}s", actual=dict(
            exit=None, stdout=(error.stdout or b"").decode(errors="replace"),
            stderr=(error.stderr or b"").decode(errors="replace")))
    except (OSError, ValueError) as error:
        case["reason"] = str(error)
    finally:
        case["seconds"] = round(time.monotonic() - start, 6)
    return case


def report(data):
    cases = data["tests"]
    counts = {s: sum(c["status"] == s for c in cases) for s in STATES}
    required = counts["passed"] + counts["failed"] + counts["xpass"]
    percent = round(100 * counts["passed"] / required, 2) if required else None
    data.update(total=len(cases), counts=counts, success_percent=percent)
    lines = [f"{key} = {value}" for key, value in data.items()
             if key not in ("tests", "build")]
    lines.append("build = " + json.dumps(data["build"]))
    if data["build"]["exit"] != 0:
        print("Build failed", data["build"]["stdout"], data["build"]["stderr"])
    for case in cases:
        line = (f"{case['status'].upper():7} {case['name']} "
                f"{case['seconds']:.6f}s {case['reason']}").rstrip()
        lines.append(line)
        if case["status"] not in ("passed", "skipped"):
            print(line)
        for key in ("expected", "actual"):
            detail = f"  {key} = {json.dumps(case[key], sort_keys=True)}"
            lines.append(detail)
            if case["status"] in ("failed", "xpass"):
                print(detail)
    directory = HERE / "Results"
    directory.mkdir(exist_ok=True)
    (directory / "latest.json").write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
    (directory / "latest.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    rate = f"{percent}%" if percent is not None else "N/A"
    print(f"{len(cases)} tests | " + " | ".join(f"{v} {k}" for k, v in counts.items())
          + f" | {rate} | {data['seconds']:.3f}s")
    return int(data["build"]["exit"] != 0 or counts["failed"] + counts["xpass"] > 0)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("category", nargs="?", default="", help="e.g. integration or Negative/Syntax")
    parser.add_argument("--timeout", type=float, default=5, help="seconds per program")
    args = parser.parse_args()
    if not math.isfinite(args.timeout) or args.timeout <= 0:
        parser.error("timeout must be positive and finite")
    paths = sorted(p for suite in SUITES for p in (HERE / suite).rglob("*.swim")
                   if not args.category or any(
                       args.category.lower() in (d.name.lower(), d.as_posix().lower())
                       for d in p.relative_to(HERE).parents))
    if not paths:
        parser.error("no tests matched")
    start = time.monotonic()
    status = git("status", "--porcelain")
    data = dict(timestamp=datetime.now(timezone.utc).isoformat(),
                branch=git("rev-parse", "--abbrev-ref", "HEAD"),
                commit=git("rev-parse", "HEAD"), dirty=None if status is None else bool(status),
                category=args.category or "all", timeout=args.timeout)
    try:
        build = subprocess.run(["make", "Swim"], cwd=SOURCE, capture_output=True,
                               text=True, errors="replace")
        data["build"] = dict(exit=build.returncode, stdout=build.stdout, stderr=build.stderr)
    except OSError as error:
        data["build"] = dict(exit=None, stdout="", stderr=str(error))
    data["tests"] = [run_case(path, args.timeout, data["build"]["exit"] == 0)
                     for path in paths]
    data["seconds"] = round(time.monotonic() - start, 6)
    return report(data)


if __name__ == "__main__":
    sys.exit(main())
