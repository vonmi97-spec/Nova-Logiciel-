# Nova-Logiciel-

Le catalogue de logiciels de **Nova OS**. L'appli **Logiciels** de Nova lit `catalogue.txt` et installe les paquets en un clic, en HTTPS.

| Logiciel | Catégorie | Description |
|---|---|---|
| pendu | Jeux | Le jeu du pendu, en français |
| morpion | Jeux | Le morpion contre l'ordinateur (imbattable !) |
| jeu2048 | Jeux | Le 2048 : fais glisser les tuiles avec z, q, s, d |
| motdepasse | Outils | Fabrique des mots de passe solides au hasard |
| convertir | Outils | Températures, distances, poids et vitesses |
| minuteur | Outils | Compte à rebours |
| jq | Linux | Le vrai jq d'Ubuntu (JSON), avec ses 3 bibliothèques |

## Comment c'est rangé

- `catalogue.txt` : une ligne par logiciel : `nom|catégorie|taille|description|paquet`.
- `paquets/*.npq` : les paquets Nova. Chacun commence par un en-tête texte (`NOVAPAQ1`, `nom:`, une ligne `fichier: nom taille` par fichier, puis `fin`), suivi des fichiers bout à bout. Nova range les programmes dans `/Programmes` et les bibliothèques (`.so`) dans `/lib`.
- `sources/` : le code C des programmes écrits pour Nova (compilés avec `musl-gcc -static`).
- `faire_catalogue.py` : refait les paquets et le catalogue.

## Ajouter un logiciel

1. Mets le programme dans `programmes/` (et ses bibliothèques dans `bibliotheques/`). C'est un programme Linux x86-64 : statique, ou dynamique avec ses `.so`.
2. Ajoute une ligne dans la liste `LOGICIELS` de `faire_catalogue.py`.
3. Lance `python3 faire_catalogue.py`, puis envoie (commit + push).

Il apparaît dans Nova au prochain chargement du catalogue.

## Licences

- Les programmes de `sources/` ont été écrits pour Nova : libre à toi de les utiliser et de les modifier.
- **jq** : licence MIT, code source sur https://github.com/jqlang/jq.
- **libonig** (Oniguruma) : licence BSD, sur https://github.com/kkos/oniguruma.
- **libm.so.6** : fait partie de la bibliothèque GNU C (glibc, licence LGPL 2.1). Son code source est sur https://www.gnu.org/software/libc/, et la version exacte se trouve dans le paquet source `glibc` d'Ubuntu 24.04.
- Ces trois fichiers sont copiés tels quels depuis Ubuntu 24.04.
