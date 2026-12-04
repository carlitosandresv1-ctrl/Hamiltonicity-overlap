"""Diamond expansion of a {1,1} pair: independent check in Python.

Expansion of a stretch pq of (F, H): insert two new vertices u, w, replace the H-edge pq by
the path p-u-w-q and the F-edge pq by the path p-w-u-q.  The new pair has the stretch uw.
Expanding both stretches of a pair on m vertices gives a pair on m + 4 vertices.  Checked here
on random pairs:
  (1) the result is again a pair with pattern {1,1} (F' a 2-factor, F' n H' = two unit stretches);
  (2) every Hamilton cycle of the expansion contains both stretches;
  (3) #HC(expansion) = 4 * N_SS, N_SS = Hamilton cycles of the original through both stretches;
  (4) the expansion has a 2-edge cut iff the original has one avoiding both stretches.
usage: python3 test_rombo.py [trials]
"""
import random, sys
from itertools import combinations

def E(a, b): return (min(a, b), max(a, b))

def hcs(n, edges):
    adj = [[] for _ in range(n)]
    for a, b in edges: adj[a].append(b); adj[b].append(a)
    out = []; path = [0]; seen = [False] * n; seen[0] = True
    def rec(v):
        if len(path) == n:
            if 0 in adj[v] and path[1] < path[-1]:
                out.append(frozenset(E(path[i], path[(i + 1) % n]) for i in range(n)))
            return
        for w in adj[v]:
            if not seen[w]:
                seen[w] = True; path.append(w); rec(w); path.pop(); seen[w] = False
    rec(0); return out

def rand_pair(m):
    """random 2-factor F with F n H = {01, p(p+1)}"""
    H = {E(i, (i + 1) % m) for i in range(m)}
    while True:
        p = random.randint(2, m - 2)
        S = {E(0, 1), E(p, p + 1)}
        deg = [0] * m; F = set(S)
        for a, b in S: deg[a] += 1; deg[b] += 1
        ok = True
        while ok and any(d < 2 for d in deg):
            v = min(i for i in range(m) if deg[i] < 2)
            c = [w for w in range(m) if w != v and deg[w] < 2 and E(v, w) not in H and E(v, w) not in F]
            if not c: ok = False; break
            w = random.choice(c); F.add(E(v, w)); deg[v] += 1; deg[w] += 1
        if ok: return F, sorted(S)

def expand(m, F, S):
    """returns (n, F', stretches') with H' = (0,...,n-1)"""
    # new H order: walk 0..m-1 and insert u, w inside each stretch
    order = []; new = m; ins = {}
    for i in range(m):
        order.append(i)
        if E(i, (i + 1) % m) in S:
            ins[i] = (new, new + 1); order += [new, new + 1]; new += 2
    pos = {v: k for k, v in enumerate(order)}
    F2 = set()
    for a, b in F:
        if E(a, b) in S:
            p = a if (a + 1) % m == b else b; q = (p + 1) % m; u, w = ins[p]
            F2 |= {E(pos[p], pos[w]), E(pos[w], pos[u]), E(pos[u], pos[q])}
        else:
            F2.add(E(pos[a], pos[b]))
    return new, F2, [E(pos[u], pos[w]) for u, w in ins.values()]

def has_cut(n, edges, avoid=()):
    es = [e for e in edges if e not in avoid]
    for e, f in combinations(es, 2):
        adj = [[] for _ in range(n)]
        for a, b in edges:
            if (a, b) != e and (a, b) != f: adj[a].append(b); adj[b].append(a)
        seen = {0}; st = [0]
        while st:
            for w in adj[st.pop()]:
                if w not in seen: seen.add(w); st.append(w)
        if len(seen) < n: return True
    return False

trials = int(sys.argv[1]) if len(sys.argv) > 1 else 300
random.seed(1); bad = 0; cuts = 0
for t in range(trials):
    m = random.randint(5, 10)
    F, S = rand_pair(m)
    H = {E(i, (i + 1) % m) for i in range(m)}
    nss = sum(1 for c in hcs(m, F | H) if all(s in c for s in S))
    n, F2, S2 = expand(m, F, S)
    H2 = {E(i, (i + 1) % n) for i in range(n)}
    deg = [0] * n
    for a, b in F2: deg[a] += 1; deg[b] += 1
    ok1 = n == m + 4 and all(d == 2 for d in deg) and F2 & H2 == set(S2) and len(S2) == 2
    C = hcs(n, F2 | H2)
    ok2 = all(all(s in c for s in S2) for c in C)
    ok3 = len(C) == 4 * nss
    c1 = has_cut(m, sorted(F | H), avoid=set(S)); c2 = has_cut(n, sorted(F2 | H2)); cuts += c1
    ok4 = c1 == c2
    if not (ok1 and ok2 and ok3 and ok4):
        bad += 1; print('FAIL', m, sorted(F), ok1, ok2, ok3, ok4)
print('%d random pairs (m = 5..10), %d with a cut avoiding S: %s' % (trials, cuts, 'all OK' if bad == 0 else '%d FAIL' % bad))
