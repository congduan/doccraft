# Copyright 2026 The doccraft Authors. All Rights Reserved.
#
# SPDX-License-Identifier: MIT
#
# Full license text: see the LICENSE file in the repository root.

"""End-to-end XOR obfuscation regression."""

import pathlib
import subprocess
import sys
import tempfile
import zipfile


binary, plain, encrypted = sys.argv[1:]
with tempfile.TemporaryDirectory() as temp:
    plain_out = pathlib.Path(temp) / "plain.docx"
    xor_out = pathlib.Path(temp) / "xor.docx"
    subprocess.run([binary, "convert", plain, "-o", str(plain_out)], check=True)
    good = subprocess.run(
        [binary, "convert", encrypted, "--password", "doccraft-m6",
         "-o", str(xor_out)], capture_output=True, text=True)
    assert good.returncode == 0, good.stderr
    with zipfile.ZipFile(plain_out) as a, zipfile.ZipFile(xor_out) as b:
        assert set(a.namelist()) == set(b.namelist())
        for part in a.namelist():
            assert a.read(part) == b.read(part), part
    wrong = subprocess.run(
        [binary, "convert", encrypted, "--password", "wrong", "-o",
         str(xor_out)], capture_output=True, text=True)
    assert wrong.returncode != 0
    assert "incorrect document password" in wrong.stderr
    missing = subprocess.run(
        [binary, "convert", encrypted, "-o", str(xor_out)],
        capture_output=True, text=True)
    assert missing.returncode != 0
    assert "XOR obfuscation document requires --password" in missing.stderr
