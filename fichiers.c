#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "banque.h"

/* =====================================
       SAUVEGARDE DES COMPTES
===================================== */

int sauvegarderComptes(Compte *tab, int taille) {

    FILE *f = fopen("comptes.txt", "w");

    if (f == NULL)
        return 0;

    int ok = fprintf(f, "%d\n", taille) > 0;

    for (int i = 0; i < taille && ok; i++) {

        Compte c = tab[i];

        ok = fprintf(f,
            "%s %s %d %.3f %s %d %d %d %s %s %.3f\n",
            c.numero,
            c.rib,
            c.idClient,
            c.solde,
            c.type,
            c.dateCreation.jour,
            c.dateCreation.mois,
            c.dateCreation.annee,
            c.etat,
            c.devise,
            c.plafondRetrait) > 0;
    }

    return fclose(f) == 0 && ok;
}

/* =====================================
       CHARGEMENT DES COMPTES
===================================== */

int chargerComptes(Compte **tab, int *taille) {

    FILE *f = fopen("comptes.txt", "r");

    if (f == NULL)
        return errno == ENOENT ? -1 : 0;

    int n;

    if (fscanf(f, "%d", &n) != 1 || n < 0) {
        fclose(f);
        return 0;
    }

    Compte *t = NULL;

    if (n > 0) {

        t = calloc(n, sizeof(Compte));

        if (t == NULL) {
            fclose(f);
            return 0;
        }
    }

    for (int i = 0; i < n; i++) {

        Compte *c = &t[i];

        int lus = fscanf(f,
            "%13s %20s %d %lf %19s %d %d %d %19s %4s %lf",
            c->numero,
            c->rib,
            &c->idClient,
            &c->solde,
            c->type,
            &c->dateCreation.jour,
            &c->dateCreation.mois,
            &c->dateCreation.annee,
            c->etat,
            c->devise,
            &c->plafondRetrait);

        if (lus != 11 ||
            !chiffres(c->numero, 13) ||
            !chiffres(c->rib, 20)) {

            free(t);
            fclose(f);
            return 0;
        }
    }

    fclose(f);

    *tab = t;
    *taille = n;

    return 1;
}

/* =====================================
       SAUVEGARDE DE L'HISTORIQUE
===================================== */

int sauvegarderHistorique(Transaction *p) {

    FILE *f = fopen("historique.txt", "w");

    if (f == NULL)
        return 0;

    int n = 0;

    Transaction *dernier = NULL;

    while (p != NULL) {

        dernier = p;
        p = p->suivant;
        n++;
    }

    int ok = fprintf(f, "%d\n", n) > 0;

    while (dernier != NULL && ok) {

        ok = fprintf(f, "%d %s %.3f %s|%s\n",
                     dernier->id,
                     dernier->numeroCompte,
                     dernier->montant,
                     dernier->type,
                     dernier->dateHeure) > 0;

        dernier = dernier->precedent;
    }

    return fclose(f) == 0 && ok;
}

/* =====================================
       CHARGEMENT DE L'HISTORIQUE
===================================== */

int chargerHistorique(Transaction **historique,
                      Compte *tab, int taille) {

    FILE *f = fopen("historique.txt", "r");

    if (f == NULL)
        return errno == ENOENT ? -1 : 0;

    int n, id;
    char numero[14];
    char type[20];
    double montant;

    if (fscanf(f, "%d", &n) != 1 || n < 0) {

        fclose(f);
        return 0;
    }

    for (int i = 0; i < n; i++) {

        char dateHeure[20] = "Date inconnue";

        int lus = fscanf(f,
                "%d %13s %lf %19[^|\r\n]|%19[^\r\n]",
                &id, numero, &montant, type, dateHeure);

        if (lus < 4 ||
            rechercherCompte(tab, taille, numero) == -1 ||
            !ajouterTransaction(historique, numero,
                                type, montant)) {

            fclose(f);
            return 0;
        }

        (*historique)->id = id;

        strcpy((*historique)->dateHeure, dateHeure);
    }

    fclose(f);

    return 1;
}
/* =====================================
       SAUVEGARDE GENERALE
===================================== */

void sauvegarder(Compte *tab, int taille,
                 Transaction *historique) {

    if (!sauvegarderComptes(tab, taille) ||
        !sauvegarderHistorique(historique)) {

        printf("Attention : sauvegarde incomplete !\n");
    }
}