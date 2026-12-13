/* motdepasse [longueur] : fabrique des mots de passe solides, au hasard (getrandom). */
#include <stdio.h>
#include <stdlib.h>
#include <sys/random.h>
int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 16; if (n < 8) n = 8; if (n > 64) n = 64;
    const char *lettres = "abcdefghijkmnopqrstuvwxyzABCDEFGHJKLMNPQRSTUVWXYZ23456789!?#%+=@";
    int nl = 64;
    printf("Cinq mots de passe de %d caractères :\n", n);
    for (int k = 0; k < 5; k++) {
        printf("  ");
        for (int i = 0; i < n; i++) { unsigned char b; do getrandom(&b, 1, 0); while (b >= 256 - 256 % nl); putchar(lettres[b % nl]); }
        putchar('\n');
    }
    printf("(motdepasse 24 pour des mots de passe plus longs)\n");
    return 0;
}
