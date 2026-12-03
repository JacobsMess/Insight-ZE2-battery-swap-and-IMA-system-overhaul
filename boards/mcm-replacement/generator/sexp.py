"""Minimal S-expression parser/writer for KiCad files."""
import re

_tok = re.compile(r'\s*(?:(\()|(\))|("(?:[^"\\]|\\.)*")|([^\s()"]+))')


def parse(text):
    stack, cur = [], []
    pos = 0
    n = len(text)
    while pos < n:
        m = _tok.match(text, pos)
        if not m:
            break
        pos = m.end()
        o, c, s, a = m.groups()
        if o:
            stack.append(cur)
            cur = []
        elif c:
            done = cur
            cur = stack.pop()
            cur.append(done)
        elif s is not None:
            cur.append(Str(s[1:-1].replace('\\"', '"').replace('\\\\', '\\')))
        elif a is not None:
            cur.append(a)
    return cur[0] if len(cur) == 1 else cur


class Str(str):
    """Quoted string atom."""


def dump(x, ind=0):
    if isinstance(x, list):
        if not x:
            return '()'
        simple = all(not isinstance(e, list) for e in x)
        if simple:
            return '(' + ' '.join(dump(e) for e in x) + ')'
        head = []
        rest = []
        for e in x:
            (rest if (rest or isinstance(e, list)) else head).append(e)
        s = '(' + ' '.join(dump(e) for e in head)
        for e in rest:
            s += '\n' + '  ' * (ind + 1) + dump(e, ind + 1)
        return s + ')'
    if isinstance(x, Str):
        return '"' + x.replace('\\', '\\\\').replace('"', '\\"') + '"'
    return str(x)


def find(node, key):
    return [e for e in node if isinstance(e, list) and e and e[0] == key]


def first(node, key):
    r = find(node, key)
    return r[0] if r else None
