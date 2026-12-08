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


def main():
    generator, converter, mode, source = sys.argv[1:]
    with tempfile.TemporaryDirectory(prefix="doccraft-m21-cli-") as directory:
        root = pathlib.Path(directory)
        document = root / "input.doc"
        output = root / "output.docx"
        made = subprocess.run(
            [generator, mode, source, str(document)], capture_output=True
        )
        assert made.returncode == 0, (made.returncode, made.stderr)
        result = subprocess.run(
            [converter, "convert", str(document), "-o", str(output)],
            capture_output=True, text=True,
        )
        assert result.returncode == 0, (result.returncode, result.stderr)
        with zipfile.ZipFile(output) as archive:
            xml = archive.read("word/document.xml").decode("utf-8")
        if mode == "short-piece":
            assert "non-complex piece coverage short" in result.stderr, result.stderr
            assert "Hello doccraft. Plain single paragraph." in xml, xml
        else:
            warning = "has no ObjectPool payload; placeholder emitted"
            assert result.stderr.count(warning) == 3, result.stderr
            assert xml.count("[Embedded object]") == 3, xml
            assert "<o:OLEObject" not in xml, xml
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
