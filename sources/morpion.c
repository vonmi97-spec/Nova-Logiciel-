/* Le morpion contre l'ordinateur (qui joue parfaitement : essaie au moins de faire match nul !). */
#include <stdio.h>
static char g[9];
static int gagnant(void) {
    static const int L[8][3] = { {0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6} };
    for (int i = 0; i < 8; i++) if (g[L[i][0]] != ' ' && g[L[i][0]] == g[L[i][1]] && g[L[i][1]] == g[L[i][2]]) return g[L[i][0]];
    for (int i = 0; i < 9; i++) if (g[i] == ' ') return 0;
    return 'N';
}
static int minimax(int ordi) {
    int w = gagnant(); if (w == 'O') return 10; if (w == 'X') return -10; if (w == 'N') return 0;
    int best = ordi ? -100 : 100;
    for (int i = 0; i < 9; i++) if (g[i] == ' ') {
        g[i] = ordi ? 'O' : 'X'; int s = minimax(!ordi); g[i] = ' ';
        if (ordi ? s > best : s < best) best = s;
    }
    return best;
}
static void montrer(void) {
    printf("\n");
    for (int l = 0; l < 3; l++) {
        printf("  ");
        for (int c = 0; c < 3; c++) { char v = g[l * 3 + c]; printf(" %c %s", v == ' ' ? '1' + l * 3 + c : v, c < 2 ? "|" : ""); }
        printf(l < 2 ? "\n  ---+---+---\n" : "\n");
    }
}
int main(void) {
    for (int i = 0; i < 9; i++) g[i] = ' ';
    printf("Le morpion ! Tu as les X. Tape le numéro d'une case (1 à 9).\n");
    for (;;) {
        montrer();
        int w = gagnant();
        if (w) { printf(w == 'X' ? "\nTu as gagné ! Incroyable !\n" : w == 'O' ? "\nL'ordinateur a gagné.\n" : "\nMatch nul, bien joué.\n"); return 0; }
        char ligne[32]; printf("Ta case ? "); fflush(stdout);
        if (!fgets(ligne, sizeof ligne, stdin)) return 0;
        int c = ligne[0] - '1';
        if (c < 0 || c > 8 || g[c] != ' ') { printf("Case impossible.\n"); continue; }
        g[c] = 'X';
        if (gagnant()) continue;
        int best = -100, coup = -1;
        for (int i = 0; i < 9; i++) if (g[i] == ' ') { g[i] = 'O'; int s = minimax(0); g[i] = ' '; if (s > best) { best = s; coup = i; } }
        g[coup] = 'O'; printf("L'ordinateur joue en %d.\n", coup + 1);
    }
}
