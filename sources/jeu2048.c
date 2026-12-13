/* 2048 : fais glisser les tuiles avec z (haut), q (gauche), s (bas), d (droite) puis Entrée. */
#include <stdio.h>
#include <string.h>
#include <sys/random.h>
static int t[4][4], score;
static unsigned hasard(void) { unsigned r; getrandom(&r, sizeof r, 0); return r; }
static void ajouter(void) {
    int libres[16], n = 0;
    for (int i = 0; i < 16; i++) if (!t[i / 4][i % 4]) libres[n++] = i;
    if (!n) return;
    int k = libres[hasard() % n]; t[k / 4][k % 4] = hasard() % 10 ? 2 : 4;
}
static int glisser_ligne(int *l) {                 /* vers la gauche */
    int v[4], n = 0, bouge = 0;
    for (int i = 0; i < 4; i++) if (l[i]) v[n++] = l[i];
    for (int i = 0; i + 1 < n; i++) if (v[i] == v[i + 1]) { v[i] *= 2; score += v[i]; memmove(v + i + 1, v + i + 2, (n - i - 2) * sizeof *v); n--; }
    for (int i = 0; i < 4; i++) { int nv = i < n ? v[i] : 0; if (nv != l[i]) bouge = 1; l[i] = nv; }
    return bouge;
}
static int jouer(char c) {
    int bouge = 0;
    for (int k = 0; k < 4; k++) {
        int l[4];
        for (int i = 0; i < 4; i++) l[i] = c == 'q' ? t[k][i] : c == 'd' ? t[k][3 - i] : c == 'z' ? t[i][k] : t[3 - i][k];
        bouge |= glisser_ligne(l);
        for (int i = 0; i < 4; i++) { if (c == 'q') t[k][i] = l[i]; else if (c == 'd') t[k][3 - i] = l[i]; else if (c == 'z') t[i][k] = l[i]; else t[3 - i][k] = l[i]; }
    }
    return bouge;
}
static int bloque(void) {
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) {
        if (!t[i][j]) return 0;
        if (j < 3 && t[i][j] == t[i][j + 1]) return 0;
        if (i < 3 && t[i][j] == t[i + 1][j]) return 0;
    }
    return 1;
}
int main(void) {
    ajouter(); ajouter();
    printf("2048 ! z = haut, q = gauche, s = bas, d = droite (puis Entrée). Atteins la tuile 2048.\n");
    for (;;) {
        printf("\n  Score : %d\n  +------+------+------+------+\n", score);
        for (int i = 0; i < 4; i++) {
            printf("  |");
            for (int j = 0; j < 4; j++) { if (t[i][j]) printf(" %4d |", t[i][j]); else printf("      |"); }
            printf("\n  +------+------+------+------+\n");
        }
        for (int i = 0; i < 16; i++) if (t[i / 4][i % 4] == 2048) { printf("Tu as fait 2048 ! Bravo !\n"); return 0; }
        if (bloque()) { printf("Plus aucun coup possible. Score final : %d\n", score); return 0; }
        char ligne[32]; printf("Coup ? "); fflush(stdout);
        if (!fgets(ligne, sizeof ligne, stdin)) return 0;
        char c = ligne[0]; if (c >= 'A' && c <= 'Z') c += 32;
        if (c != 'z' && c != 'q' && c != 's' && c != 'd') { printf("Utilise z, q, s ou d.\n"); continue; }
        if (jouer(c)) ajouter();
    }
}
