#!/usr/bin/python
import os
import re
import subprocess
code_dir = "./cpp"
title = "8silandr ICPC Team Notebook"

def get_sections():
    sections = []
    section_name = None
    with open('content.txt', 'r') as f:
        for line in f:
            line = line.rstrip('\n')
            if line.lstrip().startswith('#'): continue
            line = line.strip()
            if len(line) == 0: continue
            if line[0] == '[':
                section_name = line[1:-1]
                subsections = []
                if section_name is not None:
                    sections.append((section_name, subsections))
            else:
                tmp = line.split('\t', 1)
                filename = tmp[0].strip()
                # no title given: use the file name without extension
                subsection_name = tmp[1].strip() if len(tmp) == 2 else filename.rsplit('.', 1)[0]
                if not os.path.exists(os.path.join(code_dir, filename)):
                    raise ValueError('File not found: %s' % filename)
                if section_name is None:
                    raise ValueError('Subsection given without section')
                subsections.append((filename, subsection_name))
    return sections

def get_style(filename):
    ext = filename.lower().split('.')[-1]
    if ext in ['c', 'cc', 'cpp']:
        return 'cpp'
    elif ext in ['java']:
        return 'java'
    elif ext in ['py']:
        return 'py'
    elif ext in ['pdf']:
        return 'pdf'
    elif ext in ['tex']:
        return 'tex'
    else:
        return 'txt'

# pdflatex + listings cannot typeset multi-byte UTF-8 reliably, so every
# listing is copied into build_dir with non-ASCII characters replaced.
# This also avoids spaces/quotes in the file names passed to LaTeX.
build_dir = "_build"
ascii_map = {
    '\u03bc': 'mu', '\u00d6': 'O', '\u00f6': 'o', '\u00fc': 'u', '\u00f3': 'o',
    '\u2264': '<=', '\u2265': '>=', '\u221a': 'sqrt', '\uff01': '!', '\u00a0': ' ',
    '\u00d7': 'x', '\u2261': '==', '\u2260': '!=', '\u2248': '~', '\u2192': '->', '\u2018': "'", '\u2019': "'", '\u201c': '"', '\u201d': '"',
}

def sanitized_copy(filename):
    os.makedirs(build_dir, exist_ok=True)
    with open(os.path.join(code_dir, filename), encoding='utf-8', errors='replace') as f:
        text = f.read()
    text = ''.join(ascii_map.get(ch, ch if ord(ch) < 128 else '?') for ch in text)
    # long banner rules (=====, -----) cannot be line-broken: shorten them
    text = re.sub(r'([=\-])\1{40,}', lambda m: m.group(1) * 40, text)
    # collapse runs of blank lines and drop trailing ones (saves space)
    text = re.sub(r'\n[ \t]*(\n[ \t]*)+\n', '\n\n', text).strip('\n') + '\n'
    safe = ''.join(ch if ch.isalnum() or ch in '._-' else '_' for ch in filename)
    out = os.path.join(build_dir, safe)
    with open(out, 'w', encoding='ascii') as f:
        f.write(text)
    return out

# TODO: check if this is everything we need
def texify(s):
    #s = s.replace('\'', '\\\'')
    #s = s.replace('\"', '\\\"')
    return s

def get_tex(sections):
    tex = ''
    for (section_name, subsections) in sections:
        tex += '\\section{%s}\n' % texify(section_name)
        for (filename, subsection_name) in subsections:
            if get_style(filename) != 'pdf':
                tex += '\\subsection{%s}\n' % texify(subsection_name)
            if get_style(filename) == 'pdf':
                tex += r'\includepdf[pages=-,pagecommand={\pagestyle{fancy}}]{%s/%s}\n' % (code_dir, filename)
            elif get_style(filename) == 'tex':
                tex += '\\input{%s/%s}\n' % (code_dir, filename)
            else:
                tex += '\\raggedbottom\\lstinputlisting[style=%s]{%s}\n' % (get_style(filename), sanitized_copy(filename))
            if get_style(filename) != 'pdf':
                tex += '\\hrulefill\n'
        tex += '\n'
    return tex

if __name__ == "__main__":
    sections = get_sections()
    tex = get_tex(sections)
    with open('contents.tex', 'w') as f:
        f.write(tex)
    latexmk_options = ["latexmk", "-pdf", "-interaction=nonstopmode", "notebook.tex"]
    subprocess.call(latexmk_options)