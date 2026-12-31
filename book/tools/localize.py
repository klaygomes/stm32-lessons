"""Builds a translated copy of the shared files. How it works: STYLE.md, "The Portuguese edition"."""
import html
import json
import pathlib
import re
import shutil
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
SOURCE, TARGET = ROOT / "book", ROOT / "book-pt"
COPIED = ["_extensions", "filters", "fonts", "art", "downloads", "projects.json", "styles.css", "theme.scss", "manual.json"]
MARKED = ["data-text", "data-where", "aria-label", "title", "placeholder", "alt", "aria-valuetext"]
MEASURE = re.compile(r"^[~≈]?\d+\.\d+ ?(?:V|ms|mA|µs|s|MHz|GHz|°C)$")
HYPHENATED = re.compile(r"^[A-Z][a-z]*-[a-z]+$")
CLASS = re.compile(r"\bclass (\w+) extends")
WORD = re.compile(r"[A-Za-z]{2,}")
CODE_LIKE = re.compile(r"^(?:[\w-]*[_\d(){}\[\]=;#.<>/&|*+:-][\w-]*|[A-Z\d]+|[a-z]+[A-Z]\w*)$")


def is_prose(text):
    words = [w for w in re.sub(r"\$\{\}|&\w+;", " ", text).split() if WORD.search(w)]
    stripped = [w.strip(".,!?:;()\"'") for w in words]
    return any(not CODE_LIKE.match(w) or HYPHENATED.match(w) for w in stripped)


class Book:
    def __init__(self, dictionary):
        self.dictionary, self.missing, self.used = dictionary, {}, set()

    def say(self, text, where):
        core = text.strip()
        if not core:
            return text
        for key in (f"{where}|{core}", core):
            if key in self.dictionary:
                self.used.add(key)
                return text if self.dictionary[key] is None else text.replace(core, self.dictionary[key])
        if MEASURE.match(core):
            return text.replace(".", ",")
        if is_prose(core) or where.startswith("visible:"):
            self.missing.setdefault(where, []).append(core)
        return text


def closing(source, start):
    """The index after the quote or brace that closes the one before start."""
    depth, i = 1, start
    while depth:
        if source[i] in "'\"":
            i = source.index(source[i], i + 1)
        elif source[i] == "`":
            i = template_end(source, i + 1) - 1
        elif source[i] == "{":
            depth += 1
        elif source[i] == "}":
            depth -= 1
        i += 1
    return i


def template_end(source, i):
    while source[i] != "`":
        if source[i] == "\\":
            i += 2
        elif source.startswith("${", i):
            i = closing(source, i + 2)
        else:
            i += 1
    return i + 1


def split_template(body):
    text, codes, i = "", [], 0
    while i < len(body):
        if body[i] == "\\":
            text += body[i:i + 2]
            i += 2
        elif body.startswith("${", i):
            end = closing(body, i + 2)
            codes.append(body[i + 2:end - 1])
            text += "${%d}" % (len(codes) - 1)
            i = end
        else:
            text += body[i]
            i += 1
    return text, codes


def translate_parts(match, book, where):
    parts = json.loads(html.unescape(match[1]))
    for part in parts.values():
        for field in ("name", "text"):
            part[field] = book.say(part[field], where)
    return f'data-parts="{html.escape(json.dumps(parts, ensure_ascii=False))}"'


def translate_markup(text, book, where):
    def words(match):
        return ">" + book.say(match[1], where) + "<"

    def attribute(match):
        return f'{match[1]}="{book.say(match[2], where)}"'

    text = re.sub(r'data-parts="([^"]*)"', lambda match: translate_parts(match, book, where), text)
    text = re.sub(r'(type="text"[^>]* value=)"([^"]*)"', lambda match: f'{match[1]}"{book.say(match[2], where)}"', text)
    text = re.sub(r"(?<![\w-])(" + "|".join(MARKED) + r')="([^"]*)"', attribute, text)
    return re.sub(r">([^<>]+)<", words, text)


def translate_script(source, book, page):
    where = page
    out, i, last = [], 0, ""
    while i < len(source):
        char = source[i]
        if source.startswith("//", i) or source.startswith("/*", i):
            end = source.find("\n", i) if source[i + 1] == "/" else source.index("*/", i) + 2
            out.append(source[i:end]); i = end; continue
        if named := CLASS.match(source, i):
            where = f"{page.split('/')[0]}/{named[1]}"
        if char == "/" and last in "(,=:[!&|?{};\n":
            end = re.compile(r"/(?:\\.|\[(?:\\.|[^\]\\])*\]|[^/\\\[\n])+/\w*").match(source, i)
            if end:
                out.append(end[0]); i = end.end(); last = "/"; continue
        if char in "'\"":
            end = re.compile(r"(['\"])((?:\\.|(?!\1).)*)\1", re.S).match(source, i)
            body = end[2]
            if source.endswith("visible(", 0, i):
                out.append(char + book.say(body, f"visible:{where}") + char)
                i = end.end(); last = char; continue
            out.append(char + (translate_markup(body, book, where) if re.search(r"<\w", body) else book.say(body, where)) + char)
            i = end.end(); last = char; continue
        if char == "`":
            end = template_end(source, i + 1)
            text, codes = split_template(source[i + 1:end - 1])
            translated = translate_markup(f">{text}<", book, where)[1:-1] if re.search(r"<\w|</", text) else book.say(text, where)
            codes = [translate_script(code, book, where) for code in codes]
            asked, given = sorted(re.findall(r"\$\{\d+\}", text)), sorted(re.findall(r"\$\{\d+\}", translated))
            if set(asked) != set(given):
                sys.exit(f"{where}: the translation lost or added a value: {translated}")
            out.append("`" + re.sub(r"\$\{(\d+)\}", lambda m: "${" + codes[int(m[1])] + "}", translated) + "`")
            i = end; last = "`"; continue
        out.append(char)
        if not char.isspace():
            last = char
        i += 1
    return "".join(out)


def translate_page(text, book, where):
    parts = re.split(r"(<script[^>]*>.*?</script>)", text, flags=re.S)
    result = []
    for part in parts:
        if part.startswith("<script"):
            head, body = part.split(">", 1)
            result.append(head + ">" + translate_script(body.removesuffix("</script>"), book, where) + "</script>")
        else:
            result.append(translate_markup(part, book, where))
    return "".join(result)


def translate_registers(text, book):
    text = re.sub(r'(means: )"([^"]*)"', lambda m: f'{m[1]}"{book.say(m[2], "registers")}"', text)
    text = re.sub(r'(name: )"([^"]*)"', lambda m: f'{m[1]}"{book.say(m[2], "registers")}"', text)
    return re.sub(r'("[01x]+": )"([^"]*)"', lambda m: f'{m[1]}"{book.say(m[2], "registers")}"', text)


def main():
    dictionary = {}
    for path in sorted((TARGET / "strings").glob("*.json")):
        dictionary |= json.loads(path.read_text())
    book = Book(dictionary)
    for name in COPIED:
        source, target = SOURCE / name, TARGET / name
        if source.is_dir():
            shutil.rmtree(target, ignore_errors=True)
            shutil.copytree(source, target)
        else:
            shutil.copy2(source, target)
    (TARGET / "diagrams").mkdir(exist_ok=True)
    for source in sorted((SOURCE / "diagrams").iterdir()):
        (TARGET / "diagrams" / source.name).write_text(translate_page(source.read_text(), book, source.stem))
    explorer = "_extensions/bit-explorer/bit-explorer.js"
    (TARGET / explorer).write_text(translate_script((SOURCE / explorer).read_text(), book, "bit-explorer"))
    (TARGET / "registers.yml").write_text(translate_registers((SOURCE / "registers.yml").read_text(), book))
    if "--missing" in sys.argv:
        print(json.dumps({where: list(dict.fromkeys(texts)) for where, texts in book.missing.items()}, ensure_ascii=False, indent=1))
        return
    unused = sorted(set(dictionary) - book.used)
    problems = [f"{where}: no translation for: {text}" for where, texts in book.missing.items() for text in dict.fromkeys(texts)]
    problems += [f"strings: nothing says this any more: {text}" for text in unused]
    print("\n".join(problems) or f"{len(book.used)} texts in diagrams translated.")
    sys.exit(bool(problems))


main()
