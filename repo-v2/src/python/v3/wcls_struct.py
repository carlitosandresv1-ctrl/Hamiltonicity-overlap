"""Structure of the extremal plugs with s_W = 0 found by wcls.c (EXT lines).

For each extremal Q = P u F (P = 0-1-...-(m-1)):
  - cycle decomposition of F;
  - all 2-edge and 4-edge cuts of Q that separate 0 from m-1's side (edge sets whose removal
    disconnects Q);
  - the Hamilton paths 0 -> m-1 of Q, and for the second-smallest one P' the shortest
    alternating circuit P xor P' (the symmetric difference, which is a union of circuits).
usage: python3 wcls_struct.py file.txt [file.txt ...]   (lines 'EXT <class> hp=<h> F=<pairs>')
"""
import re
import sys
from itertools import combinations


def E(a, b):
    return (min(a, b), max(a, b))


def ham_paths(n, edges, s, t):
    adj = {v: set() for v in range(n)}
    for a, b in edges:
        adj[a].add(b); adj[b].add(a)
    out = []
    path = [s]; seen = {s}

    def rec(v):
        if len(path) == n:
            if v == t:
                out.append(list(path))
            return
        for w in adj[v]:
            if w not in seen and (w != t or len(path) == n - 1):
                seen.add(w); path.append(w); rec(w); path.pop(); seen.discard(w)
    rec(s)
    return out


def cycles_of(n, F):
    adj = {v: [] for v in range(n)}
    for a, b in F:
        adj[a].append(b); adj[b].append(a)
    seen = set(); res = []
    for s in range(n):
        if s in seen:
            continue
        c = [s]; seen.add(s); prev, v = None, s
        while True:
            nxt = adj[v][0] if adj[v][0] != prev else adj[v][1]
            if nxt == s:
                break
            c.append(nxt); seen.add(nxt); prev, v = v, nxt
        res.append(c)
    return res


def edge_components(D):
    """connected components of an edge set, as lists of edges"""
    adj = {}
    for a, b in D:
        adj.setdefault(a, set()).add(b); adj.setdefault(b, set()).add(a)
    seen = set(); comps = []
    for s in adj:
        if s in seen:
            continue
        comp, st = set(), [s]; seen.add(s)
        while st:
            v = st.pop()
            for w in adj[v]:
                comp.add(E(v, w))
                if w not in seen:
                    seen.add(w); st.append(w)
        comps.append(sorted(comp))
    return comps


def small_cuts(n, edges, k):
    """edge sets of size k whose removal disconnects the graph"""
    out = []
    for C in combinations(edges, k):
        rest = [e for e in edges if e not in C]
        adj = {v: set() for v in range(n)}
        for a, b in rest:
            adj[a].add(b); adj[b].add(a)
        seen, st = {0}, [0]
        while st:
            for w in adj[st.pop()]:
                if w not in seen:
                    seen.add(w); st.append(w)
        if len(seen) < n:
            out.append(C)
    return out


def analyse(m, cls, h, F):
    P = [E(i, i + 1) for i in range(m - 1)]
    Fe = sorted(F)
    Q = sorted(set(P) | set(Fe))
    cyc = cycles_of(m, Fe)
    paths = ham_paths(m, Q, 0, m - 1)
    assert len(paths) == h, (len(paths), h)
    lines = [f'EXT {cls} m={m} hp={h} F-cycles={[len(c) for c in cyc]} '
             f'cycles={cyc}']
    cuts2 = small_cuts(m, Q, 2)
    cuts4 = small_cuts(m, Q, 4) if len(cuts2) == 0 else []
    lines.append(f'  2-edge cuts of Q: {len(cuts2)}   4-edge cuts (if no 2-cut): {len(cuts4)}')
    ident = [list(p) for p in paths]
    if h >= 2:
        P0 = set(E(p[i], p[i + 1]) for p in [ident[0]] for i in range(m - 1))
        best = None
        for p in ident[1:]:
            Pp = set(E(p[i], p[i + 1]) for i in range(m - 1))
            D = P0 ^ Pp
            # components of P xor P' (every vertex of D has degree 0, 2 or 4 in D)
            comps = edge_components(D)
            L = min((len(c) for c in comps), default=0)
            if best is None or L < best[0]:
                best = (L, sorted(Pp), [len(c) for c in comps])
        lines.append(f'  P xor P\' components (edges): {best[2]}; smallest {best[0]}; P\' = {best[1]}')
    return lines


def main():
    for fn in sys.argv[1:]:
        m = None
        for line in open(fn):
            hm = re.match(r'CLASS \w m=(\d+)', line)
            if hm:
                m = int(hm.group(1))
                continue
            mm = re.match(r'\s*EXT (\w) hp=(\d+) F=(.*)', line)
            if not mm or m is None:
                continue
            cls, h, pairs = mm.group(1), int(mm.group(2)), mm.group(3)
            F = {tuple(map(int, t.split('-'))) for t in pairs.split()}
            for l in analyse(m, cls, h, F):
                print(l)


if __name__ == '__main__':
    main()
