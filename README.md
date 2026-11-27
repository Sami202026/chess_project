# Moteur d'Échecs en C (Terminal & IA Minimax)

Un moteur d'échecs complet développé en langage **C pur**, conçu pour fonctionner nativement sur les terminaux **macOS et Linux**. Le projet implémente l'intégralité des règles officielles, une intelligence artificielle à 3 niveaux (jusqu'à l'algorithme Minimax), un système de sauvegarde et une interface graphique textuelle avancée utilisant les codes ANSI et Unicode.

---

## Fonctionnalités Principales

### Moteur de Règles Complet
* **Validation stricte des déplacements :** Calcul vectoriel des trajectoires et détection des obstacles pour chaque type de pièce.
* **Gestion de l'Échec :** Détection en temps réel de la mise en échec et prévention automatique de l'auto-mise en échec par simulation de coup.
* **Règles spéciales officielles :**
  * **Roque (Petit et Grand) :** Suivi d'état du Roi et des Tours pour valider les conditions réglementaires.
  * **Prise En Passant :** Mémorisation éphémère des doubles pas de pions au tour précédent.
  * **Promotion :** Transformation d'un pion atteignant la dernière rangée (Reine, Tour, Fou ou Cavalier).
* **Détection automatique de fin de partie :** Arrêt propre et verdict automatique en cas d'**Échec et Mat**, de **Pat** (match nul par blocage) ou de **défaite au temps**.

### Intelligence Artificielle (3 Niveaux)
* **Niveau 1 — Facile (Aléatoire) :** Sélection aléatoire parmi la liste des coups légaux disponibles.
* **Niveau 2 — Normal (Glouton) :** Évaluation immédiate du gain matériel pour privilégier les captures rentables.
* **Niveau 3 — Hardcore (Minimax - Profondeur 2) :** Exploration d'arbre de décision anticipant la meilleure réplique adverse afin de protéger ses pièces et d'optimiser le score matériel sur plusieurs tours.

### Interface Terminal Moderne (UNIX / ANSI)
* **Damier Grand Format (5x2) :** Cases carrées générées par coloration de fond ANSI alternée (Gris foncé / Noir) sans bordures ASCII superflues.
* **Pièces Unicode & Code Couleur :** Affichage des vrais symboles d'échecs (`♜ ♞ ♝ ♛ ♚ ♟`) avec distinction visuelle par camp (**Cyan** pour les Blancs, **Jaune** pour les Noirs).
* **Écran figé :** Rafraîchissement sur place (`clear`) pour un rendu fluide sans défilement infini.
* **Tableau de bord intégré (HUD) :**
  * Coordonnées de lignes et de colonnes (`0` à `7`) autour du plateau.
  * Chronomètres individuels (10 minutes par joueur) décomptant le temps de réflexion réel.
  * Calcul et affichage de la valeur matérielle des pièces.
  * **Historique des coups :** Journalisation et affichage des derniers déplacements joués.

### Modes de Jeu & Persistance
* **Modes disponibles :** Humain vs Humain (local) ou Humain vs IA.
* **Sauvegarde et Chargement :** Sérialisation complète de l'état de la partie (plateau, chronos, droits de roque, en passant) à tout moment pour reprendre plus tard.

---

## Architecture du Projet

Le code est découpé de manière modulaire pour séparer la boucle de jeu, la logique métier et les déclarations :

```text
.
├── main.c       # Boucle principale, menus, gestion des tours, chronomètres et fin de partie
├── echecs.c     # Moteur logique, validation des coups, IA (Minimax), I/O et rendu ANSI
├── echecs.h     # Structures de données (Partie, Case, Coup) et prototypes de fonctions
└── .gitignore   # Exclusion des binaires compilés et fichiers de sauvegarde
