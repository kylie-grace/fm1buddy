"""Extract exact HAL functions and exercise them with host-only SDK stand-ins."""
import datetime
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
audit = Path(r"F:\ESP32Platform\audit\host-tests") / (datetime.datetime.now().strftime("%Y%m%d-%H%M%S") + "-fm1-return")
audit.mkdir(parents=True)
manifest = {"sources": {}, "functions": {}}
pieces = []
image_app_define = ""
for filename, name in [("src/s3/hal_s3.cpp", "launcherAvailable"), ("src/s3/main.cpp", "returnToLauncher")]:
    data = (root / filename).read_bytes()
    manifest["sources"][filename] = hashlib.sha256(data).hexdigest()
    text = data.decode().replace("\r\n", "\n")
    if filename.endswith("hal_s3.cpp"):
        image_app_define = re.search(r"^#define IMAGE_APP_AT[^\n]*", text, re.M).group()
    start = re.search(r"^(?:bool|const char\*) hal::" + name + r"\(", text, re.M).start()
    brace = text.index("{", start)
    depth = 0
    for token in re.finditer(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[{}]', text[brace:], re.S):
        if token.group() == "{": depth += 1
        elif token.group() == "}":
            depth -= 1
            if depth == 0:
                function = text[start:brace + token.end()]
                manifest["functions"][name] = hashlib.sha256(function.encode()).hexdigest()
                pieces.append(function)
                break
(audit / "launcher_return_functions.h").write_text(image_app_define + "\n" + "\n".join(pieces))
test = (root / "test/launcher_return_test.cpp").read_bytes()
(audit / "test.cpp").write_bytes(test)
manifest["test_sha256"] = hashlib.sha256(test).hexdigest()
manifest["runner_sha256"] = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()
(audit / "source-manifest.json").write_text(json.dumps(manifest, indent=2))
for case, managed, st7796 in [("standalone", 0, True), ("managed", 1, True), ("other-board", 1, False)]:
    flags = [f"/DFM1BUDDY_LAUNCHER_RETURN={managed}"] + (["/DST7796_DRIVER=1"] if st7796 else [])
    command = [sys.argv[1], "/nologo", "/std:c++17", "/EHsc", "/W4", "/WX", *flags, str(audit / "test.cpp"), "/Fo" + str(audit / f"{case}.obj"), "/Fe" + str(audit / f"{case}.exe"), "/link", "/INCREMENTAL:NO"]
    with (audit / f"build-{case}.log").open("wb") as log:
        code = subprocess.run(command, cwd=audit, stdout=log, stderr=subprocess.STDOUT).returncode
    if code:
        print((audit / f"build-{case}.log").read_text()); raise SystemExit(code)
    with (audit / f"run-{case}.log").open("wb") as log:
        code = subprocess.run([str(audit / f"{case}.exe")], stdout=log, stderr=subprocess.STDOUT).returncode
    if code:
        print((audit / f"run-{case}.log").read_text()); raise SystemExit(code)
(audit / "result.json").write_text(json.dumps({"managed":"passed", "standalone":"passed", "other_board":"passed", "hardware_tested":False}, indent=2))
print("Managed/standalone/other-board HAL host checks passed. Audit: " + str(audit))
