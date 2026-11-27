"""Compare the analyzer's outputs with checked-in regression snapshots."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
EXE = ROOT / ("fun.exe" if os.name == "nt" else "fun")
PHASES = ("lex", "parse", "type", "symbol")
CASES = [
    ("test_ok", "tests/test_ok", 0, ("Parsing successful", "Type checking successful")),
    ("test_lex", "tests/test_lex", 1, ("Lexical error",)),
    ("test_syntax", "tests/test_syntax", 1, ("Syntax error",)),
    ("test_type", "tests/test_type", 0, ("Parsing successful", "Type error")),
    ("test_empty", "tests/test_empty", 1, ("Lexical error",)),
    ("demo", "examples/demo", 0, ("Parsing successful", "Type checking successful")),
    ("sample", "examples/sample", 0, ("Parsing successful", "Type error")),
]


def check_case(name, source, exit_code, messages):
    errors = []
    with tempfile.TemporaryDirectory(prefix="the-o-") as directory:
        input_file = Path(directory) / Path(source).name
        shutil.copyfile(ROOT / source, input_file)
        result = subprocess.run(
            [str(EXE), str(input_file)], cwd=ROOT, capture_output=True,
            text=True, encoding="utf-8", errors="replace", timeout=20
        )
        if result.returncode != exit_code:
            errors.append(f"exit code {result.returncode}, expected {exit_code}")
        lines = result.stdout.splitlines()
        for message in messages:
            if message not in lines:
                errors.append(f"missing status: {message}")
        for phase in PHASES:
            expected_dir = ROOT / "tests" / "expected" / name
            expected_json = expected_dir / (phase + ".json")
            expected_text = expected_dir / (phase + ".txt")
            output = Path(str(input_file) + "_" + phase + ".json")
            if not output.is_file():
                errors.append(f"missing {phase} output")
                continue
            try:
                actual = output.read_text(encoding="utf-8")
                if expected_json.is_file():
                    matches = json.loads(actual) == json.loads(
                        expected_json.read_text(encoding="utf-8")
                    )
                else:
                    matches = actual.strip() == expected_text.read_text(
                        encoding="utf-8"
                    ).strip()
                if not matches:
                    errors.append(f"{phase} output differs from snapshot")
            except (OSError, ValueError) as exc:
                errors.append(f"{phase}: {exc}")
        if errors:
            print(f"FAIL {name}: {'; '.join(errors)}")
            print(result.stdout)
            if result.stderr:
                print(result.stderr)
            return False
    print(f"PASS {name} (4 output files)")
    return True


def main():
    if not EXE.is_file():
        print("Build the analyzer first using make or make.bat.")
        return 1
    passed = 0
    for case in CASES:
        try:
            passed += int(check_case(*case))
        except (OSError, subprocess.TimeoutExpired) as exc:
            print(f"FAIL {case[0]}: {exc}")
    print(f"{passed}/{len(CASES)} cases passed")
    return 0 if passed == len(CASES) else 1


if __name__ == "__main__":
    raise SystemExit(main())
