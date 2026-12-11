#!/usr/bin/env python3
"""Build the codebook note (pdf/note.pdf): one entry per item of the book,
in book order, with what it is for and how it was tested.

Items and order come from codebook/content.tex (commented-out lines skipped);
purpose and test status of templates come from verify/STATUS.md; items that
STATUS.md has no row for (scripts, notes, theorems) are described in EXTRA.
"""
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
CB = ROOT / "codebook"
OUT = ROOT / "pdf"

COLOR = sys.argv[1] if len(sys.argv) > 1 else "1F2937"  # section headings
NO_TEST = "非程式碼，沒有測"
# items STATUS.md has no row for: file or thmgroup name -> (purpose, status)
EXTRA = {
    "1_Basic/typo_check.sh": ("抄完模版後算去掉空白與註解的雜湊，對照書上的值檢查有沒有打錯", "工具腳本，沒有測"),
    "1_Basic/stress.sh": ("對拍腳本：產生測資、比較 sol 與 brute，WA 時停下並留下測資", "工具腳本，沒有測"),
    "3_Data_Structure/Segment_Tree_Beats_notes.tex": ("Segment Tree Beats（區間 chmin／chmax／加值、區間和）每個節點要存什麼、怎麼下推", NO_TEST),
    "4_Flow_Matching/Model.tex": ("網路流建模：上下界流／循環流、二分圖最小點覆蓋構造、最小費用循環流（含負環）、最大密度子圖、最小權邊覆蓋、Project selection、最小費用流的對偶", NO_TEST),
    "6_Math/SimplexConstruction.tex": ("線性規劃的對偶形式與互補鬆弛，配合 Simplex 使用", NO_TEST),
    "6_Math/Primes.cpp": ("雜湊用質數表：$10^9$ 附近、$2^{61}-1$、$10^{12}+39$、$10^{15}+37$、小於 $2^{63}$／$2^{64}$ 的最大質數", "數值表，沒有測"),
    "6_Math/Euclidean.tex": ("類歐幾里得：$\\sum_{i=0}^{n} \\lfloor (ai+b)/c \\rfloor$ 等和式的遞迴", NO_TEST),
    "7_Polynomial/NTTprime.tex": ("NTT 質數與原根表、三模數 CRT 的適用範圍", NO_TEST),
    "9_Else/Mos_Algorithm.tex": ("莫隊變形：只能加入的回滾莫隊、二次離線莫隊", NO_TEST),
    "9_Else/misc.py": ("Python 解題常用設定：快讀、遞迴深度、超長大整數轉字串等", "沒有測"),
    "Graph": ("圖論定理：Kirchhoff、BEST、Tutte 矩陣、Tutte–Berge、LGV、Cayley、度數序列、Dilworth／Mirsky、著色、隨機遊走等", NO_TEST),
    "Combinatorics": ("組合：Vandermonde、Cycle Lemma、Burnside、鉤長公式、Min-Max 容斥、機率界；Bernoulli、Stirling、Bell、Catalan、Narayana、Eulerian 數、五邊形數定理；分割數、最多因數個數、中央二項式係數、Bell 數的數值表", NO_TEST),
    "Matroid": ("擬陣的定義、常見擬陣、擬陣交的用法", NO_TEST),
    "Number Theory": ("數論：Fibonacci 性質、廣義 Euler、平方和、Möbius 反演、杜教篩", NO_TEST),
    "Game Theory": ("博弈：Nim 變形、Misère、無向圖 geography、Green Hackenbush", NO_TEST),
    "String": ("字串：週期性質、DFA 上長度 L 的字串計數", NO_TEST),
    "Polynomial": ("多項式：OGF／EGF 與常見生成函數、Lagrange 反演、下降階乘、線性遞迴；Newton 法；FWT 公式", NO_TEST),
    "Geometry and Calculus": ("幾何與微積分：Pick 定理、球冠、異面直線最近點、Lagrange 乘數、三角公式、微積分表", NO_TEST),
}


def status_rows():
    rows = {}
    for line in (HERE / "STATUS.md").read_text(encoding="utf-8").splitlines():
        if m := re.match(r"\| `([^`]+)`", line):
            cells = [c.strip() for c in line.strip().strip("|").split(" | ")]
            rows[m.group(1)] = cells  # path, purpose, LC, stress, compile, note
    return rows


def book_items():
    """[(chapter, [(title, key, tex comment)])] in book order"""
    chapters = []
    for line in (CB / "content.tex").read_text(encoding="utf-8").splitlines():
        s = line.strip()
        if not s or s.startswith("%"):
            continue
        comment = s.split("%", 1)[1].strip() if "%" in s else ""
        if m := re.match(r"\\section\{([^}]*)\}", s):
            chapters.append((m.group(1), []))
        elif m := re.match(r"\\inputcode\{(.*)\}\{([^}]*)\}", s.split("%")[0].strip()):
            chapters[-1][1].append((m.group(1), m.group(2), comment))
        elif m := re.match(r"\\(?:sub)*section\{([^}]*)\}", s) or \
                re.match(r"\\thmgroup\{([^}]*)\}", s):
            chapters[-1][1].append((m.group(1), None, ""))
        elif m := re.match(r"\\(?:lstinputlisting|input)(?:\[[^]]*\])?\{([^}]*)\}", s):
            title, key, _ = chapters[-1][1][-1]
            if key is None:
                chapters[-1][1][-1] = (title, m.group(1), comment)
    # a \thmgroup is followed by several \input; the group is the item
    for _, items in chapters:
        for i, (title, key, c) in enumerate(items):
            if title in EXTRA:
                items[i] = (title, title, c)
    return chapters


TEX_SPECIAL = {"\\": r"\textbackslash{}", "{": r"\{", "}": r"\}", "&": r"\&",
               "%": r"\%", "#": r"\#", "_": r"\_", "^": r"\^{}", "~": r"\~{}"}


MATHCH = {"⌊": r"\lfloor", "⌋": r"\rfloor", "≲": r"\lesssim", "≡": r"\equiv",
          "≈": r"\approx", "∩": r"\cap", "≤": r"\le", "≥": r"\ge", "≠": r"\ne",
          "→": r"\to", "Σ": r"\Sigma", "−": "-", "×": r"\times", "Δ": r"\Delta"}
SUP = str.maketrans("⁰¹²³⁴⁵⁶⁷⁸⁹ⁿᵏ", "0123456789nk")


REL = r"(?:<=|>=|≤|≥|≲|≈|≡|=|<|>|±)"
TOKEN = r"(?:\d{1,3}(?: \d{3})+(?![0-9])|[A-Za-z0-9_.|()+\-−/'^·…⁰¹²³⁴⁵⁶⁷⁸⁹ⁿᵏσΔπ])+"
EXPR = re.compile(rf"O\([A-Za-z0-9 ^²³⁴/+*]+\)|{TOKEN}(?:\s*{REL}\s*{TOKEN})*|(?<![A-Za-z0-9])Σ\s*{TOKEN}")
MATHSYM = {"<=": r"\le ", ">=": r"\ge ", "≤": r"\le ", "≥": r"\ge ", "≲": r"\lesssim ",
           "≈": r"\approx ", "≡": r"\equiv ", "−": "-", "σ": r"\sigma ", "Δ": r"\Delta ",
           "Σ": r"\sum ", "±": r"\pm ", "·": r"\cdot ", "…": r"\ldots ", "π": r"\pi "}


def is_math(e: str) -> bool:
    if re.fullmatch(r"O\(.+\)", e) or e.startswith("Σ"):
        return True
    if re.search(r"[\^⁰¹²³⁴⁵⁶⁷⁸⁹ⁿᵏ]", e) and re.search(r"[A-Za-z0-9)]", e):
        return True
    if re.search(REL, e) and not re.fullmatch(REL, e.strip()):
        return True
    if re.fullmatch(r"\d+(?:\.\d+)?e-?\d+(?:[+\-]\d+)?", e):
        return True
    return bool(re.fullmatch(r"[σΔ][+\-−0-9]*", e))


def to_math(e: str) -> str:
    e = re.sub(r"(\d) (?=\d{3})", r"\1\\,", e)
    e = re.sub(r"(\d+(?:\.\d+)?)e(-?\d+)",
               lambda m: (m.group(1) + r"\times " if m.group(1) != "1" else "")
               + "10^{%s}" % m.group(2), e)
    e = re.sub("[⁰¹²³⁴⁵⁶⁷⁸⁹ⁿᵏ]+", lambda m: "^{%s}" % m.group().translate(SUP), e)
    e = re.sub(r"\^\(([^()]*)\)", r"^{\1}", e)
    e = re.sub(r"\^([A-Za-z0-9]+)", r"^{\1}", e)
    e = re.sub(r"\blog\b", r"\\log", e)
    e = re.sub(r"(?<![A-Za-z\\])([A-Za-z]{3,})(?![A-Za-z])", lambda m: m.group(1) if m.group(1) == "log"
               else r"\mathit{%s}" % m.group(1), e)
    for k, v in MATHSYM.items():
        e = e.replace(k, v)
    return e.replace("|", r"\lvert ", 1).replace("|", r"\rvert ", 1) if e.count("|") == 2 else e


def plain(part: str) -> str:
    part = part.replace("->", "→")
    out, last = [], 0
    for m in EXPR.finditer(part):
        e = m.group().strip()
        # keep unmatched ( or ) outside the math
        while e.count("(") < e.count(")") and e.endswith(")"):
            e = e[:-1]
        while e.count("(") > e.count(")") and e.startswith("("):
            e = e[1:]
        if not is_math(e):
            continue
        start = part.index(e, m.start())
        out.append(esc(part[last:start]))
        out.append("$" + to_math(e) + "$")
        last = start + len(e)
    out.append(esc(part[last:]))
    return "".join(out)


def esc(part: str) -> str:
    part = re.sub(r"(?<=\d) (?=\d{3}(?!\d))", "\x01", part)
    part = re.sub(r"[\\{}&%#_^~$]", lambda m: TEX_SPECIAL.get(m.group(), r"\$"), part)
    part = re.sub("[⁰¹²³⁴⁵⁶⁷⁸⁹ⁿᵏ]+", lambda m: r"\textsuperscript{%s}"
                  % m.group().translate(SUP), part)
    for ch, m in MATHCH.items():
        part = part.replace(ch, f"${m}$")
    return part.replace("\x01", r"\,")


def tex(text: str) -> str:
    """markdown-ish STATUS text -> LaTeX: `code`, **bold**, $math$, and
    plain-text math such as n ≤ 10, 2^n, O(n²), 1e9 set as math"""
    text = text.replace("\\|", "|").replace("<br>", "；")
    out = []
    for part in re.split(r"(\$[^$]+\$|`[^`]+`|\*\*)", text):
        if part.startswith("$") and len(part) > 1:
            out.append(part)
        elif part.startswith("`"):
            out.append(r"\texttt{%s}" % esc(part[1:-1]))
        elif part == "**":
            out.append("\x00")
        else:
            out.append(plain(part))
    res = "".join(out)
    while "\x00" in res:
        res = res.replace("\x00", r"\textbf{", 1).replace("\x00", "}", 1)
    return res


def lc_problems(cell: str):
    return re.findall(r"`([^`]+)` \*\*AC\*\* (\d+) 筆", cell)


def entry(title, key, comment, rows):
    """dict: purpose, fields [(label, latex)], tags [str], untested"""
    if key in rows:
        _, purpose, lc, stress, compile_, _ = rows[key]
        fields, tags = [], []
        if probs := lc_problems(lc):
            fields.append(("Library Checker", "\\hskip 1.2em plus 0.6em ".join(
                rf"\texttt{{{tex(p)}}}（{n}）" for p, n in probs)))
            tags.append("LC")
        elif "無法驅動" in lc:
            fields.append(("Library Checker", "有對應題，但介面無法直接驅動"))
        if stress != "—":
            fields.append(("本地對拍", tex(stress)))
            tags.append("對拍")
        if comment:
            fields.append(("書中註記", tex(comment)))
            if re.search(r"test by|\bby\b", comment):
                tags.append("OJ")
        if compile_ != "✅":
            fields.append(("備註", tex(compile_)))
        return dict(purpose=tex(purpose), fields=fields, tags=tags,
                    untested=not tags and not lc_problems(lc))
    if key in EXTRA:
        purpose, status = EXTRA[key]
        return dict(purpose=purpose, fields=[], tags=[], untested=True,
                    status=status)
    sys.exit(f"no description for {title} ({key})")


PREAMBLE = r"""\documentclass[lang=cn,device=normal,color=blue,chinesefont=nofont,math=cm]{elegantnote}
\setCJKmainfont{Noto Serif CJK TC}[BoldFont=Noto Serif CJK TC Bold]
\setCJKsansfont{Noto Sans CJK TC}
\setCJKmonofont{Noto Sans Mono CJK TC}
\setmonofont{Fira Code}[Scale=0.82]
\usepackage{enumitem,amssymb}
\definecolor{ecolor}{HTML}{@COLOR@}
\setlist[description]{style=sameline,leftmargin=8em,labelwidth=7.4em,
  font=\normalfont\bfseries\small,itemsep=0.2ex,topsep=0.4ex,before=\raggedright}
\setlength{\emergencystretch}{3em}\setlength{\parindent}{0pt}
\title{Codebook Note}
\author{YajuKingFlag}
\institute{National Taiwan University}
\date{2026 年 12 月 11 日}
\begin{document}
\maketitle
"""


def main():
    rows = status_rows()
    chapters = book_items()
    entries = [[entry(t, k, c, rows) for t, k, c in items] for _, items in chapters]
    flat = [e for es in entries for e in es]
    n_lc = sum("LC" in e["tags"] for e in flat)
    n_st = sum("對拍" in e["tags"] for e in flat)
    n_un = sum(e["untested"] for e in flat)
    body = [rf"""書中每個項目依頁面順序列出用途與測試狀態。共 {len(flat)} 項：
{n_lc} 項通過 Library Checker，{n_st} 項有本地對拍，{n_un} 項沒有測（多為工具腳本、片段或定理整理）。
\begin{{description}}
\item[Library Checker] 跑完該題全部測資，以官方 checker 判定，全部 AC；括號內為測資筆數。
\item[本地對拍] 隨機或窮舉輸入，與暴力解或參考實作比對。
\item[書中註記] \texttt{{content.tex}} 裡原有的 test by，多為舊版或其他 OJ 上的 AC。
\end{{description}}"""]
    for (chapter, items), es in zip(chapters, entries):
        body.append(rf"\section{{{tex(chapter)}}}")
        for (title, _, _), e in zip(items, es):
            body.append(rf"\subsection{{{tex(title)}}}")
            body.append(r"\noindent " + e["purpose"] + r"\par")
            fields = e["fields"] or [("測試狀態", e.get("status", "沒有測"))]
            body.append(r"\begin{description}")
            body += [rf"\item[{l}] {v}" for l, v in fields]
            body.append(r"\end{description}")
    doc = PREAMBLE.replace("@COLOR@", COLOR) + "\n".join(body) + "\n\\end{document}\n"
    build = OUT / "note-build"
    build.mkdir(parents=True, exist_ok=True)
    (build / "note.tex").write_text(doc, encoding="utf-8")
    for _ in range(2):
        r = subprocess.run(["xelatex", "-interaction=nonstopmode", "-halt-on-error", "note.tex"],
                           cwd=build, capture_output=True, text=True)
        if r.returncode:
            sys.exit(r.stdout[-3000:])
    (build / "note.pdf").replace(OUT / "note.pdf")
    print(OUT / "note.pdf")


if __name__ == "__main__":
    main()
