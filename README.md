# enveloppe-convexe

Enveloppe convexe d'un ensemble de points du plan (algorithme incrémental), en C++.
Cours d'algorithmique géométrique : listes circulaires doublement chaînées, test « à gauche de », affichage avec SDL_bgi.

## Fichiers

| Fichier | Rôle |
|---|---|
| `point.h/.cpp` | classe `Point` et test `aGauche` (exercice 3) |
| `polygone.h/.cpp` | classes `Sommet` et `Polygone`, liste circulaire (exercice 2) |
| `affichage.h/.cpp` | `segment` et `trace` avec SDL_bgi (exercice 1) |
| `enveloppe.h/.cpp` | enveloppe de 3 points (exercice 4) et de n points (exercice 5) |
| `main.cpp` | programme de test graphique de l'exercice en cours |
| `test_point.cpp` | test sans graphique de `aGauche` (exercice 3) |

## Prérequis (macOS Apple Silicon)

SDL_bgi et SDL2 (Homebrew) :

```bash
brew install sdl2-compat sdl3
```

SDL2 est fourni par `sdl2-compat`, qui charge SDL3 au démarrage. Sans la ligne suivante, le programme s'arrête avec `signal SIGABRT` avant même `main`. À ajouter une fois pour toutes :

```bash
echo 'export DYLD_FALLBACK_LIBRARY_PATH=/opt/homebrew/lib:$DYLD_FALLBACK_LIBRARY_PATH' >> ~/.zshrc
source ~/.zshrc
```

## Compiler et lancer

Dans le dossier du code, en une seule commande (le programme ne se lance que si la compilation réussit) :

```bash
g++ -std=c++17 -Wall main.cpp affichage.cpp point.cpp polygone.cpp enveloppe.cpp -o enveloppe \
    -I/usr/local/include -I/opt/homebrew/include \
    -L/usr/local/lib -L/opt/homebrew/lib -lSDL_bgi -lSDL2 && ./enveloppe
```

Pense à **recompiler après chaque changement** : relancer `./enveloppe` seul exécute l'ancienne version.

Dans la fenêtre graphique, clique dessus puis appuie sur une touche pour passer à l'étape suivante ou fermer.

Pour ne plus retaper la commande, ajoute un alias dans `~/.zshrc` :

```bash
alias enveloppe-run='g++ -std=c++17 -Wall main.cpp affichage.cpp point.cpp polygone.cpp enveloppe.cpp -o enveloppe -I/usr/local/include -I/opt/homebrew/include -L/usr/local/lib -L/opt/homebrew/lib -lSDL_bgi -lSDL2 && ./enveloppe'
```

Puis `enveloppe-run` dans le dossier du code.

## Ce qu'on doit voir, exercice par exercice

| Exercice | Contenu | Résultat attendu |
|---|---|---|
| 1 | `segment`, `trace` | deux diagonales blanches en croix sur fond noir |
| 2 | `ajouteSommet`, `supprimeSommet`, destructeur | un pentagone ; après une touche, un quadrilatère sans le sommet (650,350) |
| 3 | `Point::aGauche` | 8 lignes `OK` puis « Tous les tests passent » (programme sans graphique, voir plus bas) |
| 4 | enveloppe de 3 points | un triangle (200,100), (600,150), (400,500), deux fois ; le terminal affiche `Essai 0` et `Essai 1` avec les sommets dans le même ordre |
| 5 | enveloppe de n points | 12 petits cercles et un polygone convexe à 8 côtés qui les entoure |

L'axe y est retourné à l'affichage (`segment` utilise `getmaxy() - y`) : l'écran suit le repère mathématique du cours, y vers le haut.

### Exercice 3 : test sans graphique

```bash
g++ -std=c++17 -Wall test_point.cpp point.cpp -o test_point && ./test_point
```

### Exercice 5 : points aléatoires

```bash
./enveloppe        # jeu de 12 points fixes
./enveloppe 30     # 30 points aléatoires
./enveloppe 100    # 100 points aléatoires
```

Le cours suppose qu'il n'y a pas trois points alignés. Avec des points aléatoires, c'est très rarement le cas ; si le tracé a un défaut, relance.

## Revenir à un exercice particulier

Chaque exercice correspond à un commit. Pour pouvoir y revenir facilement, on pose une étiquette (tag) sur chacun, une seule fois :

```bash
git tag exo1 01233d9
git tag exo2 e0a7d84
git tag exo3 cc8d599
git tag exo4 d28a30a
git tag exo5 9d3c057
git push --tags          # facultatif : publie les étiquettes sur GitHub
```

Vérifier : `git tag`.

### Regarder un exercice en place

Avant, il faut que tout soit commité ou mis de côté (`git status` doit être propre, sinon `git stash`).

```bash
git switch --detach exo3     # se place sur l'exercice 3
# ... compiler et lancer comme plus haut ...
git switch main              # revenir à la dernière version
```

### Lancer un ancien exercice sans toucher à ton dossier

On crée une copie de travail séparée, dans un autre dossier :

```bash
git worktree add ../exo3 exo3
cd ../exo3
# ... compiler et lancer comme plus haut ...
cd -
git worktree remove ../exo3   # supprimer la copie quand on n'en a plus besoin
```

### Voir ce qu'un exercice a changé

```bash
git show exo3                 # le commit de l'exercice 3
git diff exo2 exo3            # ce qui change entre les exercices 2 et 3
git diff exo4 exo5 -- enveloppe.cpp
```

### Récupérer un seul fichier d'un exercice

```bash
git restore --source exo2 polygone.cpp    # remet polygone.cpp tel qu'à l'exercice 2
```

Le fichier devient une modification non commitée. Pour annuler et retrouver la version commitée : `git restore polygone.cpp`.

## Résumé de l'algorithme (exercice 5)

1. Trier les points par abscisse croissante (puis par ordonnée en cas d'égalité).
2. Construire l'enveloppe des 3 premiers points (triangle, sens trigonométrique).
3. Ajouter les autres points un à un : à partir du sommet d'abscisse maximale, tourner dans les deux sens tant que le nouveau point est à droite du côté, supprimer les sommets de cette chaîne, puis insérer le point entre les deux extrémités.

Complexité : O(n log n), dominée par le tri.