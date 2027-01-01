import pathlib
import re
import sys

BOOK = pathlib.Path(__file__).resolve().parent.parent
STATUSES = {"kept", "moved", "dropped", "pending"}


def rows(path):
    lines = [line for line in path.read_text().splitlines() if line.startswith("|")]
    return [[cell.strip() for cell in re.split(r"(?<!\\)\|", line.strip().removeprefix("|").removesuffix("|"))] for line in lines[2:]]


def problems(chapter):
    coverage = BOOK / "coverage" / f"{chapter.stem}.md"
    if not coverage.exists():
        return [f"{chapter.name}: no coverage list ({coverage.relative_to(BOOK)})"]
    points = rows(coverage)
    if not points:
        return [f"{coverage.name}: the list is empty"]
    return [
        f"{coverage.name}: fix this row: {' | '.join(row)}"
        for row in points
        if len(row) != 4 or row[2] not in STATUSES or not row[3]
    ]


written = [c for c in sorted((BOOK / "chapters").glob("*.qmd")) if "## Not written yet" not in c.read_text()]
found = [problem for chapter in written for problem in problems(chapter)]
print("\n".join(found) or f"Coverage complete for {len(written)} written chapter(s).")
for chapter in written:
    coverage = BOOK / "coverage" / f"{chapter.stem}.md"
    waiting = [row[1] for row in rows(coverage) if len(row) == 4 and row[2] == "pending"] if coverage.exists() else []
    print("\n".join(f"Reminder, {coverage.name}: still to do: {point}" for point in waiting), end="\n" if waiting else "")
ANNOUNCED_LATER = {"18-external-interrupts": {"adc", "dac", "dma"}}
numbers = {c.stem[3:]: int(c.stem[:2]) for c in (BOOK / "chapters").glob("*.qmd")}
for chapter in written:
    lesson = chapter.read_text().split("## What we changed")[0]
    ahead = sorted({name for name in re.findall(r"@sec-([\w-]+)", lesson) if numbers.get(name, 0) > int(chapter.stem[:2])} - ANNOUNCED_LATER.get(chapter.stem, set()))
    if ahead:
        found.append(chapter.name)
        print(f"{chapter.name}: looks ahead to chapters the reader has not reached: {', '.join(ahead)}")
for chapter in written:
    leans_on = {name for name in re.findall(r"@sec-([\w-]+)", chapter.read_text())}
    unwritten = sorted(c.stem for c in (BOOK / "chapters").glob("*.qmd") if c not in written and c.stem[3:] in leans_on)
    if unwritten:
        print(f"Reminder, {chapter.name}: leans on unwritten chapters: {', '.join(unwritten)}")
sys.exit(bool(found))
