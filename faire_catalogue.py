#!/usr/bin/env python3
# Fabrique les paquets Nova (.npq) et le catalogue (catalogue.txt).
#
# Un paquet .npq : un en-tête texte, puis les fichiers bout à bout.
#   NOVAPAQ1
#   nom: jq
#   fichier: jq 31264
#   fichier: libjq.so.1 361640
#   fin
#   <les octets de jq><les octets de libjq.so.1>
# Nova range chaque fichier : un programme dans /Programmes, une bibliothèque (.so) dans /lib.
import os, sys
ICI = os.path.dirname(os.path.abspath(__file__))
LOGICIELS = [
    # nom, catégorie, description, fichiers
    ("pendu", "Jeux", "Le jeu du pendu, en français", ["programmes/pendu"]),
    ("morpion", "Jeux", "Le morpion contre l'ordinateur (imbattable !)", ["programmes/morpion"]),
    ("jeu2048", "Jeux", "Le célèbre 2048 : fais glisser les tuiles avec z, q, s, d", ["programmes/jeu2048"]),
    ("motdepasse", "Outils", "Fabrique des mots de passe solides au hasard", ["programmes/motdepasse"]),
    ("convertir", "Outils", "Convertit températures, distances, poids et vitesses", ["programmes/convertir"]),
    ("minuteur", "Outils", "Compte à rebours : minuteur 90", ["programmes/minuteur"]),
    ("jq", "Linux", "Le vrai jq d'Ubuntu, pour lire et calculer du JSON (avec 3 bibliothèques)",
        ["programmes/jq", "bibliotheques/libjq.so.1", "bibliotheques/libonig.so.5", "bibliotheques/libm.so.6"]),
]
def taille_txt(n): return "%d Ko" % ((n + 1023) // 1024) if n < 1024 * 1024 else "%.1f Mo" % (n / 1048576)
os.makedirs(os.path.join(ICI, "paquets"), exist_ok=True)
lignes = ["# Catalogue des logiciels de Nova OS",
          "# nom|catégorie|taille|description|paquet (le chemin est relatif à ce fichier)"]
for nom, cat, desc, fichiers in LOGICIELS:
    tete = "NOVAPAQ1\nnom: %s\n" % nom; corps = b""
    for f in fichiers:
        d = open(os.path.join(ICI, f), "rb").read()
        tete += "fichier: %s %d\n" % (os.path.basename(f), len(d)); corps += d
    paquet = (tete + "fin\n").encode() + corps
    open(os.path.join(ICI, "paquets", nom + ".npq"), "wb").write(paquet)
    lignes.append("%s|%s|%s|%s|paquets/%s.npq" % (nom, cat, taille_txt(len(paquet)), desc, nom))
open(os.path.join(ICI, "catalogue.txt"), "w").write("\n".join(lignes) + "\n")
print("\n".join(lignes))
