/* Le pendu : devine le mot lettre par lettre (7 erreurs permises). */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/random.h>
static const char *mots[] = { "SOLEIL", "BASKET", "ORDINATEUR", "CLAVIER", "MONTAGNE", "CHOCOLAT", "ELEPHANT", "GIRAFE",
    "PROGRAMME", "TELEPHONE", "BIBLIOTHEQUE", "PAPILLON", "AVENTURE", "FROMAGE", "TRAMPOLINE", "BOULANGERIE", "DRAGON",
    "PYRAMIDE", "VOLCAN", "ASTRONAUTE", "CROISSANT", "PARAPLUIE", "KANGOUROU", "MARATHON", "NAVIGATEUR", "ARBITRE" };
static const char *dessin[8] = { "\n\n\n\n_____", "\n |\n |\n |\n_|___", " ____\n |\n |\n |\n_|___", " ____\n |  O\n |\n |\n_|___",
    " ____\n |  O\n |  |\n |\n_|___", " ____\n |  O\n | /|\\\n |\n_|___", " ____\n |  O\n | /|\\\n | /\n_|___", " ____\n |  O\n | /|\\\n | / \\\n_|___" };
int main(void) {
    unsigned r; getrandom(&r, sizeof r, 0);
    const char *mot = mots[r % (sizeof mots / sizeof *mots)];
    int n = strlen(mot), erreurs = 0; char vu[26] = { 0 }, ligne[64];
    printf("Le pendu ! Trouve le mot (%d lettres). Tape une lettre puis Entrée.\n", n);
    for (;;) {
        int reste = 0;
        printf("\n%s\n\nMot : ", dessin[erreurs]);
        for (int i = 0; i < n; i++) { if (vu[mot[i] - 'A']) printf("%c ", mot[i]); else { printf("_ "); reste++; } }
        printf("   (erreurs : %d/7)\n", erreurs);
        if (!reste) { printf("Bravo, tu as trouvé : %s !\n", mot); return 0; }
        if (erreurs == 7) { printf("Perdu... Le mot était %s.\n", mot); return 0; }
        printf("Lettre ? "); fflush(stdout);
        if (!fgets(ligne, sizeof ligne, stdin)) return 0;
        char c = ligne[0]; if (c >= 'a' && c <= 'z') c -= 32;
        if (c < 'A' || c > 'Z') { printf("Une lettre, s'il te plaît.\n"); continue; }
        if (vu[c - 'A']) { printf("Tu as déjà essayé %c.\n", c); continue; }
        vu[c - 'A'] = 1;
        if (!strchr(mot, c)) { erreurs++; printf("Raté, pas de %c.\n", c); }
    }
}
