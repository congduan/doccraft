# Copyright 2026 The doccraft Authors. All Rights Reserved.
#
# SPDX-License-Identifier: MIT
#
# Full license text: see the LICENSE file in the repository root.

import os
import pathlib
import subprocess
import sys
import tempfile


binary = sys.argv[1]
with tempfile.TemporaryDirectory() as directory:
    root = pathlib.Path(directory)
    unreadable = root / "unreadable.doc"
    unreadable.write_bytes(b"test")
    unreadable.chmod(0)
    for path, message in (
        (root / "missing.doc", "input path does not exist"),
        # A missing parent maps to ENOTDIR/ERROR_PATH_NOT_FOUND, which must
        # read as "does not exist" rather than "stat failed".
        (root / "missing-dir" / "missing.doc", "input path does not exist"),
        (root, "input path is not a regular file"),
        (unreadable, "input file is not readable"),
    ):
        for command in ("convert", "inspect"):
            args = [binary, command, str(path)]
            if command == "convert":
                args += ["-o", str(root / "out.docx")]
            result = subprocess.run(args, capture_output=True, timeout=10)
            expected = f"{command}: {message}\n".encode()
            assert result.returncode == 1, (args, result.returncode, result.stderr)
            assert result.stderr == expected, (args, result.stderr, expected)
