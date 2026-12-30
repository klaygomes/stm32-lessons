import hashlib
import pathlib
import re
import sys

BOOK = pathlib.Path(__file__).resolve().parent.parent
SITE = BOOK / "_book"
LINK = re.compile(r'((?:href|src)=")([^":?#]+\.(?:css|js))(?:\?v=(\w+))?(")')


def fingerprint(page, link):
    file = (page.parent / link).resolve()
    return hashlib.sha256(file.read_bytes()).hexdigest()[:10] if file.is_file() else None


def stamp(page):
    def with_version(match):
        version = fingerprint(page, match[2])
        return f"{match[1]}{match[2]}?v={version}{match[4]}" if version else match[0]

    page.write_text(LINK.sub(with_version, page.read_text()))


def problems(page):
    return [
        f"{page.relative_to(SITE)}: {link} has no current version, so returning readers may get an old one"
        for _, link, version, _ in LINK.findall(page.read_text())
        if fingerprint(page, link) and version != fingerprint(page, link)
    ]


pages = [page for page in SITE.rglob("*.html") if "site_libs" not in page.parts]
if "--check" in sys.argv:
    found = [problem for page in pages for problem in problems(page)]
    print("\n".join(found[:20]) or "Every style and script file carries its version.")
    sys.exit(bool(found))
for page in pages:
    stamp(page)
