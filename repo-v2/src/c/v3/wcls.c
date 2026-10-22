/* Plugs with s_W = 0 (pattern {k}, k >= 2, after suppression): Q = P u F on m vertices, where
 * P = 0-1-...-(m-1) is a Hamilton path and F is a 2-factor with F n P = empty.  The degrees
 * are 3 at 0 and m-1 and 4 elsewhere; hp(Q) = number of Hamilton paths 0 -> m-1 of Q.
 * Two classes: Z (edge 0-(m-1) not in F) and B (edge 0-(m-1) in F).
 * For each class: exact minimum of hp (capped at CAP), histogram, and up to MAXEX
 * extremal 2-factors.
 * usage: [CAP=12] [MAXEX=6] wcls m
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned int u32;
static int m, CAP = 12, MAXEX = 6, need[32];
static int SPLI = 0, SPLK = 1;   /* split: branch on the first partner of vertex 0, w % SPLK == SPLI */
static u32 F[32], G[32];
static int cnt, mhist[2][64];
static long long total[2];
static int minhp[2] = {1 << 30, 1 << 30}, nex[2];
static u32 ex[2][64][32];

static void dfs(int v, int d, u32 vis) {
    if (cnt >= CAP) return;
    if (d == m) { cnt += (v == m - 1); return; }
    u32 c = G[v] & ~vis;
    if (d < m - 1) c &= ~(1u << (m - 1));
    while (c) { int w = __builtin_ctz(c); c &= c - 1; dfs(w, d + 1, vis | 1u << w); if (cnt >= CAP) return; }
}

static void process(void) {
    int cls = (F[0] >> (m - 1)) & 1;          /* 1 = class B */
    for (int i = 0; i < m; i++) {
        G[i] = F[i];
        if (i > 0) G[i] |= 1u << (i - 1);
        if (i < m - 1) G[i] |= 1u << (i + 1);
    }
    cnt = 0; dfs(0, 1, 1u);
    total[cls]++;
    mhist[cls][cnt]++;
    if (cnt < minhp[cls]) { minhp[cls] = cnt; nex[cls] = 0; }
    if (cnt == minhp[cls] && nex[cls] < MAXEX) memcpy(ex[cls][nex[cls]++], F, sizeof F);
}

static void gen(int v, int lo) {
    while (v < m && need[v] == 0) { v++; lo = 0; }
    if (v == m) { process(); return; }
    for (int w = (lo > v + 1 ? lo : v + 1); w < m; w++) {
        if (need[w] == 0 || w == v + 1 || (v == 0 && w == m - 1 && 0) || ((F[v] >> w) & 1)) continue;
        if (w == v + 1) continue;                      /* F avoids P */
        if (v == 0 && need[0] == 2 && SPLK > 1 && (w % SPLK) != SPLI) continue;
        F[v] |= 1u << w; F[w] |= 1u << v; need[v]--; need[w]--;
        gen(v, w + 1);
        F[v] &= ~(1u << w); F[w] &= ~(1u << v); need[v]++; need[w]++;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: [CAP=12] [MAXEX=6] wcls m\n"); return 1; }
    m = atoi(argv[1]);
    if (getenv("CAP")) CAP = atoi(getenv("CAP"));
    if (getenv("MAXEX")) MAXEX = atoi(getenv("MAXEX"));
    if (m < 4 || m > 20 || CAP > 63 || MAXEX > 64) { fprintf(stderr, "4 <= m <= 20\n"); return 1; }
    if (getenv("SPLIT")) sscanf(getenv("SPLIT"), "%d/%d", &SPLI, &SPLK);
    memset(F, 0, sizeof F);
    for (int i = 0; i < m; i++) need[i] = 2;
    gen(0, 0);
    const char *name[2] = {"Z", "B"};
    for (int c = 0; c < 2; c++) {
        printf("CLASS %s m=%d F=%lld minhp=%d%s\n", name[c], m, total[c], minhp[c], minhp[c] >= CAP ? "+" : "");
        for (int h = 0; h <= CAP; h++) if (mhist[c][h]) printf("  HIST %s hp%s%d %d\n", name[c], h == CAP ? ">=" : "=", h, mhist[c][h]);
        for (int e = 0; e < nex[c]; e++) {
            printf("  EXT %s hp=%d F=", name[c], minhp[c]);
            for (int a = 0; a < m; a++) for (int b = a + 2; b < m; b++) if ((ex[c][e][a] >> b) & 1) printf(" %d-%d", a, b);
            printf("\n");
        }
    }
    return 0;
}
