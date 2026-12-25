#!/usr/bin/env python3
"""Run the codec executable and compare the engine resource check with the tool."""
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile

check = runpy.run_path(str(Path(__file__).resolve().parents[1] /
                           "tools/utf8_resources.py"))["check"]
binary = Path(sys.argv[1]).resolve()
subprocess.run([str(binary)], check=True)
examples = [(b"", 1), ("Białystok Київ Δίκη\r\n".encode(), 2),
            (b"\xef\xbb\xbftext", -1), (b"# comment\n\n\xff", -3),
            (b"valid\n\0", -2), (b"ok\r\n\x1aignored", -2)]
for count in range(16380, 16389):
    prefix = b"x\n" + b"a" * (count - 2)
    for symbol in ("Ő", "雨", "😺"):
        encoded = symbol.encode()
        examples.append((prefix + encoded, 2))
        examples.append((prefix + encoded[:-1], -2))
        examples.append((prefix + encoded + b"\n\xc0\xaf", -3))

with tempfile.TemporaryDirectory() as directory:
    path = Path(directory) / "translation.txt"
    for data, line in examples:
        path.write_bytes(data)
        try:
            check(path, data)
            valid = True
        except ValueError:
            valid = False
        result = subprocess.run([str(binary), path.name], cwd=directory,
                                text=True, capture_output=True)
        assert valid == (line > 0), (line, data[-10:])
        assert result.returncode == int(not valid), (result, line)
        assert int(result.stdout.split()[0]) == abs(line), (result, line)
print(f"{len(examples)} resources checked by the engine reader and Python")
