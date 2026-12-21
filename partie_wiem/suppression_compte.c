#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "banque.h"

/* =====================================
       SUPPRESSION D'UN COMPTE
===================================== */

static void supprimerTransactionsCompte(Transaction **historique, char numero[]) {
    Transaction *cour = *historique;
    while (cour != NULL) {
        Transaction *suiv = cour->suivant;
        if (strcmp(cour->numeroCompte, numero) == 0) {
            if (cour->precedent != NULL)
                cour->precedent->suivant = cour->suivant;
            else
                *historique = cour->suivant;

            if (cour->suivant != NULL)
                cour->suivant->precedent = cour->precedent;

            free(cour);
        }
        cour = suiv;
    }
}

int supprimerCompte(Compte **tab, int *taille, char numero[], Transaction **historique) {
    int idx = rechercherCompte(*tab, *taille, numero);

    if (idx == -1) {
        printf(ROUGE "Compte introuvable.\n" FIN);
        return 0;
    }

    /* Verification que le solde est nul */
    long long soldeMillimes = (long long)((*tab)[idx].solde * 1000 + 0.5);
    if (soldeMillimes != 0) {
        printf(ROUGE "Suppression impossible : solde non nul (%.3f DT).\n" FIN,
               (*tab)[idx].solde);
        printf("Le solde doit etre egal a 0.000 DT avant suppression.\n");
        return 0;
    }

    printf(BLEU "\n===== SUPPRESSION DU COMPTE =====\n" FIN);
    printf("Compte N° : %s | Type : %s | Etat : %s\n",
           (*tab)[idx].numero, (*tab)[idx].type, (*tab)[idx].etat);

    if ((int)saisir("Confirmer la suppression ? (1 = oui, 0 = non) : ", 0) != 1) {
        printf("Suppression annulee.\n");
        return 0;
    }

    /* Nettoyage de l'historique associe au compte supprime */
    supprimerTransactionsCompte(historique, numero);

    /* Decalage dans le tableau dynamique */
    for (int i = idx; i < *taille - 1; i++) {
        (*tab)[i] = (*tab)[i + 1];
    }
    (*taille)--;

    if (*taille == 0) {
        free(*tab);
        *tab = NULL;
    } else {
        Compte *tmp = realloc(*tab, (*taille) * sizeof(Compte));
        if (tmp != NULL)
            *tab = tmp;
    }

    printf(VERT "Compte supprime avec succes.\n" FIN);
    return 1;
}
