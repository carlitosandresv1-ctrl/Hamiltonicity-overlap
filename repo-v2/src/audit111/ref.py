"""Pure-Python reference, independent of audit.c and of the repo.
Hosts: brute force over ALL chord subsets (max degree 4), UH decided by counting all Hamilton cycles.
Families: all sets of sites with pairwise non-adjacent deleted vertices, joint degree check.
Pieces: explicit K6.  States classified from first principles:
  weak  : segments + the stretches whose two ends are both segment ends form a Hamilton cycle of Gamma containing
          >= 2 stretches, so it must be H; forced-empty iff the pairing is not the one H induces.
  strong: segments + a non-empty subset of {ab, cd} form one s-t path through all segments -> forced-empty.
usage: ref.py n LMAX [KMAX]"""
import sys, itertools
from collections import Counter

def hcs(n, adj, limit=None):
    """all Hamilton cycles (as vertex lists starting at 0, one direction each)"""
    out = []
    path = [0]
    def dfs(v, vis):
        if limit is not None and len(out) >= limit: return
        if len(path) == n:
            if 0 in adj[v] and path[1] < v: out.append(path[:])
            return
        for w in adj[v]:
            if not vis >> w & 1:
                path.append(w); dfs(w, vis | 1 << w); path.pop()
    dfs(0, 1)
    return out

STRETCH = [(0, 1), (2, 3), (4, 5)]
HORDER = [0, 1, 2, 3, 4, 5]          # cyclic order of the poles on H: u1 w1 A u2 w2 B u3 w3 C

def single_cycle(edges, verts):
    nb = {v: [] for v in verts}
    for a, b in edges: nb[a].append(b); nb[b].append(a)
    if any(len(nb[v]) != 2 for v in verts): return False
    v0 = next(iter(verts)); prev = None; v = v0; cnt = 0
    while True:
        cnt += 1
        nxt = [w for w in nb[v]]
        if prev is not None and prev in nxt: nxt.remove(prev)
        prev, v = v, nxt[0]
        if v == v0: break
    return cnt == len(verts)

def h_pairing(T):
    """pairing of segment ends induced by H minus the stretches in T (T = list of stretch indices)"""
    # H as cyclic sequence of poles; edges alternate stretch (2i,2i+1) and long path (2i+1, 2i+2)
    pairs = set()
    for i in T:
        # start at w_i = 2i+1 and walk forward until the next removed stretch
        p = 2 * i + 1
        q = (p + 1) % 6
        while q // 2 not in T: q = (q + 2) % 6
        pairs.add(frozenset((p, q)))
    return pairs

def forced_weak(segs):
    ends = set(e for s in segs for e in s)
    T = [i for i, (a, b) in enumerate(STRETCH) if a in ends and b in ends]
    if len(ends) != 2 * len(T) or len(T) < 2: return False
    if not single_cycle([tuple(s) for s in segs] + [STRETCH[i] for i in T], ends): return False
    return set(frozenset(s) for s in segs) != h_pairing(T)

def forced_strong(segs):
    ends = set(e for s in segs for e in s)
    D = [e for e in ((2, 3), (4, 5)) if e[0] in ends and e[1] in ends]
    for r in range(1, len(D) + 1):
        for Dp in itertools.combinations(D, r):
            if len(segs) != len(Dp) + 1: continue
            # path from 0 to 1 using all edges?
            nb = {v: [] for v in ends}
            for a, b in list(segs) + list(Dp): nb[a].append(b); nb[b].append(a)
            if 0 not in ends or 1 not in ends: continue
            if len(nb[0]) != 1 or len(nb[1]) != 1: continue
            if any(len(nb[v]) != 2 for v in ends if v > 1): continue
            prev, v, cnt = None, 0, 1
            while v != 1:
                nxt = [w for w in nb[v] if w != prev] if prev is not None else nb[v][:]
                if not nxt: break
                prev, v = v, nxt[0]; cnt += 1
            if v == 1 and cnt == len(ends): return True
    return False

def test_family(n, adj, sites):
    """sites: list of (x, y, y2, o).  returns (goodW, goodS, goodU)"""
    X = {s[0] for s in sites}
    lab = {}; k = 0
    for v in range(n):
        if v not in X: lab[v] = k; k += 1
    m = k
    N = m + 6 * len(sites)
    A = [set() for _ in range(N)]
    def add(a, b): A[a].add(b); A[b].add(a)
    for v in range(n):
        for w in adj[v]:
            if v < w and v not in X and w not in X: add(lab[v], lab[w])
    piece = {}
    for q, (x, y, y2, o) in enumerate(sites):
        base = m + 6 * q
        for p in range(6):
            piece[base + p] = (q, p)
            for p2 in range(p + 1, 6): add(base + p, base + p2)
        a, b = (x - 1) % n, (x + 1) % n
        if o: a, b = b, a
        for p, h in enumerate((a, b, y, y, y2, y2)): add(base + p, lab[h])
    A = [sorted(s) for s in A]
    badW = badS = badU = False
    cycles = hcs(N, A)
    for c in cycles:
        segs = [[] for _ in sites]
        i = 0
        while i < N:
            if c[i] in piece:
                q = piece[c[i]][0]; j = i
                while j + 1 < N and c[j + 1] in piece and piece[c[j + 1]][0] == q: j += 1
                segs[q].append((piece[c[i]][1], piece[c[j]][1])); i = j + 1
            else: i += 1
        allint = all(len(s) == 1 and set(s[0]) == {0, 1} for s in segs)
        if allint: continue
        badU = True
        if not any(forced_weak(s) for s in segs): badW = True
        if not any(forced_strong(s) for s in segs): badS = True
    return (not badW, not badS, not badU)

def main():
    n = int(sys.argv[1]); LMAX = int(sys.argv[2]); KMAX = int(sys.argv[3]) if len(sys.argv) > 3 else 3
    chords = [(u, w) for u in range(n) for w in range(u + 2, n) if not (u == 0 and w == n - 1)]
    nUH = 0; res = Counter(); ntest = Counter(); w6 = Counter()
    for mask in range(1 << len(chords)):
        deg = [2] * n; adj = [{(i + 1) % n, (i - 1) % n} for i in range(n)]
        ok = True
        for i, (u, w) in enumerate(chords):
            if mask >> i & 1:
                deg[u] += 1; deg[w] += 1; adj[u].add(w); adj[w].add(u)
                if deg[u] > 4 or deg[w] > 4: ok = False; break
        if not ok: continue
        sadj = [sorted(s) for s in adj]
        if len(hcs(n, sadj, 2)) != 1: continue
        nUH += 1
        W = sum(4 - d for d in deg)
        if W == 6: w6[deg.count(2)] += 1
        for k in range(1, KMAX + 1):
            for X in itertools.combinations(range(n), k):
                if any((a - b) % n in (1, n - 1) or b in adj[a] for a, b in itertools.combinations(X, 2)): continue
                rest = [v for v in range(n) if v not in X]
                d0 = {v: deg[v] - sum(1 for x in X if x in adj[v] and (x - v) % n not in (1, n - 1)) for v in rest}
                prs = list(itertools.combinations(rest, 2))
                for ch in itertools.product(prs, repeat=k):
                    d = dict(d0)
                    for (y, y2) in ch: d[y] += 2; d[y2] += 2
                    if max(d.values()) > 4: continue
                    L = sum(4 - v for v in d.values())
                    if L > LMAX: continue
                    shape = (sum(1 for v in d.values() if v == 2), sum(1 for v in d.values() if v == 3))
                    for os_ in itertools.product((0, 1), repeat=k):
                        sites = [(x, y, y2, o) for x, (y, y2), o in zip(X, ch, os_)]
                        g = test_family(n, adj, sites); ntest[k] += 1
                        for name, gg in zip("WSU", g):
                            if gg: res[(name, k, L, shape)] += 1
    print("n=%d UH=%d weight-6 by #deg2 %s tested by k %s" % (n, nUH, dict(w6), dict(ntest)))
    for key in sorted(res): print("  good", key, res[key])

if __name__ == "__main__": main()
