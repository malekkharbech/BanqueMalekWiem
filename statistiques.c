#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "banque.h"

/* =====================================
       STATISTIQUES BANCAIRES
===================================== */

void statistiques(Compte *tab, int n, Transaction *p) {

    if (n == 0) {

        printf("Aucun compte.\n");
        return;
    }

    /* Allocation de la matrice */

    double **m = malloc(n * sizeof(double *));

    if (m == NULL) {

        printf("Memoire insuffisante.\n");
        return;
    }

    for (int i = 0; i < n; i++) {

        m[i] = calloc(2, sizeof(double));

        if (m[i] == NULL) {

            for (int k = 0; k < i; k++)
                free(m[k]);

            free(m);

            printf("Memoire insuffisante.\n");
            return;
        }
    }

    /* Remplissage de la matrice */

    while (p != NULL) {

        int i = rechercherCompte(tab, n, p->numeroCompte);

        if (i != -1) {

            if (strcmp(p->type, "Depot") == 0 ||
                strcmp(p->type, "Depot initial") == 0)

                m[i][0] += p->montant;

            else if (strcmp(p->type, "Retrait") == 0)

                m[i][1] += p->montant;
        }

        p = p->suivant;
    }

    /* Calcul des statistiques */

    int actifs = 0;
    int bloques = 0;
    int clotures = 0;
    int courants = 0;

    double total = 0;
    double max = tab[0].solde;

    printf(BLEU "\n===== STATISTIQUES (DT) =====\n" FIN);

    printf("%-15s %12s %12s %12s\n",
           "Compte", "Depots", "Retraits", "Solde");

    for (int i = 0; i < n; i++) {

        Compte c = tab[i];

        if (strcmp(c.etat, "Actif") == 0)
            actifs++;

        if (strcmp(c.etat, "Bloque") == 0)
            bloques++;

        if (strcmp(c.etat, "Cloture") == 0)
            clotures++;

        if (strcmp(c.type, "Courant") == 0)
            courants++;

        total += c.solde;

        if (c.solde > max)
            max = c.solde;

        printf("%-15s %12.3f %12.3f %12.3f\n",
               c.numero, m[i][0], m[i][1], c.solde);

        free(m[i]);
    }

    free(m);

    /* Affichage des resultats */

    printf("\nNombre total de comptes : %d\n", n);

    printf("Comptes actifs : %d\n", actifs);
    printf("Comptes bloques : %d\n", bloques);
    printf("Comptes clotures : %d\n", clotures);

    printf("Comptes courants : %d\n", courants);
    printf("Comptes epargne : %d\n", n - courants);

    printf("Solde total : %.3f DT\n", total);
    printf("Solde moyen : %.3f DT\n", total / n);
    printf("Solde maximum : %.3f DT\n", max);
}

/* =====================================
       RELEVE BANCAIRE
===================================== */

void releve(Compte c, Maillon *liste, Transaction *p) {

    char nom[40];

    sprintf(nom, "releve_%s.txt", c.numero);

    FILE *f = fopen(nom, "w");

    if (f == NULL) {

        printf(ROUGE "Ouverture impossible.\n" FIN);
        return;
    }

    /* Recherche du titulaire */

    while (liste != NULL &&
           liste->donnee.id != c.idClient) {

        liste = liste->suivant;
    }

    fprintf(f, "===== RELEVE BANCAIRE =====\n");

    if (liste != NULL) {

        fprintf(f, "Titulaire : %s %s\n",
                liste->donnee.prenom,
                liste->donnee.nom);
    }

    fprintf(f, "Compte : %s\n", c.numero);
    fprintf(f, "RIB : %s\n", c.rib);

    fprintf(f, "\nDate et heure       | Operation       | Montant (DT)\n");

    /* Aller vers la transaction la plus ancienne */

    while (p != NULL && p->suivant != NULL)

        p = p->suivant;

    /* Parcours dans le sens inverse */

    while (p != NULL) {

        if (strcmp(p->numeroCompte, c.numero) == 0) {

            char signe = '+';

            if (strcmp(p->type, "Retrait") == 0)
                signe = '-';

            fprintf(f, "%-19s | %-15s | %c%.3f\n",
                    p->dateHeure,
                    p->type,
                    signe,
                    p->montant);
        }

        p = p->precedent;
    }

    fprintf(f, "\nSolde actuel : %.3f DT\n", c.solde);

    int erreur = ferror(f);

    if (fclose(f) != 0 || erreur)

        printf(ROUGE "Erreur d'ecriture.\n" FIN);

    else

        printf(VERT "Releve cree : %s\n" FIN, nom);
}