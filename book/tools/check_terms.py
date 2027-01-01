import pathlib
import re
import sys

BOOK = pathlib.Path.cwd()
EVERYDAY = {"COM10", "A7", "TV", "GET", "MORE", "OK", "VS1053B", "REC00001", "REC00002", "FF_FS_EXFAT", "IBM", "JPG", "BMP", "GIF", "JPEG", "WIDEST", "PAUSE_LOOPS", "UTF", "R0", "LFN", "FRESULT", "FF_FS_NORTC", "FA_OPEN_APPEND", "NOLOAD", "ADS7843", "ADS7846", "TSC2046", "GT", "CAN_IT_FMP0", "CAN1", "FFFFFF", "FFFF", "MNOPQRSTEFGHIJKL", "AIN", "EOC", "AA", "PWR_FLAG_SB", "PWR_FLAG_WU", "OC", "FULL", "WINDOW_OPENS", "RCC_FLAG_IWDGRST", "TX", "RX", "AF_PP", "DRIVER", "IRQ", "WEAK", "IPD", "IPU", "SOS", "TICKINT", "CLKSOURCE", "COUNTFLAG", "SD", "ENABLE", "DISABLE", "LED1", "LED2", "HD", "DEFINES", "FOLDERS", "CFLAGS", "LDFLAGS", "EQU", "AREA", "SPACE", "DCD", "IF", "ELSE", "ENDIF", "THUMB", "PRESERVE8", "END", "STM32F10X_HD", "USE_STDPERIPH_DRIVER", "HAL", "STSW", "STM32054", "CC", "MEMORY", "MEMRY", "COM5", "PORT", "CMSIS", "DAP", "VS", "F0", "F1", "F2", "F3", "F4", "F7", "L0", "L1", "L4", "M0", "M4", "M7", "CH341SER", "USER", "M3", "COM3", "SERIAL", "WCH", "PZ", "ISP", "KB", "MB", "GB", "ARM", "BR", "BS", "BOOT", "LED", "USB", "PDF", "ST", "PRECHIN", "URXD", "UTXD", "NMI", "PAM4", "MAX3232", "HC", "SR04", "STM32F103C8", "CR1220", "MAXIM", "NRF24L01", "MISRA"}
OUR_OWN_CODE = re.compile(r"#define\s+(\w+)")

terms = set(re.findall(r"^(\S.*):$", (BOOK / "terms.yml").read_text(), re.M))
constants = {name for source in (BOOK.parent / "examples").glob("*/*.[ch]") for name in OUR_OWN_CODE.findall(source.read_text())}
problems = []
names_in_order = re.findall(r"^(\S.*):$", (BOOK / "terms.yml").read_text(), re.M)
problems += [f"terms.yml: {name} is there twice" for name in sorted({n for n in names_in_order if names_in_order.count(n) > 1})]
ENTRY = re.compile(r"^(\S.*):\n((?:  .*\n?)+)", re.M)
EXACT = re.compile(r"0x[0-9A-Fa-f_]+|\[\d+(?::\d+)?\]")


def formal_lines(edition):
    found = {}
    for name, body in ENTRY.findall((BOOK.parent / edition / "terms.yml").read_text()):
        line = re.search(r'^  formal: "(.*)"$', body, re.M)
        found[name] = (re.search(r"^  kind: (\w+)", body, re.M)[1], line and line[1])
    return found


english, ours = formal_lines("book"), formal_lines(BOOK.name)
for name, (kind, formal) in ours.items():
    if kind == "chip" and not formal:
        problems.append(f"terms.yml: {name} needs a formal line")
    if formal and english.get(name, (0, None))[1] and sorted(EXACT.findall(formal)) != sorted(EXACT.findall(english[name][1])):
        problems.append(f"terms.yml: the formal line of {name} has other numbers than the English one")
for page in [BOOK / "index.qmd", *sorted((BOOK / "chapters").glob("*.qmd"))]:
    text = page.read_text()
    if "## Not written yet" in text:
        continue
    prose = re.sub(r"^---\n.*?^---\n|^\s*```.*?^\s*```", "", text, flags=re.S | re.M)
    prose = re.sub(r"^:::: \{\.code-notes\}$.*?^::::$", lambda notes: re.sub(r"^\d+\. `[^`]+`", "", notes[0], flags=re.M), prose, flags=re.S | re.M)
    problems += [f"{page.name}: write {number}\\\\. here, or it becomes a numbered list" for number in re.findall(r"^(\d{2,})\. ", prose, re.M)]
    names = set(re.findall(r"\b[A-Z][A-Z0-9_]*[A-Z0-9]\b", prose))
    problems += [f"{page.name}: add {name} to terms.yml" for name in sorted(names - terms - constants - set(OUR_OWN_CODE.findall(text)) - EVERYDAY)]
registers = set(re.findall(r"^  (\w+):$", (BOOK / "registers.yml").read_text(), re.M))
for source in (BOOK.parent / "examples").glob("*/main.c"):
    if not any(f"examples/{source.parent.name}/" in page.read_text() for page in (BOOK / "chapters").glob("*.qmd")):
        continue
    used = set(re.findall(r"^\s*([A-Z][A-Z0-9_]*)\s*[|&^]?=[^;]*(?:<<|~)", source.read_text(), re.M))
    problems += [f"{source.parent.name}: add {name} to registers.yml" for name in sorted(used - registers)]
print("\n".join(problems) or "Every technical name has a tip.")
sys.exit(bool(problems))
