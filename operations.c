#include <stdio.h>
#include <string.h>
#include "banque.h"

/* ======================================
       FONCTION DEPOT
====================================== */

int depot(Compte *c, double montant, Transaction **historique) {

    /* Verification de l'etat du compte */

    if (strcmp(c->etat, "Cloture") == 0) {
        printf("Compte cloture. Depot refuse.\n");
        return 0;
    }

    /* Verification du montant */

    if (montant <= 0) {
        printf("Montant invalide.\n");
        return 0;
    }

    /* Conversion en millimes */

    long long solde = (long long)(c->solde * 1000 + 0.5);
    long long somme = (long long)(montant * 1000 + 0.5);

    /* Ajouter le depot dans l'historique */

    if (!ajouterTransaction(historique, c->numero, "Depot", montant)) {
        printf("Depot annule. Historique indisponible.\n");
        return 0;
    }

    /* Mise a jour du solde */

    c->solde = (solde + somme) / 1000.0;

    printf("Depot effectue avec succes.\n");

    return 1;
}


/* ======================================
       FONCTION RETRAIT
====================================== */

int retrait(Compte *c, double montant, Transaction **historique) {

    /* Verification de l'etat du compte */

    if (strcmp(c->etat, "Actif") != 0) {
        printf("Compte bloque ou cloture. Retrait refuse.\n");
        return 0;
    }

    /* Verification du montant */

    if (montant <= 0) {
        printf("Montant invalide.\n");
        return 0;
    }

    /* Verification du plafond de retrait */

    if (montant > c->plafondRetrait) {
        printf("Plafond depasse.\n");
        printf("Maximum par retrait : %.3f DT\n",
               c->plafondRetrait);
        return 0;
    }

    /* Conversion en millimes */

    long long solde = (long long)(c->solde * 1000 + 0.5);
    long long somme = (long long)(montant * 1000 + 0.5);

    /* Verification du solde */

    if (somme > solde) {
        printf("Solde insuffisant.\n");
        return 0;
    }

    /* Ajouter le retrait dans l'historique */

    if (!ajouterTransaction(historique, c->numero, "Retrait", montant)) {
        printf("Retrait annule. Historique indisponible.\n");
        return 0;
    }

    /* Mise a jour du solde */

    c->solde = (solde - somme) / 1000.0;

    printf("Retrait effectue avec succes.\n");

    return 1;
}