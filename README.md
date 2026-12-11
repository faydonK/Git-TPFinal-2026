# TP Final : *Travailler en équipe avec Git et GitHub*

> Votre équipe de 3 développeurs·euses reprend un petit **jeu de la vie** en C, en console. Le programme actuel sait générer une grille aléatoire et calculer la génération suivante… mais la CI est rouge sur `main` et il manque des fonctionnalités. Vous avez 1h30 pour livrer la **version 1.0.0**.
>
> Vous travaillerez comme dans une vraie équipe : une branche par fonctionnalité, des Pull Requests relues par vos collègues, une branche `main` protégée, des tests automatiques, et une release taguée à la fin.

### Modalités

Durée : **1h30**

Ce TP est à faire par **groupes de 3**. Si vous n'êtes que 2, voir la section [Groupes de 2](#groupes-de-2).

### Livrables

Le seul livrable attendu est **l'URL du repo GitHub de travail**, à déposer sur MyGES dans les délais de rendu du TP. Le repo GitHub doit être **public**.

⚠️ **Ne supprimez aucune branche** (ni en local, ni sur GitHub), même après un merge : elles servent à la correction.

### Ressources autorisées

Vous avez accès à toutes les ressources fournies en cours (supports PDF, cheat sheet, etc.) et à la documentation officielle (git-scm.com, docs.github.com, cppreference.com, pages `man`). Vous n'avez **pas** l'autorisation d'utiliser des LLMs et IA génératives (ChatGPT, Copilot, Claude, etc.), ni pour les commandes, ni pour le code. Vous n'avez pas non plus le droit de communiquer avec les étudiants des autres groupes.

### Prérequis

- Git configuré avec **votre** nom et **votre** email GitHub (`git config --global user.name` / `user.email`) : c'est ce qui permet de savoir qui a fait quoi. 
  **OU**
  Un fichier `people.txt` ajouté à la racine du projet, associant votre pseudo et votre nom.
- `gcc` et `make` :
  - macOS : `xcode-select --install`
  - Linux : `sudo apt install build-essential`
  - Windows : **WSL** recommandé (puis la commande Linux ci-dessus), ou MSYS2.

```bash
make          # compile le programme ./gameoflife
make run      # compile et lance le jeu
make test     # compile et lance les tests
make clean    # supprime les exécutables
```

---

# Le projet de départ

```
.
├── Makefile
├── src/
│   ├── main.c        # Boucle principale et menu (switch)
│   ├── grid.c/.h     # Structure Cell, allocation / copie / libération de la grille
│   ├── rules.c/.h    # Règles de Conway : voisines, état suivant, génération suivante
│   └── display.c/.h  # Affichage de la grille et du menu, saisie d'un entier (askInt)
├── tests/
│   └── test_rules.c  # Tests des règles (make test)
└── .github/workflows/
    └── ci.yml        # CI GitHub Actions : make + make test à chaque push et PR
```

**Rappel des règles du jeu de la vie** : sur une grille, chaque cellule est vivante ou morte. À chaque génération, en comptant ses 8 voisines :
- une cellule morte avec **exactement 3** voisines vivantes devient vivante ;
- une cellule vivante avec **2 ou 3** voisines vivantes reste vivante ;
- dans tous les autres cas, elle meurt (ou reste morte).

Quelques conventions du projet :
- La grille fait `GRID_SIZE` × `GRID_SIZE` cellules (`src/grid.h`). Une cellule vaut `DEAD` ou `ALIVE`.
- Toute grille allouée est libérée avec `freeGrid()`. Toute allocation et toute ouverture de fichier est vérifiée.
- Le code compile **sans aucun warning** (`-Wall -Wextra -Werror`) : un warning casse la compilation, et donc la CI.

---

# Règles de l'équipe

## Branches

- `main` est la branche de production. **Personne ne pousse directement dessus** : tout passe par une Pull Request.
- Une branche par fonctionnalité, créée depuis `main` à jour :
  - `feature/<sujet>` pour une fonctionnalité, ex. `feature/fichiers`
  - `fix/<sujet>` pour une correction de bug, ex. `fix/compte-voisines`

## Commits

Vos messages de commit suivent la convention [*Conventional Commits*](https://www.conventionalcommits.org/fr/) :

```
<type>(<portée>): <description à l'impératif>
```

| Type | Usage | Exemple |
|---|---|---|
| `feat` | Nouvelle fonctionnalité | `feat(fichiers): ajoute la sauvegarde de la grille` |
| `fix` | Correction de bug | `fix(rules): exclut la cellule elle-même du compte des voisines` |
| `test` | Ajout ou modification de tests | `test(grid): teste le comptage des cellules vivantes` |
| `refactor` | Réorganisation du code sans changer le comportement | `refactor(display): extrait la lecture d'une chaîne` |
| `docs` | Documentation | `docs: ajoute la liste des contributeurs` |
| `chore` | Build, configuration, maintenance | `chore: ignore le dossier saves` |
| `merge` | Commit de merge **manuel** | `merge: intègre main dans feature/jane-fichiers` |

Exigences :
- **Au moins 4 commits par personne** sur sa branche de fonctionnalité, chacun cohérent et **qui compile** (un commit = une étape logique). Les commits `update`, `wip`, `test`, `aaa`… sont pénalisés.
- Aucun exécutable ni fichier généré ne doit être commité (vérifiez `git status` avant chaque commit).
- Si un merge ou un rebase a provoqué un **conflit**, indiquez-le dans la **description** du commit concerné (pas dans le titre) : quels fichiers, et comment vous l'avez résolu (quels éléments de quelle branche vous avez choisi de garder).

## Pull Requests

- Titre clair, description qui explique **ce qui a été fait** et **comment le tester**.
- La **CI doit être verte** (✅) avant de merger.
- Au moins **1 approbation** d'un·e autre membre de l'équipe avant de merger.
- La personne qui relit **récupère la branche, compile et teste réellement le jeu** avant d'approuver.

---

# Déroulé

| Temps indicatif | Phase | Qui |
|---|---|---|
| 0:00 – 0:10 | 1. Mise en place | Tous |
| 0:10 – 0:25 | 2. Hotfix : la CI est rouge | Élève 3 (les autres commencent la phase 3) |
| 0:10 – 0:55 | 3. Développement des fonctionnalités | Tous |
| 0:55 – 1:20 | 4. Intégration (Pull Requests) | Tous |
| 1:20 – 1:30 | 5. Release v1.0.0 | Élève 1 |

## Phase 1 — Mise en place

**Élève 1** :
1. Forker le repository https://github.com/SarahSch19/Git-TPFinal-2026. Le nom du fork doit contenir le numéro de votre groupe, par exemple `Git-TPFinal-G1`.
2. Dans l'onglet **Actions** du fork, **activer les workflows** (ils sont désactivés par défaut sur un fork).
3. Ajouter les deux autres membres ainsi que l'enseignante (`SarahSch19`) en tant que collaborateurs.
4. Cloner le fork, créer à la racine un fichier `CONTRIBUTEURS.md` avec l'association rôle / nom réel / pseudo GitHub, puis le commiter et le pousser **directement sur `main`** (c'est le seul commit autorisé sur `main` !) :
   ```
   | Rôle    | Nom        | Pseudo GitHub |
   |---------|------------|---------------|
   | Élève 1 | Jane Doe   | janedoe42     |
   ```
5. **Protéger la branche `main`** (*Settings → Branches* ou *Settings → Rules → Rulesets*) :
   - obligation de passer par une Pull Request ;
   - au moins 1 approbation requise ;
   - la règle s'applique aussi aux administrateurs (pas de contournement).

**Élèves 2 et 3** : une fois invités, acceptez l'invitation et clonez le fork (pas le repo de l'enseignante !).

**Tous** : compilez et lancez le jeu (`make run`), puis les tests (`make test`). Que constatez-vous ?

> ⚠️ **Piège des forks** : quand vous ouvrirez une Pull Request, GitHub proposera par défaut de l'ouvrir vers le repo **d'origine** (`SarahSch19/...`). Vérifiez toujours que le *base repository* est **votre fork**.

## Phase 2 — Hotfix : la CI est rouge (Élève 3)

> 🐛 *Ticket #1 :* « Depuis le dernier commit, la CI échoue sur `main` (4 tests en échec). En plus, les motifs ne se comportent pas comme prévu : un clignotant se transforme en bloc au lieu d'osciller. »

**Élève 3** :

1. Créer la branche `fix/compte-voisines` depuis `main`.
2. Trouver et corriger le bug (indice : lisez le résultat de `make test`). **Ne modifiez pas les tests** pour les faire passer : c'est le code qui est faux.
3. Vérifier que `make test` passe en local, commit, push, puis ouvrir une Pull Request vers `main` : la CI doit être verte.
4. **Élève 1** relit, teste et approuve. **Élève 3** merge la PR avec **« Squash and merge »**.

Une fois le hotfix sur `main`, les deux autres doivent le récupérer dans leur branche de fonctionnalité **sans attendre la fin de leur travail** (c'est ce qui se passe en entreprise) :
- **Élève 1** : récupère le hotfix en faisant un **rebase** de sa branche sur `main`.
- **Élève 2** : a des modifications **non commitées** en cours. Il les met de côté avec **`git stash`**, intègre `main` dans sa branche avec un **merge**, puis récupère son travail avec **`git stash pop`**.

> 💡 Rappel : une branche déjà poussée puis rebasée a un historique différent de sa version distante. Un simple `git push` est refusé ; il faut utiliser `git push --force-with-lease`, qui écrase la branche distante **seulement si personne d'autre n'a poussé dessus entre-temps**. Ne faites jamais ça sur une branche partagée comme `main`.

c

Les trois fonctionnalités modifient toutes `printMenu()`, le `switch` de `main.c` et, pour certaines, le `Makefile` et les tests. **C'est volontaire** : vous aurez des conflits à résoudre en phase 4.

### Élève 1 — Sauvegarde et chargement (`feature/<prenom>-fichiers`)

Format d'un fichier de grille : `GRID_SIZE` lignes de `GRID_SIZE` caractères, `X` pour une cellule vivante, `.` pour une cellule morte, sans espace.

- [ ] Le code de cette fonctionnalité est dans de nouveaux fichiers `src/file.c` / `src/file.h`, ajoutés au `Makefile`.
- [ ] **Option 3** : demande un nom (ex. `essai`) et sauvegarde la grille courante dans `saves/essai.txt`. Un message confirme la sauvegarde ou indique l'erreur.
- [ ] **Option 4** : demande un chemin de fichier et charge la grille. Si le fichier n'existe pas ou est invalide (mauvaise taille, caractère inconnu), un message d'erreur s'affiche et **la grille courante est conservée**. Après un chargement réussi, le compteur de génération repart à 0.
- [ ] Le dossier `patterns/` contient au moins 3 motifs connus prêts à charger, par exemple `blinker.txt`, `glider.txt`, `block.txt` (cherchez « jeu de la vie motifs »).
- [ ] Les fichiers de `patterns/` sont versionnés, mais **pas** les sauvegardes : modifiez le `.gitignore` pour ignorer le contenu de `saves/`, tout en gardant le dossier dans le repo grâce à un fichier `saves/.gitkeep`. Vérifiez avec `git status`.
- [ ] Pas de fuite mémoire : toute grille chargée remplace l'ancienne, qui est libérée.

### Élève 2 — Simulation et statistiques (`feature/<prenom>-simulation`)

- [ ] Dans `src/grid.c` / `grid.h`, deux nouvelles fonctions :
  - `int countAliveCells(Cell **grid)` : nombre de cellules vivantes ;
  - `int gridsAreEqual(Cell **a, Cell **b)` : 1 si les deux grilles sont identiques, 0 sinon.
- [ ] Sous chaque grille affichée, le nombre de cellules vivantes est indiqué : `Population : 42 cellules`.
- [ ] **Option 2** : demande un nombre N (entre 1 et 1000, redemander sinon) puis enchaîne N générations en affichant chacune d'elles.
- [ ] La simulation s'arrête avant N avec un message si :
  - la population est **éteinte** : `Population éteinte à la génération 37.` ;
  - la population est **stable** (la grille n'a pas changé depuis la génération précédente) : `Population stable depuis la génération 52.`
- [ ] Des tests pour `countAliveCells()` et `gridsAreEqual()` sont ajoutés dans `tests/test_rules.c`, et le `Makefile` est à jour pour les compiler.

### Élève 3 — Paramètres (`feature/<prenom>-parametres`)

*À commencer une fois le hotfix ouvert en PR.*

- [ ] De nouveaux fichiers `src/settings.c` / `src/settings.h` définissent une structure `Settings` (symbole vivant, symbole mort, densité, bords toriques) et une fonction `Settings *getSettings(void)` qui retourne les réglages courants (valeurs par défaut : `X`, `.`, 50 %, désactivé). Ils sont ajoutés au `Makefile`.
- [ ] **Option 5** ouvre un sous-menu :
  ```
  1 - Changer les symboles
  2 - Nouvelle grille aléatoire (densité au choix)
  3 - Activer / désactiver les bords toriques
  0 - Retour
  ```
- [ ] **Symboles** : l'utilisateur choisit les caractères des cellules vivantes et mortes ; `printGrid()` les utilise.
- [ ] **Densité** : l'utilisateur saisit un pourcentage (0 à 100) ; une nouvelle grille est générée avec ce pourcentage de cellules vivantes (en moyenne), l'ancienne est libérée et le compteur de génération repart à 0.
- [ ] **Bords toriques** : quand l'option est activée, la grille « se referme sur elle-même » : la voisine de gauche d'une cellule de la première colonne est dans la dernière colonne, etc. `countNeighboursAlive()` en tient compte.
- [ ] Un test vérifie le comptage des voisines en mode torique (cellule dans un coin), dans `tests/test_rules.c`.

## Phase 4 — Intégration

Les Pull Requests sont intégrées **dans cet ordre**, chacune avec une méthode différente. Attendez que la précédente soit mergée avant de passer à la suivante. Après chaque résolution de conflit : `make`, `make test` et `make run` doivent fonctionner **avant** de pousser.

### PR 1 — Simulation (Élève 2 → `main`)

1. **Élève 2** ouvre la PR et demande la review de l'Élève 1.
2. **Élève 1** teste la branche en local et fait une review **« Request changes »** avec au moins un commentaire **sur une ligne de code** précise (amélioration réelle : vérification manquante, fuite mémoire, nommage…).
3. **Élève 2** répond au commentaire, pousse un commit de correction sur la même branche.
4. **Élève 1** vérifie, **résout la conversation** et **approuve**.
5. **Élève 2** merge avec **« Create a merge commit »**.

### PR 2 — Paramètres (Élève 3 → `main`)

1. **Élève 3** ouvre la PR : GitHub signale des **conflits** avec `main`.
2. **Élève 3** résout les conflits **en local** en faisant un **rebase** de sa branche sur la dernière version de `main`. Le menu doit contenir les options 1, 2 et 5, les deux fonctionnalités doivent marcher, et tous les tests passer. Puis il pousse avec `--force-with-lease`.
3. **Élève 2** relit, teste et approuve.
4. **Élève 3** merge avec **« Rebase and merge »**.

### PR 3 — Fichiers (Élève 1 → `main`)

1. **Élève 1** ouvre la PR : nouveaux conflits.
2. **Élève 1** résout les conflits **en local** en faisant un **merge de `main` dans sa branche** (commit `merge: ...` avec les conflits détaillés dans la description). Attention : la sauvegarde et le chargement doivent rester compatibles avec les symboles personnalisés de l'Élève 3 (le fichier utilise toujours `X` et `.`).
3. **Élève 3** relit, teste et approuve.
4. **Élève 1** merge avec **« Squash and merge »**.

## Phase 5 — Release (Élève 1)

1. Mettre à jour son `main` local, puis vérifier que **tout fonctionne** : compilation sans warning, tests verts, les 6 options du menu. Si un bug apparaît, il se corrige via une branche `fix/...` et une PR, jamais directement sur `main`.
2. Créer un **tag annoté** `v1.0.0` sur le dernier commit de `main` et le pousser sur GitHub :
   ```bash
   git tag -a v1.0.0 -m "Version 1.0.0 : fichiers, simulation, paramètres"
   git push origin v1.0.0
   ```
3. Sur GitHub, créer une **Release** à partir de ce tag, avec en notes de version la liste des fonctionnalités et du correctif (liens vers les PR).

---

# Barème indicatif (/20)

| Critère | Points |
|---|---|
| Mise en place : fork, Actions, collaborateurs, `CONTRIBUTEURS.md`, protection de `main` effective | 2 |
| Nommage des branches et des commits, commits atomiques (≥ 4 par personne), aucun binaire commité | 4 |
| Hotfix : branche `fix/`, PR avec CI verte, squash, puis intégration par rebase (Élève 1) et stash + merge (Élève 2) | 3 |
| Pull Requests : descriptions, review « Request changes », réponse, correction, résolution, approbations | 3 |
| Conflits : résolus avec la méthode demandée, mentionnés dans les commits, aucun marqueur `<<<<<<<` restant | 4 |
| Fonctionnalités : les 3 fonctionnalités marchent sur `main`, la CI y est verte | 3 |
| Release : tag annoté `v1.0.0` et Release GitHub | 1 |

La contribution de chacun est évaluée à partir de l'historique Git et GitHub : un·e élève sans commits ni reviews n'aura pas la même note que le reste du groupe.

# Groupes de 2

- L'Élève 1 réalise aussi le hotfix (phase 2) ; l'Élève 2 le relit et le récupère par stash + merge.
- La fonctionnalité « Paramètres » et la PR 2 ne sont pas demandées (le menu final n'a pas d'option 5).
- Les reviews de la phase 4 sont faites par l'autre membre du binôme.

# Bonus (si vous avez fini)

- Ajoutez à la protection de `main` l'obligation que la CI passe (*Require status checks to pass*) et que toutes les conversations soient résolues.
- Ajoutez au README une section « Historique » contenant la sortie de `git log --oneline --graph --all` et expliquez en quelques lignes la différence visible entre les trois méthodes de merge utilisées en phase 4.

*À vos terminaux !*
