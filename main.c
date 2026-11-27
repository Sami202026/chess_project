#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h> 
#include <ctype.h>
#include <time.h> 
#include "echecs.h"

bool rois_presents(Partie* partie) {
    bool roi_blanc_trouve = false, roi_noir_trouve = false;
    int i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (partie->plateau[i][j].p == ROI) {
                if (partie->plateau[i][j].c == BLANC) roi_blanc_trouve = true;
                if (partie->plateau[i][j].c == NOIR) roi_noir_trouve = true;
            }
        }
    }
    return roi_blanc_trouve && roi_noir_trouve;
}

int main() {
    Partie ma_partie;
    int i;
    Coup coup_joue;
    bool coup_valide;
    bool partie_terminee = false;
    char reponse;
    
    /* Variable pour mémoriser si on joue contre l'ordinateur ou non */
    bool mode_ia = false; 
    int niveau_ia = 1;
    /* Initialisation de la graine aléatoire pour que l'IA soit imprévisible */
    srand(time(NULL));

    ma_partie.joueur_actif = BLANC;
    ma_partie.plateau = creer_plateau();
    ma_partie.temps_blanc = 600;
    ma_partie.temps_noir = 600;
    ma_partie.roi_blanc_bouge = false; ma_partie.tbg_bouge = false; ma_partie.tbd_bouge = false;
    ma_partie.roi_noir_bouge = false; ma_partie.tng_bouge = false; ma_partie.tnd_bouge = false;
    /* Initialisation de la mémoire En Passant */
    ma_partie.ep_x = -1;
    ma_partie.ep_y = -1;
    ma_partie.nb_coups_historique = 0;
    
    printf("=== DÉBUT DE LA PARTIE D'ÉCHECS ===\n");
    
    /* 1. Demande d'activation du mode IA et du niveau */
    printf("Voulez-vous jouer contre l'ordinateur ? (O/N) : ");
    scanf(" %c", &reponse);
    if (toupper(reponse) == 'O') {
        mode_ia = true;
        printf("Choisissez la difficulte :\n");
        printf("1 - Facile\n");
        printf("2 - Normal\n");
        printf("3 - Hardcore\n");
        printf("Votre choix : ");
        
        while (scanf("%d", &niveau_ia) != 1 || (niveau_ia < 1 || niveau_ia > 3)) {
            printf("Choix invalide. Tapez 1, 2 ou 3 : ");
            while(getchar() != '\n');
        }
        printf("-> Mode IA activé (Niveau %d) ! Vous jouez les BLANCS.\n", niveau_ia);
    }

    /* 2. Demande de chargement d'une sauvegarde */
    printf("Voulez-vous charger la dernière partie sauvegardée ? (O/N) : ");
    scanf(" %c", &reponse);
    if (toupper(reponse) == 'O') {
        if (charger_partie(&ma_partie)) {
            printf("\n-> Partie chargée avec succès !\n");
        } else {
            printf("\n-> Aucune sauvegarde trouvée. Début d'une nouvelle partie.\n");
        }
        system("sleep 2");
    }

    while (rois_presents(&ma_partie) && !partie_terminee) {
        affichage(&ma_partie); 
        
        /* Vérification automatique du Mat ou du Pat */
        int etat_fin = verifier_fin_de_partie(&ma_partie);
        if (etat_fin == 1) {
            printf("\n========================================\n");
            printf("          ÉCHEC ET MAT !\n");
            printf(" Les %s ont perdu la partie !\n", (ma_partie.joueur_actif == BLANC) ? "BLANCS" : "NOIRS");
            printf("========================================\n");
            partie_terminee = true;
            break; 
        } 
        else if (etat_fin == 2) {
            printf("\n========================================\n");
            printf("                PAT !\n");
            printf("       Match nul par blocage.\n");
            printf("========================================\n");
            partie_terminee = true;
            break;
        }    

        bool en_echec = est_en_echec(&ma_partie, ma_partie.joueur_actif);
        if (en_echec) {
            printf("\n /!\\ ATTENTION : VOTRE ROI EST EN ÉCHEC ! /!\\ \n");
        }
        
        time_t debut_tour = time(NULL);
        coup_valide = false;
        
        while (!coup_valide) {
            /* Le croisement Humain VS IA */
            if (mode_ia && ma_partie.joueur_actif == NOIR) {
                /* L'IA prend le relais avec son niveau de difficulté */
                coup_joue = jouer_ia(&ma_partie, niveau_ia);
                coup_valide = true; 
            } else {
                /* Sinon tour des Blancs ou mode 2 joueurs */
                coup_joue = proposition_joueur(); 
                
                /* Interception de la commande de sauvegarde (9 9) */
                if (coup_joue.xFrom == 9 && coup_joue.yFrom == 9) {
                    sauvegarder_partie(&ma_partie);
                    partie_terminee = true; 
                    break;
                }
                
                /* Vérification du coup du joueur */
                coup_valide = verifier_coup(&ma_partie, coup_joue, true); 
            }
        }

        if (coup_joue.xFrom == 9 && coup_joue.yFrom == 9) break;
        /* Gestion du temps */
        time_t fin_tour = time(NULL);
        int duree_reflexion = (int)difftime(fin_tour, debut_tour);

        if (ma_partie.joueur_actif == BLANC) {
            ma_partie.temps_blanc -= duree_reflexion;
            if (ma_partie.temps_blanc <= 0) {
                printf("\n/!\\ TEMPS ÉCOULÉ ! Les BLANCS perdent au temps. /!\\\n");
                break;
            }
        } else {
            ma_partie.temps_noir -= duree_reflexion;
            if (ma_partie.temps_noir <= 0) {
                printf("\n/!\\ TEMPS ÉCOULÉ ! Les NOIRS perdent au temps. /!\\\n");
                break;
            }
        }

        appliquer_coup(&ma_partie, coup_joue);

        if (ma_partie.joueur_actif == BLANC) ma_partie.joueur_actif = NOIR;
        else ma_partie.joueur_actif = BLANC;
    }

    if (coup_joue.xFrom != 9 || coup_joue.yFrom != 9) {
        printf("\n=== FIN DE LA PARTIE ===\n");
        if (ma_partie.temps_blanc <= 0) {
            printf("Le joueur NOIR gagne par forfait au temps !\n");
        }
        else if (ma_partie.temps_noir <= 0) {
            printf("Le joueur BLANC gagne par forfait au temps !\n");
        }
        else if (rois_presents(&ma_partie)) {
            if (ma_partie.joueur_actif == BLANC) printf("Félicitations, le joueur NOIR a gagné !\n");
            else printf("Félicitations, le joueur BLANC a gagné !\n");
        } else {
            if (ma_partie.joueur_actif == BLANC) printf("Le joueur NOIR a capturé le roi et gagné !\n");
            else printf("Le joueur BLANC a capturé le roi et gagné !\n");
        }
    }

    for (i = 0; i < 8; i++) free(ma_partie.plateau[i]);
    free(ma_partie.plateau);

    return 0;
}