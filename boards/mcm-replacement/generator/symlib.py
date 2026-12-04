"""Load KiCad symbols (flattening 'extends') and report pins."""
import copy, os
from sexp import parse, find, first, Str

LIBDIRS = [os.environ.get('KICAD7_SYMBOL_DIR', '/usr/share/kicad/symbols')]
_cache = {}


def _lib(libname, extra=None):
    key = libname
    if key in _cache:
        return _cache[key]
    path = None
    for d in (extra or []) + LIBDIRS:
        p = os.path.join(d, libname + '.kicad_sym')
        if os.path.exists(p):
            path = p
            break
    if not path:
        raise FileNotFoundError(libname)
    tree = _downgrade(parse(open(path).read()))
    syms = {e[1]: e for e in find(tree, 'symbol')}
    _cache[key] = syms
    return syms


_NEW_ONLY = {'exclude_from_sim', 'embedded_fonts', 'duplicate_pin_numbers_are_jumpers', 'in_pos_files',
             'do_not_autoplace', 'show_name', 'jumper_pin_groups'}


def _downgrade(node):
    """Strip KiCad 8+ tokens so symbols load in KiCad 7 (harmless for newer versions)."""
    if not isinstance(node, list):
        return node
    out = []
    hidden = False
    for e in node:
        if isinstance(e, list) and e and e[0] in _NEW_ONLY:
            continue
        if isinstance(e, list) and len(e) == 2 and e[0] == 'hide':
            hidden = hidden or e[1] == 'yes'
            continue
        out.append(_downgrade(e))
    if hidden:
        head = out[0] if out else None
        if head == 'property':
            for e in out:
                if isinstance(e, list) and e and e[0] == 'effects':
                    e.append('hide')
                    break
        elif head == 'pin':
            out.insert(3, 'hide')
        else:
            out.append('hide')
    return out


def save_downgraded(src, dst):
    from sexp import dump
    open(dst, 'w').write(dump(_downgrade(parse(open(src).read()))) + '\n')


def get(lib_id, extra=None):
    """Return flattened symbol node named lib_id (e.g. 'Device:R')."""
    lib, name = lib_id.split(':', 1)
    syms = _lib(lib, extra)
    node = copy.deepcopy(syms[name])
    ext = first(node, 'extends')
    if ext:
        base = copy.deepcopy(get(f'{lib}:{ext[1]}', extra))
        bname = base[1].split(':', 1)[1]
        # base units renamed to this symbol
        props = find(node, 'property')
        out = [ 'symbol', Str(lib_id)]
        for e in base[2:]:
            if isinstance(e, list) and e[0] == 'property':
                continue
            if isinstance(e, list) and e[0] == 'symbol':
                e[1] = Str(e[1].replace(bname, name, 1))
            out.append(e)
        # properties from derived (fallback base)
        have = {p[1] for p in props}
        bprops = [p for p in find(base, 'property') if p[1] not in have]
        out[2:2] = props + bprops
        return out
    node[1] = Str(lib_id)
    return node


def pins(sym):
    """List of (number, name, x, y, angle, length, type) across all units (unit 0 shared)."""
    res = []
    for u in find(sym, 'symbol'):
        parts = u[1].rsplit('_', 2)
        unit = int(parts[-2]) if len(parts) >= 3 and parts[-2].isdigit() else 0
        style = int(parts[-1]) if len(parts) >= 3 and parts[-1].isdigit() else 1
        if style not in (0, 1):      # De Morgan alternate body: same pins again
            continue
        for p in find(u, 'pin'):
            at = first(p, 'at')
            num = first(p, 'number')[1]
            name = first(p, 'name')[1]
            ln = first(p, 'length')
            res.append(dict(num=str(num), name=str(name), x=float(at[1]), y=float(at[2]),
                            ang=float(at[3]) if len(at) > 3 else 0.0, length=float(ln[1]) if ln else 2.54,
                            type=p[1], unit=unit, hidden='hide' in p))
    return res


def prop(sym, key):
    for p in find(sym, 'property'):
        if p[1] == key:
            return str(p[2])
    return None
