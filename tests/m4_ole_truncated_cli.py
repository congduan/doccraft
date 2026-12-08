#!/usr/bin/env python3
# Copyright 2026 The doccraft Authors. All Rights Reserved.
#
# SPDX-License-Identifier: MIT
#
# Full license text: see the LICENSE file in the repository root.

# A truncated stream inside an OLE object storage is salvaged as a successful
# read, so the warning is only visible if the CLI flushes the reader after
# RepackageStorage(). The output must still be a docx and carry the embedding.

import pathlib
import subprocess
import sys
import tempfile
import zipfile


def main():
    generator, converter, source = sys.argv[1:]
    with tempfile.TemporaryDirectory(prefix="doccraft-m4-ole-") as directory:
        root = pathlib.Path(directory)
        document = root / "truncated-ole.doc"
        output = root / "truncated-ole.docx"
        made = subprocess.run([generator, source, str(document)], capture_output=True)
        assert made.returncode == 0, (made.returncode, made.stderr)
        result = subprocess.run(
            [converter, "convert", str(document), "-o", str(output)],
            capture_output=True,
            text=True,
        )
        assert result.returncode == 0, (result.returncode, result.stderr)
        expected = (
            "warning: truncated stream Pictures: "
            "kept 2048 of 15495 declared bytes\n"
        )
        assert result.stderr == expected, result.stderr
        with zipfile.ZipFile(output) as archive:
            names = archive.namelist()
            assert "word/embeddings/oleObject1.bin" in names, names
            xml = archive.read("word/document.xml").decode("utf-8")
            assert xml.count("<o:OLEObject") == 3, xml
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
