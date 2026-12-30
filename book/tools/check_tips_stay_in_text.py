import pathlib
import sys
from html.parser import HTMLParser

BOOK = pathlib.Path(__file__).resolve().parent.parent
VOID = {"area", "base", "br", "col", "embed", "hr", "img", "input", "link", "meta", "source", "track", "wbr"}
NO_TIPS = {"h1", "h2", "h3", "h4", "h5", "h6", "header", "footer", "nav", "title", "a"}


class Page(HTMLParser):
    def __init__(self):
        super().__init__()
        self.open = []
        self.problems = []

    def handle_starttag(self, tag, attributes):
        classes = (dict(attributes).get("class") or "").split()
        if "term" in classes:
            if "main" not in self.open:
                self.problems.append("outside the page text")
            self.problems += [f"inside <{parent}>" for parent in self.open if parent in NO_TIPS]
        if tag not in VOID:
            self.open.append(tag)

    def handle_endtag(self, tag):
        if tag in self.open:
            while self.open.pop() != tag:
                pass


found = []
for path in sorted((BOOK / "_book").rglob("*.html")):
    if "site_libs" in path.parts:
        continue
    page = Page()
    page.feed(path.read_text())
    found += [f"{path.relative_to(BOOK / '_book')}: a tip {problem}" for problem in sorted(set(page.problems))]
print("\n".join(found) or "Tips stay in the text.")
sys.exit(bool(found))
