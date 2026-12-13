/* convertir : températures, distances, poids et vitesses. Exemple : convertir 25 c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void aide(void) {
    printf("Exemples :\n  convertir 25 c     (degrés Celsius → Fahrenheit)\n  convertir 77 f     (Fahrenheit → Celsius)\n"
           "  convertir 10 km    (kilomètres → miles)\n  convertir 6 mi     (miles → kilomètres)\n"
           "  convertir 70 kg    (kilos → livres)\n  convertir 150 lb   (livres → kilos)\n"
           "  convertir 180 cm   (centimètres → pieds et pouces)\n  convertir 100 kmh  (km/h → mètres par seconde)\n");
}
int main(int argc, char **argv) {
    if (argc < 3) { aide(); return 0; }
    double v = atof(argv[1]); const char *u = argv[2];
    if (!strcmp(u, "c")) printf("%.1f °C = %.1f °F\n", v, v * 9 / 5 + 32);
    else if (!strcmp(u, "f")) printf("%.1f °F = %.1f °C\n", v, (v - 32) * 5 / 9);
    else if (!strcmp(u, "km")) printf("%.2f km = %.2f miles\n", v, v / 1.609344);
    else if (!strcmp(u, "mi")) printf("%.2f miles = %.2f km\n", v, v * 1.609344);
    else if (!strcmp(u, "kg")) printf("%.1f kg = %.1f livres\n", v, v / 0.45359237);
    else if (!strcmp(u, "lb")) printf("%.1f livres = %.1f kg\n", v, v * 0.45359237);
    else if (!strcmp(u, "cm")) { double p = v / 2.54; printf("%.0f cm = %d pieds %.1f pouces\n", v, (int)(p / 12), p - 12 * (int)(p / 12)); }
    else if (!strcmp(u, "kmh")) printf("%.1f km/h = %.2f m/s\n", v, v / 3.6);
    else aide();
    return 0;
}
