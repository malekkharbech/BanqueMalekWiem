#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "banque.h"

/* ======================================
       FONCTION VIREMENT BANCAIRE
====================================== */

int transfert(Compte *src, Compte *dst, double montant, Transaction **historique) {

    if (strcmp(src->numero, dst->numero) == 0) {
        printf(ROUGE "Virement impossible vers le meme compte.\n" FIN);
        return 0;
    }

    if (strcmp(src->etat, "Actif") != 0) {
        printf(ROUGE "Compte source bloque ou cloture. Virement refuse.\n" FIN);
        return 0;
    }

    if (strcmp(dst->etat, "Actif") != 0) {
        printf(ROUGE "Compte destinataire bloque ou cloture. Virement refuse.\n" FIN);
        return 0;
    }

    if (montant <= 0) {
        printf(ROUGE "Montant invalide.\n" FIN);
        return 0;
    }

    if (montant > src->plafondRetrait) {
        printf(ROUGE "Plafond depasse. Maximum par virement : %.3f DT\n" FIN,
               src->plafondRetrait);
        return 0;
    }

    /* Conversion en millimes */
    long long soldeSrc = (long long)(src->solde * 1000 + 0.5);
    long long soldeDst = (long long)(dst->solde * 1000 + 0.5);
    long long somme    = (long long)(montant * 1000 + 0.5);

    if (somme > soldeSrc) {
        printf(ROUGE "Solde insuffisant sur le compte source.\n" FIN);
        return 0;
    }

    if (!ajouterTransaction(historique, src->numero, "Virement emis", montant)) {
        printf(ROUGE "Virement annule. Historique indisponible.\n" FIN);
        return 0;
    }

    if (!ajouterTransaction(historique, dst->numero, "Virement recu", montant)) {
        Transaction *tmp = *historique;
        *historique = tmp->suivant;
        if (*historique != NULL)
            (*historique)->precedent = NULL;
        free(tmp);

        printf(ROUGE "Virement annule. Historique indisponible.\n" FIN);
        return 0;
    }

    src->solde = (soldeSrc - somme) / 1000.0;
    dst->solde = (soldeDst + somme) / 1000.0;

    printf(VERT "Virement de %.3f DT effectue avec succes.\n" FIN, montant);
    return 1;
}
