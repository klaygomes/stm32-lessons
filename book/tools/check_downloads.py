import pathlib
import re
import sys
import zipfile

SITE = pathlib.Path.cwd() / "_book"
LINK = re.compile(r'href="([^":#?]+\.(?:zip|bin|c))"')
FORBIDDEN = re.compile(r"stm32f10x\w*\.[ch]$|core_cm3\.[ch]$|\.(?:elf|bin|o)$")

problems, linked = [], set()
for page in SITE.rglob("*.html"):
    for link in LINK.findall(page.read_text()):
        file = (page.parent / link).resolve()
        linked.add(file)
        if not file.is_file():
            problems.append(f"{page.relative_to(SITE)}: there is no {link}")
archives = sorted((SITE / "downloads" / "projects").glob("*.zip"))
for archive in archives:
    if archive.resolve() not in linked:
        problems.append(f"{archive.name}: no chapter offers it")
    problems += [f"{archive.name}: {name} must not be shared" for name in zipfile.ZipFile(archive).namelist() if FORBIDDEN.search(name)]
if not archives:
    problems.append("downloads/projects: no projects at all")
print("\n".join(problems) or f"All {len(archives)} projects are there to download.")
sys.exit(bool(problems))
