# Quick alternative generator: dumps every cpp/*.cpp alphabetically into cheatsheet.tex
# (2 columns, no sections). The main build is pdgen.py + content.txt + notebook.tex.
import os
import glob

CPP_DIR = "./cpp"
OUTPUT_TEX = "cheatsheet.tex"

def escape_latex(s):
    # convert to ASCII & escape LaTeX special chars
    s = s.encode("ascii", "ignore").decode()
    return (
        s.replace("\\", r"\textbackslash{}")
         .replace("_", r"\_")
         .replace("%", r"\%")
         .replace("$", r"\$")
         .replace("#", r"\#")
         .replace("{", r"\{")
         .replace("}", r"\}")
         .replace("&", r"\&")
    )

cpp_files = sorted(glob.glob(os.path.join(CPP_DIR, "*.cpp")))

with open(OUTPUT_TEX, "w", encoding="utf-8") as f:
    f.write(r"""
\documentclass[10pt]{article}

% ---------- LANDSCAPE A4 ----------
\usepackage[a4paper,landscape,margin=0.35cm]{geometry}

% ---------- MULTICOLUMN ----------
\usepackage{multicol}
\setlength{\columnsep}{0.4cm}

% ---------- CODE ----------
\usepackage{listings}
\usepackage{xcolor}

\definecolor{bg}{RGB}{245,245,245}
\definecolor{kw}{RGB}{0,0,120}
\definecolor{cm}{RGB}{90,90,90}

\lstset{
    language=C++,
    basicstyle=\ttfamily\scriptsize,
    keywordstyle=\color{kw},
    commentstyle=\color{cm},
    numbers=none,
    breaklines=true,
    breakatwhitespace=false,
    tabsize=2,
    keepspaces=true,
    columns=fullflexible,
    showstringspaces=false,
    frame=none,
    backgroundcolor=\color{bg}
}

\setlength{\parindent}{0pt}
\setlength{\parskip}{0pt}

% ---------- TABLE OF CONTENTS ----------
\begin{document}
\tableofcontents
\bigskip
\begin{multicols*}{2}
""")

    for cpp in cpp_files:
        file_name = os.path.basename(cpp)
        f.write(r"\textbf{" + escape_latex(file_name) + "}\par" + "\n")
        # add to table of contents
        f.write(r"\addcontentsline{toc}{section}{" + escape_latex(file_name) + "}" + "\n")
        f.write(r"\begin{lstlisting}" + "\n")

        with open(cpp, "r", encoding="utf-8", errors="ignore") as c:
            text = c.read()
            text = text.encode("ascii", "ignore").decode()
            f.write(text)

        f.write(r"\end{lstlisting}" + "\n")

    f.write(r"""
\end{multicols*}
\end{document}
""")
