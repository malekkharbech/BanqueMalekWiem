#include <stdio.h>
#include <string.h>
#include "banque.h"

/* =====================================
       MODIFICATION D'UN COMPTE
===================================== */

void modifierCompte(Compte *c) {

    if (strcmp(c->etat, "Cloture") == 0) {
        printf(ROUGE "Compte deja cloture. Modification impossible.\n" FIN);
        return;
    }

    printf(BLEU "\n===== MODIFICATION DU COMPTE =====\n" FIN);
    printf("Compte N° : %s | Etat : %s | Type : %s | Plafond : %.3f DT\n",
           c->numero, c->etat, c->type, c->plafondRetrait);
    printf("1. Modifier le type (Courant / Epargne)\n");
    printf("2. Modifier le plafond de retrait\n");
    printf("3. Bloquer le compte\n");
    printf("4. Debloquer le compte\n");
    printf("0. Retour\n");

    int choix = (int)saisir("Votre choix : ", 0);

    if (choix == 1) {
        int type = (int)saisir("1. Courant  2. Epargne : ", 0);
        if (type == 1)
            strcpy(c->type, "Courant");
        else if (type == 2)
            strcpy(c->type, "Epargne");
        else {
            printf(ROUGE "Type invalide.\n" FIN);
            return;
        }
    } else if (choix == 2) {
        double plafond = saisir("Nouveau plafond en DT : ", 3);
        if (plafond <= 0) {
            printf(ROUGE "Plafond invalide.\n" FIN);
            return;
        }
        c->plafondRetrait = plafond;
    } else if (choix == 3) {
        strcpy(c->etat, "Bloque");
    } else if (choix == 4) {
        strcpy(c->etat, "Actif");
    } else {
        if (choix > 4)
            printf(ROUGE "Choix invalide.\n" FIN);
        return;
    }

    printf(VERT "Compte mis a jour avec succes.\n" FIN);
}
