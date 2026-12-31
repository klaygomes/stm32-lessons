"""Compares the skeleton of every translated chapter with the English one. Run it inside the translated book."""
import pathlib
import re
import sys

HERE = pathlib.Path.cwd()
ENGLISH = pathlib.Path(__file__).resolve().parent.parent
PRACTICE = {
    "Before you go on, take a guess": "before-you-go-on-take-a-guess",
    "Before you run it, take a guess": "before-you-run-it-take-a-guess",
    "Can you spot the bug?": "can-you-spot-the-bug",
    "Your turn": "your-turn",
    "What we changed from the original": "what-we-changed-from-the-original",
}
CODE = re.compile(r"^[ \t]*```(.*?)^[ \t]*```", re.S | re.M)


def without_comments(code):
    return re.sub(r"//.*|/\*.*?\*/|(?<!\S)# .*", "", code)


def skeleton(text, is_english):
    codes = [match[1] for match in CODE.finditer(text)]
    prose = CODE.sub("", text)
    ids = []
    for level, title in re.findall(r"^(#{1,4}) (.+)$", prose, re.M):
        found = re.search(r"\{[^}]*#([\w-]+)", title)
        name = found[1] if found else PRACTICE.get(title.split(" {")[0]) if is_english else None
        ids.append(level + (f" #{name}" if name else ""))
    return {
        "headings": ids,
        "blocks": re.findall(r"^:{3,} ?\{([^}]*)\}", prose, re.M),
        "included code": re.findall(r"^(\{\.\w+ include=.*)$", "\n".join(codes), re.M),
        "code": [re.sub(r"\s+", " ", without_comments(code)) for code in codes if not re.match(r"\{\.\w+ include=|text", code)],
        "diagrams": re.findall(r"\{\{< include (\S+) >\}\}", prose),
        "links to chapters and figures": sorted(set(re.findall(r"@(?:sec|fig)-[\w-]+", prose))),
        "links to other sites": len(re.findall(r"\]\(https?://[^)]+\)", prose)),
        "manual sections": sorted(re.findall(r'manual="([\d.]+)"', prose)),
        "exercises": len(re.findall(r"^\d+\. ", prose, re.M)),
        "questions": len(re.findall(r"^:   ", prose, re.M)),
    }


problems, done = [], 0
for chapter in sorted((ENGLISH / "chapters").glob("*.qmd")):
    translated = HERE / "chapters" / chapter.name
    if not translated.exists():
        problems.append(f"{chapter.name}: not translated yet")
        continue
    done += 1
    original, own = skeleton(chapter.read_text(), True), skeleton(translated.read_text(), False)
    for part, wanted in original.items():
        if own[part] != wanted:
            lists = isinstance(wanted, list)
            lost = [x for x in wanted if x not in own[part]] if lists else wanted
            added = [x for x in own[part] if x not in wanted] if lists else own[part]
            problems.append(f"{chapter.name}: {part} differ. English only: {lost}. Translation only: {added}")
only = [sys.argv[1]] if len(sys.argv) > 1 else []
if only:
    problems = [problem for problem in problems if problem.startswith(only[0])]
print("\n".join(problems) or ("Same skeleton as the English chapter." if only else f"{done} translated chapters have the same skeleton as the English ones."))
sys.exit(bool(problems))
