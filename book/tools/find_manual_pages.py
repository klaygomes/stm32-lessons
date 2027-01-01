"""Reads the section headings of ST's manual and writes manual.json. Run it after replacing the PDF."""
import json
import pathlib
import re
import subprocess

BOOK = pathlib.Path(__file__).resolve().parent.parent
HEADING = re.compile(r"^\s*(\d{1,2}(?:\.\d{1,2}){1,3})\s+((?:[A-Z]|bx).*?)\s*$")
CONTENTS_LINE = re.compile(r"(?:\.\s){2,}|\.{4,}")
CONTENTS_PAGE = re.compile(r"^\s*(?:RM0008\s+)?(?:Contents|List of tables|List of figures)\b", re.M)

text = subprocess.run(["pdftotext", "-layout", BOOK / "pdfs" / "rm0008.pdf", "-"], capture_output=True, text=True, check=True).stdout
sections = {}
for page, content in enumerate(text.split("\f"), 1):
    if CONTENTS_PAGE.search(content[:400]):
        continue
    for line in content.splitlines():
        heading = HEADING.match(line)
        if heading and not CONTENTS_LINE.search(heading[2]):
            sections.setdefault(heading[1], {"page": page, "title": heading[2]})
(BOOK / "manual.json").write_text(json.dumps(sections, indent=1))
print(len(sections), "sections found")
