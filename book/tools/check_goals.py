import pathlib
import re
import sys

BOOK = pathlib.Path.cwd()


def read_goals(path):
    chapters, name = {}, None
    for line in path.read_text().splitlines():
        if match := re.match(r"^([\w-]+):$", line):
            name = match[1]
            chapters[name] = {"subject": "", "goals": []}
        elif match := re.match(r'^  subject: "(.+)"$', line):
            chapters[name]["subject"] = match[1]
        elif match := re.match(r'^    - goal: "(.+)"$', line):
            chapters[name]["goals"].append([match[1], ""])
        elif match := re.match(r'^      where: "(.+)"$', line):
            chapters[name]["goals"][-1][1] = match[1]
        elif line.strip() and line != "  goals:":
            sys.exit(f"{path.name}: cannot read this line: {line}")
    return chapters


def headings(chapter):
    text = re.sub(r"^```.*?^```", "", chapter.read_text(), flags=re.S | re.M)
    return {re.sub(r"\s*\{[^}]*\}\s*$", "", line) for line in re.findall(r"^#{1,3} (.+)$", text, re.M)}


goals = read_goals(BOOK / "goals.yml")
problems, waiting = [], []
for chapter in sorted((BOOK / "chapters").glob("*.qmd")):
    entry = goals.get(chapter.stem)
    if not entry:
        waiting.append(chapter.stem)
        continue
    if not entry["subject"] or not entry["goals"]:
        problems.append(f"{chapter.stem}: goals.yml needs a subject and at least one goal")
    found = headings(chapter)
    problems += [f"{chapter.stem}: no section '{where}' for the goal '{goal}'" for goal, where in entry["goals"] if where not in found]
if waiting:
    problems.append(f"goals.yml: no goals for {', '.join(waiting)}")
print("\n".join(problems) or f"All {len(goals)} chapters still deliver their goals.")
sys.exit(bool(problems))
