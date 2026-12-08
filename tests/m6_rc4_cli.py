#!/usr/bin/env python3
# Copyright 2026 The doccraft Authors. All Rights Reserved.
#
# SPDX-License-Identifier: MIT
#
# Full license text: see the LICENSE file in the repository root.

import pathlib
import subprocess
import sys
import tempfile
import zipfile


binary, plain, *fixtures = sys.argv[1:]
with tempfile.TemporaryDirectory() as directory:
    plain_out = pathlib.Path(directory) / "plain.docx"
    subprocess.run([binary, "convert", plain, "-o", str(plain_out)], check=True)
    passworded = subprocess.run(
        [binary, "convert", plain, "--password", "doccraft-m6", "-o",
         str(plain_out)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert passworded.returncode == 0
    assert "--password ignored" in passworded.stderr
    for encrypted in fixtures:
        encrypted_out = pathlib.Path(directory) / "encrypted.docx"
        subprocess.run(
            [binary, "convert", encrypted, "--password", "doccraft-m6", "-o",
             str(encrypted_out)],
            check=True,
        )
        with zipfile.ZipFile(plain_out) as a, zipfile.ZipFile(encrypted_out) as b:
            assert a.read("word/document.xml") == b.read("word/document.xml")
        wrong = subprocess.run(
            [binary, "convert", encrypted, "--password", "wrong", "-o",
             str(encrypted_out)],
            capture_output=True,
            text=True,
            check=False,
        )
        assert wrong.returncode != 0
        assert "incorrect document password" in wrong.stderr
        missing = subprocess.run(
            [binary, "convert", encrypted, "-o", str(encrypted_out)],
            capture_output=True,
            text=True,
            check=False,
        )
        assert missing.returncode != 0
        assert "requires --password" in missing.stderr
        expected_type = "legacy RC4/MD5" if "legacy" in encrypted else "RC4 CryptoAPI"
        assert expected_type in missing.stderr
