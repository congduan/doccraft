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


generator, converter, source = sys.argv[1:]
with tempfile.TemporaryDirectory() as directory:
    root = pathlib.Path(directory)
    document = root / "bad-note.doc"
    output = root / "bad-note.docx"
    generated = subprocess.run([generator, source, str(document)], capture_output=True)
    assert generated.returncode == 0, generated.stderr
    result = subprocess.run(
        [converter, "convert", str(document), "-o", str(output)],
        capture_output=True,
    )
    assert result.returncode == 0, (result.returncode, result.stderr)
    assert result.stderr == (
        b"warning: skipped footnote story PLC: invalid note reference PLC\n"
    ), result.stderr
    with zipfile.ZipFile(output) as archive:
        names = archive.namelist()
        assert "word/footnotes.xml" not in names
        assert "word/endnotes.xml" in names
        assert b"Main paragraph" in archive.read("word/document.xml")
