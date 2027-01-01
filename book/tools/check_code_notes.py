"""Every code note has to point at a piece of the code above it, in both editions."""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BLOCK = re.compile(r"^:::: \{\.code-notes\}\n(.*?)^::::$", re.S | re.M)
FENCE = re.compile(r"^```(\{[^\n]*\}|\w*)\n(.*?)^```$", re.S | re.M)


def shown_code(chapter, header, body):
    included = re.search(r'include="([^"]+)"', header)
    if not included:
        return body
    lines = (chapter.parent / included[1]).resolve().read_text().split("\n")
    snippet = re.search(r'snippet="([^"]+)"', header)
    if snippet:
        name = re.escape(snippet[1])
        start = next(i for i, line in enumerate(lines) if re.search(rf"start snippet {name}\s*$", line))
        end = next(i for i, line in enumerate(lines) if re.search(rf"end snippet {name}\s*$", line))
        return "\n".join(lines[start + 1:end])
    first = int((re.search(r"start-line=(\d+)", header) or [0, 1])[1])
    last = int((re.search(r"end-line=(\d+)", header) or [0, len(lines)])[1])
    return "\n".join(lines[first - 1:last])


problems = []
for chapter in sorted([*ROOT.glob("book/chapters/*.qmd"), *ROOT.glob("book-pt/chapters/*.qmd")]):
    for block in BLOCK.findall(chapter.read_text()):
        name = f"{chapter.parts[-3]}/{chapter.name}"
        fence = FENCE.search(block)
        if not fence:
            problems.append(f"{name}: notes without code")
            continue
        code = shown_code(chapter, fence[1], fence[2])
        for item in re.findall(r"^\d+\. (.*)$", block[fence.end():], re.M):
            piece = re.match(r"(`+) ?(.+?) ?\1(?!`)", item)
            if not piece:
                problems.append(f"{name}: a note doesn't start with a piece of code: {item[:60]}")
            elif piece[2] not in code:
                problems.append(f"{name}: not in the code: {piece[2]}")
    for path, snippet in re.findall(r'include="([^"]+)" snippet="([^"]+)"', chapter.read_text()):
        source = (chapter.parent / path).resolve().read_text()
        if source.count(f"start snippet {snippet}") != 1:
            problems.append(f"{chapter.name}: snippet name isn't unique, or starts another name: {snippet} in {path}")
if problems:
    sys.exit("\n".join(problems))
print("Every code note points at its line.")
