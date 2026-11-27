#include <stdio.h>
#include <stdlib.h>
#include <ctype.h> 
#include "echecs.h" 

/* Renvoie un pointeur vers un plateau initialisé en début de partie */
Case** creer_plateau() {
    int i, j;
    
    Case** plateau = (Case**)malloc(8 * sizeof(Case*));
    for (i = 0; i < 8; i++) {
        plateau[i] = (Case*)malloc(8 * sizeof(Case));
    }

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            plateau[i][j].p = VIDE;
        }
    }

    for (j = 0; j < 8; j++) {
        plateau[1][j].p = PION;
        plateau[1][j].c = NOIR;   
        
        plateau[6][j].p = PION;
        plateau[6][j].c = BLANC;  
    }

    Piece ordre_pieces[8] = {TOUR, CAVALIER, FOU, REINE, ROI, FOU, CAVALIER, TOUR};
    
    for (j = 0; j < 8; j++) {
        plateau[0][j].p = ordre_pieces[j];
        plateau[0][j].c = NOIR;

        plateau[7][j].p = ordre_pieces[j];
        plateau[7][j].c = BLANC;
    }

    return plateau;
}

/* Renvoie le symbole Unicode de la pièce */
const char* obtenir_symbole_piece(Piece p) {
    switch (p) {
        case PION:     return " ♟ ";
        case TOUR:     return " ♜ ";
        case CAVALIER: return " ♞ ";
        case FOU:      return " ♝ ";
        case REINE:    return " ♛ ";
        case ROI:      return " ♚ ";
        case VIDE:     return "   "; /* espaces vides pour une case vide */
        default:       return "   ";
    }
}
/* Calcule et affiche la valeur totale des pièces sur le plateau */
void afficher_valeur_pieces(Partie* partie) {
    int score_blanc = 0;
    int score_noir = 0;
    int i, j;
    
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            Piece p = partie->plateau[i][j].p;
            Couleur c = partie->plateau[i][j].c;
            int valeur = 0;
            
            
            switch(p) {
                case PION:     valeur = 1; break;
                case CAVALIER: valeur = 3; break;
                case FOU:      valeur = 3; break;
                case TOUR:     valeur = 5; break;
                case REINE:    valeur = 9; break;
                case ROI:      valeur = 0; break; /* Le roi ne compte pas dans le score matériel */
                case VIDE:     valeur = 0; break;
            }
            
            /* Ajout des points au joueur correspondant */
            if (p != VIDE) {
                if (c == BLANC) {
                    score_blanc += valeur;
                } else {
                    score_noir += valeur;
                }
            }
        }
    }
    
    /* Affichage du score en dessous du plateau */
    printf("Score matériel -> BLANCS : %d points | NOIRS : %d points\n", score_blanc, score_noir);
}
/* Affiche l'état du jeu avec un damier coloré et des icônes */
void affichage(Partie* partie) {
    int i, j;
    
    system("clear");
    
    printf("\n");
    if (partie->joueur_actif == BLANC) {
        printf("C'est au tour des \033[1;36mBLANCS (Cyan)\033[0m\n"); /* code ANSI */
    } else {
        printf("C'est au tour des \033[1;33mNOIRS (Jaune)\033[0m\n");
    }

    /* Coordonnées X du haut, parfaitement alignées avec les cases de 3 de large */
    printf("\n    0  1  2  3  4  5  6  7\n");

    for (i = 0; i < 8; i++) {
        /* Coordonnée Y de gauche */
        printf(" %d ", i);
        
        for (j = 0; j < 8; j++) {
            const char* symbole = obtenir_symbole_piece(partie->plateau[i][j].p);
            
            /* Damier */
            /* Si la somme de la ligne et de la colonne est paire, fond Gris foncé, sinon fond Noir */
            const char* fond = ((i + j) % 2 == 0) ? "\033[100m" : "\033[40m";
            
            /* On combine le fond (Gris/Noir) avec la couleur d'écriture (Cyan/Jaune) */
            if (partie->plateau[i][j].p == VIDE) {
                printf("%s%s\033[0m", fond, symbole);
            } else if (partie->plateau[i][j].c == BLANC) {
                printf("%s\033[1;36m%s\033[0m", fond, symbole); 
            } else {
                printf("%s\033[1;33m%s\033[0m", fond, symbole); 
            }
        }
        /* Coordonnée Y de droite (Optionnel mais joli pour le confort de lecture) */
        printf(" %d\n", i); 
    }
    
    /* Coordonnées X du bas */
    printf("    0  1  2  3  4  5  6  7\n");
    
    printf("\n[ Chrono BLANCS : %02d:%02d | Chrono NOIRS : %02d:%02d ]\n",
           partie->temps_blanc / 60, partie->temps_blanc % 60,
           partie->temps_noir / 60, partie->temps_noir % 60);
    
    afficher_valeur_pieces(partie);
    printf("\n");
    /* Affichage des derniers coups joués */
    printf("--- Derniers coups ---\n");
    int debut = partie->nb_coups_historique > 5 ? partie->nb_coups_historique - 5 : 0;
    int k;
    for (k = debut; k < partie->nb_coups_historique; k++) {
        printf("%d. %s\n", k + 1, partie->historique[k]);
    }
    printf("----------------------\n");
}


/* Demande au joueur son coup ou s'il veut sauvegarder */
Coup proposition_joueur() {
    Coup c;
    printf("\nEntrez la colonne (X) et la ligne (Y) de départ (ex: 0 6) [ou 9 9 pour Sauvegarder/Quitter] : ");
    while (scanf("%d %d", &c.xFrom, &c.yFrom) != 2) {
        printf("Saisie invalide. Entrez deux chiffres : ");
        while (getchar() != '\n');
    }
    
    /* Si le joueur tape 9 9, on n'a pas besoin de demander l'arrivée */
    if (c.xFrom == 9 && c.yFrom == 9) {
        c.xTo = 9; c.yTo = 9;
        return c;
    }
    
    printf("Entrez la colonne (X) et la ligne (Y) de la case d'arrivée (ex: 0 4) : ");
    while (scanf("%d %d", &c.xTo, &c.yTo) != 2) {
        printf("Saisie invalide. Entrez deux chiffres : ");
        while (getchar() != '\n');
    }
    
    return c;
}
/* Fonction outil : Vérifie qu'il n'y a pas de pièce sur la trajectoire. Ne s'applique qu'aux mouvements en ligne droite ou diagonale parfaite. */
bool chemin_libre(Partie* partie, Coup coup) {
    /* Détermination de la direction du pas (-1, 0 ou 1) */
    int stepX = 0, stepY = 0;
    int x_actuel, y_actuel;

    if (coup.xTo > coup.xFrom) stepX = 1;
    else if (coup.xTo < coup.xFrom) stepX = -1;

    if (coup.yTo > coup.yFrom) stepY = 1;
    else if (coup.yTo < coup.yFrom) stepY = -1;

    /* On commence à vérifier la case juste après le départ */
    x_actuel = coup.xFrom + stepX;
    y_actuel = coup.yFrom + stepY;

    /* On avance case par case jusqu'à atteindre (mais sans inclure) la case d'arrivée */
    while (x_actuel != coup.xTo || y_actuel != coup.yTo) {
        if (partie->plateau[y_actuel][x_actuel].p != VIDE) {
            return false; /* Un obstacle a été trouvé */
        }
        x_actuel += stepX;
        y_actuel += stepY;
    }

    return true; /* Aucun obstacle */
}
/* Détecte si le roi d'une couleur donnée est menacé */
bool est_en_echec(Partie* partie, Couleur couleur_roi) {
    int x_roi = -1, y_roi = -1;
    int i, j;
    
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (partie->plateau[i][j].p == ROI && partie->plateau[i][j].c == couleur_roi) {
                x_roi = j;
                y_roi = i;
            }
        }
    }

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            Piece piece_ennemie = partie->plateau[i][j].p;
            Couleur couleur_ennemie = partie->plateau[i][j].c;
            
            if (piece_ennemie != VIDE && couleur_ennemie != couleur_roi) {
                int dx = abs(x_roi - j);
                int dy = abs(y_roi - i);
                Coup simulation;
                bool attaque_possible = false;
                
                simulation.xFrom = j; simulation.yFrom = i;
                simulation.xTo = x_roi; simulation.yTo = y_roi;
                
                switch(piece_ennemie) {
                    case CAVALIER:
                        if ((dx == 1 && dy == 2) || (dx == 2 && dy == 1)) attaque_possible = true;
                        break;
                    case TOUR:
                        if ((dx == 0 || dy == 0) && chemin_libre(partie, simulation)) attaque_possible = true;
                        break;
                    case FOU:
                        if ((dx == dy) && chemin_libre(partie, simulation)) attaque_possible = true;
                        break;
                    case REINE:
                        if (((dx == 0 || dy == 0) || (dx == dy)) && chemin_libre(partie, simulation)) attaque_possible = true;
                        break;
                    case PION:
                        if (dx == 1) {
                            if (couleur_ennemie == BLANC && (y_roi - i == -1)) attaque_possible = true;
                            if (couleur_ennemie == NOIR && (y_roi - i == 1)) attaque_possible = true;
                        }
                        break;
                    case ROI:
                        if (dx <= 1 && dy <= 1) attaque_possible = true;
                        break;
                    case VIDE:
                        break;
                }
                
                if (attaque_possible) return true;
            }
        }
    }
    return false;
}
/* Vérifie que le coup est jouable et empêche de se mettre en échec */
bool verifier_coup(Partie* partie, Coup coup, bool verbeux) {
    Case case_depart;
    Case case_arrivee;
    int dx, dy;
    bool roi_menace;

    if (coup.xFrom < 0 || coup.xFrom > 7 || coup.yFrom < 0 || coup.yFrom > 7 ||
        coup.xTo < 0 || coup.xTo > 7 || coup.yTo < 0 || coup.yTo > 7) {
        if (verbeux) printf("Erreur : Les coordonnées doivent être entre 0 et 7.\n");
        return false;
    }

    case_depart = partie->plateau[coup.yFrom][coup.xFrom];
    case_arrivee = partie->plateau[coup.yTo][coup.xTo];

    if (case_depart.p == VIDE || case_depart.c != partie->joueur_actif) {
        if (verbeux) printf("Erreur : La case de départ ne contient pas votre pièce.\n");
        return false;
    }
    if (case_arrivee.p != VIDE && case_arrivee.c == partie->joueur_actif) {
        if (verbeux) printf("Erreur : Vous ne pouvez pas manger votre propre pièce.\n");
        return false;
    }

    dx = abs(coup.xTo - coup.xFrom);
    dy = abs(coup.yTo - coup.yFrom);

    switch (case_depart.p) {
        case CAVALIER:
            if (!((dx == 1 && dy == 2) || (dx == 2 && dy == 1))) {
                if (verbeux) printf("Erreur : Mouvement illégal pour un Cavalier.\n");
                return false;
            }
            break;
        case ROI:
            if (dx > 1 || dy > 1) {
                if (dy == 0 && dx == 2) {
                    bool roi_bouge = (partie->joueur_actif == BLANC) ? partie->roi_blanc_bouge : partie->roi_noir_bouge;
                    if (roi_bouge) { if (verbeux) printf("Erreur : Le Roi a deja bouge.\n"); return false; }
                    if (est_en_echec(partie, partie->joueur_actif)) { if (verbeux) printf("Erreur : Impossible de roquer en echec.\n"); return false; }

                    if (coup.xTo == 6) {
                        bool tour_bouge = (partie->joueur_actif == BLANC) ? partie->tbd_bouge : partie->tnd_bouge;
                        Coup sim; sim.xFrom = 4; sim.yFrom = coup.yFrom; sim.xTo = 7; sim.yTo = coup.yTo;
                        if (tour_bouge || partie->plateau[coup.yFrom][7].p != TOUR) { if (verbeux) printf("Erreur Tour.\n"); return false; }
                        if (!chemin_libre(partie, sim)) { if (verbeux) printf("Erreur blocage.\n"); return false; }
                        
                        partie->plateau[coup.yFrom][5] = case_depart; partie->plateau[coup.yFrom][4].p = VIDE;
                        bool menace = est_en_echec(partie, partie->joueur_actif);
                        partie->plateau[coup.yFrom][4] = case_depart; partie->plateau[coup.yFrom][5].p = VIDE;
                        if (menace) { if (verbeux) printf("Erreur : Case 5 menacee.\n"); return false; }
                    }
                    else if (coup.xTo == 2) {
                        bool tour_bouge = (partie->joueur_actif == BLANC) ? partie->tbg_bouge : partie->tng_bouge;
                        Coup sim; sim.xFrom = 4; sim.yFrom = coup.yFrom; sim.xTo = 0; sim.yTo = coup.yTo;
                        if (tour_bouge || partie->plateau[coup.yFrom][0].p != TOUR) { if (verbeux) printf("Erreur Tour.\n"); return false; }
                        if (!chemin_libre(partie, sim)) { if (verbeux) printf("Erreur blocage.\n"); return false; }
                        
                        partie->plateau[coup.yFrom][3] = case_depart; partie->plateau[coup.yFrom][4].p = VIDE;
                        bool menace = est_en_echec(partie, partie->joueur_actif);
                        partie->plateau[coup.yFrom][4] = case_depart; partie->plateau[coup.yFrom][3].p = VIDE;
                        if (menace) { if (verbeux) printf("Erreur : Case 3 menacee.\n"); return false; }
                    } else return false;
                } else { if (verbeux) printf("Erreur : Le Roi ne se deplace que d'une case.\n"); return false; }
            }
            break;
        case TOUR:
            if (dx != 0 && dy != 0) { if (verbeux) printf("Erreur : Mouvement illégal pour une Tour.\n"); return false; }
            if (!chemin_libre(partie, coup)) { if (verbeux) printf("Erreur : Chemin bloqué.\n"); return false; }
            break;
        case FOU:
            if (dx != dy) { if (verbeux) printf("Erreur : Mouvement illégal pour un Fou.\n"); return false; }
            if (!chemin_libre(partie, coup)) { if (verbeux) printf("Erreur : Chemin bloqué.\n"); return false; }
            break;
        case REINE:
            if ((dx != 0 && dy != 0) && (dx != dy)) { if (verbeux) printf("Erreur : Mouvement illégal pour une Reine.\n"); return false; }
            if (!chemin_libre(partie, coup)) { if (verbeux) printf("Erreur : Chemin bloqué.\n"); return false; }
            break;
        case PION:
        {
            int direction = (partie->joueur_actif == BLANC) ? -1 : 1;
            int ligne_depart = (partie->joueur_actif == BLANC) ? 6 : 1;
            int avancee_y = coup.yTo - coup.yFrom;

            if (dx == 0 && avancee_y == direction) {
                if (case_arrivee.p != VIDE) { if (verbeux) printf("Erreur : Case occupée.\n"); return false; }
            }
            else if (dx == 0 && avancee_y == 2 * direction && coup.yFrom == ligne_depart) {
                if (case_arrivee.p != VIDE || partie->plateau[coup.yFrom + direction][coup.xFrom].p != VIDE) {
                    if (verbeux) printf("Erreur : Chemin bloqué pour double pas.\n"); return false;
                }
            }
            else if (dx == 1 && avancee_y == direction) {
                if (case_arrivee.p == VIDE) {
                    /* Validation En Passant */
                    if (coup.xTo == partie->ep_x && coup.yTo == partie->ep_y) {
                        /* Le coup est valide */
                    } else {
                        if (verbeux) printf("Erreur : Diagonale vide (non autorisée hors prise en passant).\n");
                        return false;
                    }
                }
            }
            else { if (verbeux) printf("Erreur : Mouvement illégal Pion.\n"); return false; }
            break;
        }
        case VIDE: break;
    }

    /* simulation de la prise en passant */
    partie->plateau[coup.yTo][coup.xTo] = case_depart;
    partie->plateau[coup.yFrom][coup.xFrom].p = VIDE;
    
    /* Si on simule une prise en passant, il faut effacer temporairement le pion mangé */
    Piece piece_ep_sauvegardee = VIDE;
    Couleur couleur_ep_sauvegardee = BLANC;
    if (case_depart.p == PION && coup.xTo == partie->ep_x && coup.yTo == partie->ep_y) {
        int dir = (partie->joueur_actif == BLANC) ? -1 : 1;
        piece_ep_sauvegardee = partie->plateau[coup.yTo - dir][coup.xTo].p;
        couleur_ep_sauvegardee = partie->plateau[coup.yTo - dir][coup.xTo].c;
        partie->plateau[coup.yTo - dir][coup.xTo].p = VIDE; 
    }

    roi_menace = est_en_echec(partie, partie->joueur_actif);
    
    partie->plateau[coup.yFrom][coup.xFrom] = case_depart;
    partie->plateau[coup.yTo][coup.xTo] = case_arrivee;
    
    /* Restauration du pion effacé */
    if (piece_ep_sauvegardee != VIDE) {
        int dir = (partie->joueur_actif == BLANC) ? -1 : 1;
        partie->plateau[coup.yTo - dir][coup.xTo].p = piece_ep_sauvegardee;
        partie->plateau[coup.yTo - dir][coup.xTo].c = couleur_ep_sauvegardee;
    }

    if (roi_menace) {
        if (verbeux) printf("Erreur : Coup illégal, votre Roi serait en échec !\n");
        return false;
    }

    return true;
}

/* Teste le plateau entier pour voir si le joueur actif a au moins un mouvement légal */
bool a_des_coups_legaux(Partie* partie) {
    int i, j, y, x;
    Coup test_coup;
    
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            /* On trouve une pièce du joueur actif */
            if (partie->plateau[i][j].p != VIDE && partie->plateau[i][j].c == partie->joueur_actif) {
                
                /* On essaie de la déplacer vers toutes les cases du plateau (64 tests) */
                for (y = 0; y < 8; y++) {
                    for (x = 0; x < 8; x++) {
                        test_coup.xFrom = j; test_coup.yFrom = i;
                        test_coup.xTo = x; test_coup.yTo = y;
                        
                        /* Si on trouve un seul coup valide (testé silencieusement avec false) */
                        if (verifier_coup(partie, test_coup, false)) {
                            return true; /* Le joueur n'est pas mat */
                        }
                    }
                }
            }
        }
    }
    return false; /* Aucun coup légal n'a été trouvé, c'est mat (ou pat) */
}
/* IA : Génère et stocke tous les coups légaux possibles du joueur actif. */
void generer_coups_legaux(Partie* partie, Coup coups_possibles[], int* nb_coups) {
    int i, j, y, x;
    Coup test_coup;
    
    *nb_coups = 0; /* On initialise le compteur de coups valides à zéro */

    /* On parcourt le plateau de haut en bas et de gauche à droite */
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            /* Dès qu'on trouve une pièce appartenant au joueur dont c'est le tour... */
            if (partie->plateau[i][j].p != VIDE && partie->plateau[i][j].c == partie->joueur_actif) {
                
                /* ...on essaie virtuellement de la déplacer vers les 64 cases du plateau */
                for (y = 0; y < 8; y++) {
                    for (x = 0; x < 8; x++) {
                        test_coup.xFrom = j; test_coup.yFrom = i;
                        test_coup.xTo = x; test_coup.yTo = y;
                        
                        /* On utilise notre vérificateur en mode "silencieux" (false).
                           Si le coup est légal, on l'ajoute à la liste de l'ordinateur. */
                        if (verifier_coup(partie, test_coup, false)) {
                            coups_possibles[*nb_coups] = test_coup;
                            (*nb_coups)++; /* On incrémente le nombre de coups trouvés */
                        }
                    }
                }
            }
        }
    }
}
/* Évalue le score du plateau (+ pour l'IA Noir, - pour les Blanc) */
int evaluer_plateau(Partie* partie) {
    int score = 0, i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            Piece p = partie->plateau[i][j].p;
            if (p != VIDE) {
                int val = (p==PION)? 1 : (p==CAVALIER||p==FOU)? 3 : (p==TOUR)? 5 : (p==REINE)? 9 : 1000;
                if (partie->plateau[i][j].c == NOIR) score += val;
                else score -= val;
            }
        }
    }
    return score;
}

/* Algorithme Minimax récursif */
int minimax(Partie* partie, int profondeur, bool tour_ia) {
    Coup coups[218];
    int nb_coups = 0, i;
    int meilleur_score = tour_ia ? -10000 : 10000;
    
    if (profondeur == 0) return evaluer_plateau(partie);

    generer_coups_legaux(partie, coups, &nb_coups);

    if (nb_coups == 0) {
        if (est_en_echec(partie, partie->joueur_actif)) return tour_ia ? -9999 : 9999;
        return 0; /* Pat */
    }

    for (i = 0; i < nb_coups; i++) {
        /* Mémorisation de l'état avant simulation */
        Case dep = partie->plateau[coups[i].yFrom][coups[i].xFrom];
        Case arr = partie->plateau[coups[i].yTo][coups[i].xTo];

        /* Application du coup virtuel */
        partie->plateau[coups[i].yTo][coups[i].xTo] = dep;
        partie->plateau[coups[i].yFrom][coups[i].xFrom].p = VIDE;
        partie->joueur_actif = tour_ia ? BLANC : NOIR;

        /* Appel récursif pour évaluer la réponse */
        int score = minimax(partie, profondeur - 1, !tour_ia);

        /* Annulation du coup virtuel */
        partie->joueur_actif = tour_ia ? NOIR : BLANC;
        partie->plateau[coups[i].yFrom][coups[i].xFrom] = dep;
        partie->plateau[coups[i].yTo][coups[i].xTo] = arr;

        /* Mise à jour du meilleur chemin */
        if (tour_ia && score > meilleur_score) meilleur_score = score;
        else if (!tour_ia && score < meilleur_score) meilleur_score = score;
    }
    return meilleur_score;
}
Coup jouer_ia(Partie* partie, int niveau) {
    Coup coups_possibles[218]; 
    int nb_coups = 0, choix;
    Coup coup_choisi;

    generer_coups_legaux(partie, coups_possibles, &nb_coups);

    if (nb_coups == 0) {
        coup_choisi.xFrom = 0; coup_choisi.yFrom = 0; coup_choisi.xTo = 0; coup_choisi.yTo = 0;
        return coup_choisi;
    }

    if (niveau == 1) {
        choix = rand() % nb_coups;
        coup_choisi = coups_possibles[choix];
    } 
    else if (niveau == 2) {
        /* Code du niveau 2 */
        int max_score = -1, meilleurs_coups[218], nb_meilleurs = 0, i;
        for (i = 0; i < nb_coups; i++) {
            Piece cible = partie->plateau[coups_possibles[i].yTo][coups_possibles[i].xTo].p;
            int score = (cible==PION)? 1 : (cible==CAVALIER||cible==FOU)? 3 : (cible==TOUR)? 5 : (cible==REINE)? 9 : (cible==ROI)? 100 : 0;
            if (score > max_score) { max_score = score; nb_meilleurs = 0; meilleurs_coups[nb_meilleurs++] = i; } 
            else if (score == max_score) { meilleurs_coups[nb_meilleurs++] = i; }
        }
        choix = meilleurs_coups[rand() % nb_meilleurs];
        coup_choisi = coups_possibles[choix];
    }
    else if (niveau == 3) {
        /* NIVEAU 3 : Anticipation Minimax (Profondeur 2) */
        int meilleur_score = -10000, meilleurs_coups[218], nb_meilleurs = 0, i;

        for (i = 0; i < nb_coups; i++) {
            Case dep = partie->plateau[coups_possibles[i].yFrom][coups_possibles[i].xFrom];
            Case arr = partie->plateau[coups_possibles[i].yTo][coups_possibles[i].xTo];

            partie->plateau[coups_possibles[i].yTo][coups_possibles[i].xTo] = dep;
            partie->plateau[coups_possibles[i].yFrom][coups_possibles[i].xFrom].p = VIDE;
            partie->joueur_actif = BLANC; 

            /* On interroge l'avenir : "Que se passe-t-il si je joue ça ?" */
            int score = minimax(partie, 1, false);

            partie->joueur_actif = NOIR;
            partie->plateau[coups_possibles[i].yFrom][coups_possibles[i].xFrom] = dep;
            partie->plateau[coups_possibles[i].yTo][coups_possibles[i].xTo] = arr;

            if (score > meilleur_score) { 
                meilleur_score = score; nb_meilleurs = 0; meilleurs_coups[nb_meilleurs++] = i; 
            } 
            else if (score == meilleur_score) { 
                meilleurs_coups[nb_meilleurs++] = i; 
            }
        }
        choix = meilleurs_coups[rand() % nb_meilleurs];
        coup_choisi = coups_possibles[choix];
    }

    printf("\nL'ordinateur (Niveau %d) réfléchit...\n", niveau);
    system("sleep 1"); /* 1 seconde de suspense pour simuler la réflexion */
    
    printf("L'IA déplace sa pièce de la case (%d, %d) vers la case (%d, %d).\n", 
           coup_choisi.xFrom, coup_choisi.yFrom, coup_choisi.xTo, coup_choisi.yTo);
    system("sleep 2"); /* 2 secondes pour vous laisser lire l'action avant d'effacer l'écran */

    return coup_choisi;
}

/* Applique le coup sur le plateau, gère le Roque, l'En Passant et la promotion */
void appliquer_coup(Partie* partie, Coup coup) {
    Piece piece_deplacee = partie->plateau[coup.yFrom][coup.xFrom].p;
    Couleur couleur_piece = partie->plateau[coup.yFrom][coup.xFrom].c;
    int direction = (couleur_piece == BLANC) ? -1 : 1;

    /* memorisation et action du roque */
    if (piece_deplacee == ROI) {
        if (couleur_piece == BLANC) partie->roi_blanc_bouge = true;
        else partie->roi_noir_bouge = true;
        
        if (abs(coup.xTo - coup.xFrom) == 2) {
            if (coup.xTo == 6) { 
                partie->plateau[coup.yTo][5] = partie->plateau[coup.yTo][7]; 
                partie->plateau[coup.yTo][7].p = VIDE; 
            } else if (coup.xTo == 2) { 
                partie->plateau[coup.yTo][3] = partie->plateau[coup.yTo][0];
                partie->plateau[coup.yTo][0].p = VIDE;
            }
        }
    }
    else if (piece_deplacee == TOUR) {
        if (couleur_piece == BLANC) {
            if (coup.xFrom == 0 && coup.yFrom == 7) partie->tbg_bouge = true;
            if (coup.xFrom == 7 && coup.yFrom == 7) partie->tbd_bouge = true;
        } else {
            if (coup.xFrom == 0 && coup.yFrom == 0) partie->tng_bouge = true;
            if (coup.xFrom == 7 && coup.yFrom == 0) partie->tnd_bouge = true;
        }
    }

    /* prise en passant -> destruction de la piece*/
    if (piece_deplacee == PION && coup.xTo == partie->ep_x && coup.yTo == partie->ep_y) {
        /* On détruit le pion ennemi qui a été dépassé (il se trouve en arrière de la case cible) */
        partie->plateau[coup.yTo - direction][coup.xTo].p = VIDE;
    }

    /* Déplacement classique de la pièce */
    partie->plateau[coup.yTo][coup.xTo] = partie->plateau[coup.yFrom][coup.xFrom];
    partie->plateau[coup.yFrom][coup.xFrom].p = VIDE;

    /* --- NOUVEAUTÉ : MISE À JOUR DE LA MÉMOIRE EN PASSANT POUR LE TOUR SUIVANT --- */
    if (piece_deplacee == PION && abs(coup.yTo - coup.yFrom) == 2) {
        /* Le pion vient de faire un double pas, on note la coordonnée de la case sautée */
        partie->ep_x = coup.xFrom;
        partie->ep_y = coup.yFrom + direction;
    } else {
        /* N'importe quel autre coup annule immédiatement le droit de prendre en passant */
        partie->ep_x = -1;
        partie->ep_y = -1;
    }

    /* 2. Vérification de la promotion du pion */
    if (piece_deplacee == PION) {
        if ((couleur_piece == BLANC && coup.yTo == 0) || 
            (couleur_piece == NOIR && coup.yTo == 7)) {
            
            char choix;
            printf("\n=== PROMOTION DU PION ! ===\n");
            printf("En quoi voulez-vous le promouvoir (Q, R, B, N) ? : ");
            
            while (getchar() != '\n'); 
            scanf("%c", &choix);
            choix = toupper(choix); 
            
            switch (choix) {
                case 'R': partie->plateau[coup.yTo][coup.xTo].p = TOUR; break;
                case 'B': partie->plateau[coup.yTo][coup.xTo].p = FOU; break;
                case 'N': partie->plateau[coup.yTo][coup.xTo].p = CAVALIER; break;
                default:  partie->plateau[coup.yTo][coup.xTo].p = REINE; break;
            }
            printf("Le pion a été promu !\n");
        }
    }
    if (partie->nb_coups_historique < 500) {
        sprintf(partie->historique[partie->nb_coups_historique], "(%d,%d) -> (%d,%d)", 
                coup.xFrom, coup.yFrom, coup.xTo, coup.yTo);
        partie->nb_coups_historique++;
    }
}

/* Sauvegarde l'état du plateau et le joueur actif dans un fichier */
void sauvegarder_partie(Partie* partie) {
    int i, j;
    FILE* fichier = fopen("sauvegarde.txt", "w");
    if (fichier == NULL) {
        printf("Erreur : Impossible de créer le fichier de sauvegarde.\n");
        return;
    }
    
    /* On écrit les valeurs numériques de nos Enum (Pièce et Couleur) pour chaque case */
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            fprintf(fichier, "%d %d ", partie->plateau[i][j].p, partie->plateau[i][j].c);
        }
        fprintf(fichier, "\n");
    }
    
   /* On écrit qui doit jouer au prochain tour */
    fprintf(fichier, "%d\n", partie->joueur_actif);
    
    /* On sauvegarde les chronomètres*/
    fprintf(fichier, "%d %d\n", partie->temps_blanc, partie->temps_noir);
    
    fclose(fichier);
    printf("\n=== Partie sauvegardée avec succès dans 'sauvegarde.txt' ! ===\n");
}
/* Charge l'état du plateau et le joueur actif depuis le fichier */
bool charger_partie(Partie* partie) {
    int i, j, p, c, joueur;
    FILE* fichier = fopen("sauvegarde.txt", "r");
    if (fichier == NULL) {
        return false; /* Le fichier n'existe pas encore */
    }
    
    /* On relit le fichier et on met à jour notre tableau 2D */
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            fscanf(fichier, "%d %d", &p, &c);
            partie->plateau[i][j].p = (Piece)p;
            partie->plateau[i][j].c = (Couleur)c;
        }
    }
    
    /* On récupère le joueur actif */
    fscanf(fichier, "%d", &joueur);
    partie->joueur_actif = (Couleur)joueur;
    
    /* On récupère les chronomètres (si la ligne n'existe pas, on met 10 min par défaut) */
    if (fscanf(fichier, "%d %d", &partie->temps_blanc, &partie->temps_noir) != 2) {
        partie->temps_blanc = 600;
        partie->temps_noir = 600;
    }
    
    fclose(fichier);
    return true;
}
int verifier_fin_de_partie(Partie* partie) {
    Coup coups_possibles[218];
    int nb_coups = 0;

    /* On liste tous les coups légaux du joueur actif */
    generer_coups_legaux(partie, coups_possibles, &nb_coups);

    /* S'il n'a aucun coup légal possible... */
    if (nb_coups == 0) {
        if (est_en_echec(partie, partie->joueur_actif)) {
            return 1; /* C'est un Échec et Mat ! */
        } else {
            return 2; /* C'est un Pat (Match nul) */
        }
    }
    
    return 0; /* La partie continue normalement */
}