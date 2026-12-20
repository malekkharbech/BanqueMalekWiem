#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "banque.h"

/* Insertion en tete. On passe &historique pour modifier la tete du main. */
int ajouterTransaction(Transaction **historique, char numero[], char type[], double montant) {
    if (!chiffres(numero, 13) || strlen(type) >= 20)
        return 0;

    Transaction *p = malloc(sizeof(Transaction));
    if (p == NULL)
        return 0;

    p->id = 1;
    strcpy(p->numeroCompte, numero);
    strcpy(p->type, type);
    p->montant = montant;
    /* Recuperation de la date et de l'heure */

time_t maintenant = time(NULL);

struct tm *date = localtime(&maintenant);

if (maintenant == (time_t)-1 || date == NULL ||
    strftime(p->dateHeure, 20,
             "%d/%m/%Y %H:%M:%S", date) == 0) {

    strcpy(p->dateHeure, "Date inconnue");
}
    p->precedent = NULL;
    p->suivant = *historique;

    if (*historique != NULL) {
        p->id = (*historique)->id + 1;
        (*historique)->precedent = p;
    }

    *historique = p;
    return 1;
}

/* On affiche au retour des appels pour commencer par la plus ancienne. */
/* Affichage recursif de l'historique */

void afficherHistorique(Transaction *p, char numero[]) {

    if (p == NULL)
        return;

    afficherHistorique(p->suivant, numero);

    if (strcmp(p->numeroCompte, numero) == 0) {

        printf("%d | %s | %s | %.3f DT\n",
               p->id,
               p->dateHeure,
               p->type,
               p->montant);
    }
}

void libererHistorique(Transaction *p) {
    Transaction *temp;
    while (p != NULL) {
        temp = p;
        p = p->suivant;
        free(temp);
    }
}
