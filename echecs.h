#ifndef ECHECS_H
#define ECHECS_H

#include <stdbool.h> 

/* Définition des types de pièces */
enum piece {
    VIDE, PION, TOUR, CAVALIER, FOU, REINE, ROI
};
typedef enum piece Piece;

/* Définition des couleurs */
enum couleur {
    BLANC, NOIR
};
typedef enum couleur Couleur;

/* Structure d'une case */
struct case_plateau {
    Piece p;
    Couleur c;
};
typedef struct case_plateau Case;

/* Structure pour stocker les coordonnées d'un déplacement */
struct coup {
    int xFrom;
    int yFrom;
    int xTo;
    int yTo;
};
typedef struct coup Coup;

/* Structure regroupant l'état global de la partie */
struct partie {
    Case** plateau;
    Couleur joueur_actif;
    int temps_blanc; 
    int temps_noir;
    bool roi_blanc_bouge;
    bool tbg_bouge; 
    bool tbd_bouge; 
    bool roi_noir_bouge;
    bool tng_bouge; 
    bool tnd_bouge; 
    int ep_x; 
    int ep_y; 
    char historique[500][20]; 
    int nb_coups_historique;
};
typedef struct partie Partie;
Case** creer_plateau();
void affichage(Partie* partie);
Coup proposition_joueur();
bool chemin_libre(Partie* partie, Coup coup);
bool verifier_coup(Partie* partie, Coup coup, bool verbeux);
void appliquer_coup(Partie* partie, Coup coup);
void afficher_valeur_pieces(Partie* partie);
bool est_en_echec(Partie* partie, Couleur couleur_roi);
bool a_des_coups_legaux(Partie* partie);
void sauvegarder_partie(Partie* partie);
bool charger_partie(Partie* partie);
void generer_coups_legaux(Partie* partie, Coup coups_possibles[], int* nb_coups);
Coup jouer_ia(Partie* partie, int niveau);
int verifier_fin_de_partie(Partie* partie);
#endif 