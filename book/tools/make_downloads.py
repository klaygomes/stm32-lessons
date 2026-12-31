"""Zips each chapter's starting and finished project. How it works: STYLE.md, "Chapter files"."""
import io
import json
import os
import pathlib
import zipfile

BOOK = pathlib.Path(__file__).resolve().parent.parent
EXAMPLES = BOOK.parent / "examples"
TARGET = BOOK / "downloads" / "projects"
FETCH = BOOK / "tools" / "get-library.mk"
LICENSE = BOOK.parent / "LICENSE"
NOT_SHARED = {"stm32f10x_conf.h", ".DS_Store"}
BUILT = {".elf", ".bin", ".o"}


def files_of(example):
    root = EXAMPLES / example
    if not root.is_dir():
        raise SystemExit(f"projects.json: there is no example {example}")
    return {
        path.relative_to(root).as_posix(): path
        for path in sorted(root.rglob("*"))
        if path.is_file() and path.name not in NOT_SHARED and path.suffix not in BUILT
    }


def starting_files(project):
    files = files_of(project["copy"])
    for example, names in project.get("bring", {}).items():
        theirs = files_of(example)
        for name in names:
            if name not in theirs:
                raise SystemExit(f"projects.json: {example} has no {name}")
            files[name] = theirs[name]
    return files


def with_library(files):
    contents = {inside: source.read_bytes() for inside, source in files.items()}
    contents["LICENSE"] = LICENSE.read_bytes()
    if b"StdPeriph" in contents.get("Makefile", b""):
        contents["Makefile"] += b"\ninclude get-library.mk\n"
        contents[FETCH.name] = FETCH.read_bytes()
    return contents


def write(name, folder, files):
    packed = io.BytesIO()
    with zipfile.ZipFile(packed, "w") as archive:
        for inside, source in sorted(with_library(files).items()):
            entry = zipfile.ZipInfo(f"{folder}/{inside}", (1980, 1, 1, 0, 0, 0))
            entry.compress_type = zipfile.ZIP_DEFLATED
            entry.external_attr = 0o644 << 16
            archive.writestr(entry, source)
    path = TARGET / name
    if not path.exists() or path.read_bytes() != packed.getvalue():
        fresh = path.with_suffix(f".{os.getpid()}.tmp")
        fresh.write_bytes(packed.getvalue())
        fresh.replace(path)
    return name


def main():
    TARGET.mkdir(parents=True, exist_ok=True)
    written = set()
    for chapter, projects in json.loads((BOOK / "projects.json").read_text()).items():
        number = chapter.split("-")[0]
        for project in projects:
            stem = f"{number}-{project['folder']}"
            if "copy" in project:
                written.add(write(f"{stem}-start.zip", project["folder"], starting_files(project)))
            written.add(write(f"{stem}-finished.zip", f"{project['folder']}-finished", files_of(project["finished"])))
    for old in TARGET.glob("*.zip"):
        if old.name not in written:
            old.unlink(missing_ok=True)


if __name__ == "__main__":
    main()
