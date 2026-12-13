/* minuteur [secondes] : compte à rebours (60 secondes par défaut). */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(int argc, char **argv) {
    int s = argc > 1 ? atoi(argv[1]) : 60; if (s < 1) s = 1; if (s > 3600) s = 3600;
    printf("Minuteur : %d secondes.\n", s);
    for (int r = s; r > 0; r--) {
        if (r == s || r % 10 == 0 || r <= 5) { printf("  %02d:%02d\n", r / 60, r % 60); fflush(stdout); }
        struct timespec t = { 1, 0 }; nanosleep(&t, 0);
    }
    printf("Temps écoulé ! *** DRING DRING ***\n");
    return 0;
}
