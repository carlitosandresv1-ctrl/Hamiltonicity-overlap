/* Pattern {1,1}: for every pair (F, H) on n vertices, N_SS = number of Hamilton cycles of
 * Gamma = F u H that contain BOTH stretches.  (N_SS >= 1 because of H; claim C1 says N_SS >= 2.)
 *
 * Why: the "diamond expansion" replaces a stretch pq by a path p-u-w-q of H together with the
 * chords pw, uq of F (so the stretch becomes uw, inside K4 minus the edge pq).  Expanding both
 * stretches of a pair on n vertices gives a pair on n + 4 vertices with exactly 4 * N_SS
 * Hamilton cycles, all of them through both stretches, hence 4 * N_SS - 1 good cycles.  The
 * expanded graph has a 2-edge cut iff Gamma has a 2-edge cut that avoids both stretches.
 *
 * H = (0,...,n-1), stretches (0,1) and (p,p+1), 2 <= p <= n-2, as in near111.c with M=2.
 * usage: [CAP=40] [SHOW=k] nss11 n [p]
 *   HIST g c     pairs with N_SS = g (g < CAP)
 *   FREEHIST g c the same, only pairs without a 2-edge cut avoiding the stretches
 *   SHOW=k       print a FREE line for every such pair with N_SS <= k
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned int u32;
static int n, P1, CAP = 40, SHOW = -1;
static u32 F[32], G[32];
static int need[32], mate[32];
static long long total, hist[256], freehist[256];
static int cnt;

static inline int Hadj(int a, int b) { int d = a - b; if (d < 0) d = -d; return d == 1 || d == n - 1; }

/* Hamilton cycles through both stretches; start 0 -> 1, so each is counted once */
static void dfs(int v, int d, u32 vis) {
    if (cnt >= CAP) return;
    if (d == n) { if ((G[v] >> 0) & 1) cnt++; return; }
    int m = mate[v];
    if (m >= 0 && !((vis >> m) & 1)) { dfs(m, d + 1, vis | (1u << m)); return; }
    u32 c = G[v] & ~vis;
    while (c) {
        int w = __builtin_ctz(c); c &= c - 1;
        int mw = mate[w];
        /* entering a stretch end whose partner is already used (and is not v): stretch lost */
        if (mw >= 0 && mw != v && ((vis >> mw) & 1)) continue;
        dfs(w, d + 1, vis | (1u << w));
    }
}

static int connected(void) {
    u32 seen = 1u, front = 1u;
    while (front) { int v = __builtin_ctz(front); front &= front - 1;
        u32 nw = G[v] & ~seen; seen |= nw; front |= nw; }
    return seen == (n == 32 ? ~0u : (1u << n) - 1);
}

/* 2-edge cut of Gamma avoiding both stretches? */
static int hascut(void) {
    int ea[128], eb[128], ne = 0;
    for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++)
        if (((G[a] >> b) & 1) && mate[a] != b) { ea[ne] = a; eb[ne] = b; ne++; }
    for (int i = 0; i < ne; i++) {
        G[ea[i]] &= ~(1u << eb[i]); G[eb[i]] &= ~(1u << ea[i]);
        for (int j = i + 1; j < ne; j++) {
            G[ea[j]] &= ~(1u << eb[j]); G[eb[j]] &= ~(1u << ea[j]);
            int c = connected();
            G[ea[j]] |= 1u << eb[j]; G[eb[j]] |= 1u << ea[j];
            if (!c) { G[ea[i]] |= 1u << eb[i]; G[eb[i]] |= 1u << ea[i]; return 1; }
        }
        G[ea[i]] |= 1u << eb[i]; G[eb[i]] |= 1u << ea[i];
    }
    return 0;
}

static void process(void) {
    total++;
    for (int i = 0; i < n; i++) G[i] = F[i] | (1u << ((i + 1) % n)) | (1u << ((i + n - 1) % n));
    cnt = 0; dfs(1, 2, 3u);
    if (cnt >= CAP) return;
    hist[cnt]++;
    if (!hascut()) {
        freehist[cnt]++;
        if (cnt <= SHOW) { printf("FREE n=%d p=%d nss=%d F=", n, P1, cnt);
            for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) if ((F[a] >> b) & 1) printf(" %d-%d", a, b);
            printf("\n"); }
    }
}

static void gen(int v) {
    while (v < n && need[v] == 0) v++;
    if (v == n) { process(); return; }
    if (need[v] == 1) {
        for (int w = v + 1; w < n; w++) if (need[w] > 0 && !Hadj(v, w) && !((F[v] >> w) & 1)) {
            F[v] |= 1u << w; F[w] |= 1u << v; need[v]--; need[w]--;
            gen(v + 1);
            F[v] &= ~(1u << w); F[w] &= ~(1u << v); need[v]++; need[w]++;
        }
    } else {
        for (int a = v + 1; a < n; a++) if (need[a] > 0 && !Hadj(v, a))
            for (int b = a + 1; b < n; b++) if (need[b] > 0 && !Hadj(v, b)) {
                F[v] |= (1u << a) | (1u << b); F[a] |= 1u << v; F[b] |= 1u << v;
                need[v] = 0; need[a]--; need[b]--;
                gen(v + 1);
                F[v] &= ~((1u << a) | (1u << b)); F[a] &= ~(1u << v); F[b] &= ~(1u << v);
                need[v] = 2; need[a]++; need[b]++;
            }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: [CAP=40] [SHOW=k] nss11 n [p]\n"); return 1; }
    n = atoi(argv[1]);
    if (n < 4 || n > 31) { fprintf(stderr, "4 <= n <= 31\n"); return 1; }
    if (getenv("CAP")) CAP = atoi(getenv("CAP"));
    if (CAP > 255) CAP = 255;
    if (getenv("SHOW")) SHOW = atoi(getenv("SHOW"));
    int fix = argc > 2 ? atoi(argv[2]) : -1;
    for (P1 = 2; P1 <= n - 2; P1++) {
        if (fix >= 0 && P1 != fix) continue;
        memset(F, 0, sizeof F);
        for (int i = 0; i < n; i++) { need[i] = 2; mate[i] = -1; }
        F[0] |= 2u; F[1] |= 1u; need[0]--; need[1]--; mate[0] = 1; mate[1] = 0;
        F[P1] |= 1u << (P1 + 1); F[P1 + 1] |= 1u << P1; need[P1]--; need[P1 + 1]--;
        mate[P1] = P1 + 1; mate[P1 + 1] = P1;
        gen(0);
    }
    printf("SUMMARY n=%d pairs=%lld\n", n, total);
    for (int g = 0; g < CAP; g++) if (hist[g]) printf("HIST %d %lld\n", g, hist[g]);
    for (int g = 0; g < CAP; g++) if (freehist[g]) printf("FREEHIST %d %lld\n", g, freehist[g]);
    return 0;
}
