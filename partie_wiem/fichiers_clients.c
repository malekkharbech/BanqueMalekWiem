#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "banque.h"

/* =====================================
       SAUVEGARDE DES CLIENTS
===================================== */

int sauvegarderClients(Maillon *liste) {
    FILE *f = fopen("clients.txt", "w");
    if (f == NULL)
        return 0;

    int n = 0;
    Maillon *p = liste;
    while (p != NULL) {
        n++;
        p = p->suivant;
    }

    int ok = fprintf(f, "%d\n", n) > 0;

    while (liste != NULL && ok) {
        Client c = liste->donnee;
        ok = fprintf(f, "%d|%s|%s|%s|%s\n",
                     c.id, c.nom, c.prenom, c.telephone, c.cin) > 0;
        liste = liste->suivant;
    }

    return fclose(f) == 0 && ok;
}

/* =====================================
       CHARGEMENT DES CLIENTS
===================================== */

int chargerClients(Maillon **liste) {
    FILE *f = fopen("clients.txt", "r");
    if (f == NULL)
        return errno == ENOENT ? -1 : 0;

    int n;
    if (fscanf(f, "%d\n", &n) != 1 || n < 0) {
        fclose(f);
        return 0;
    }

    Maillon *tete = NULL;
    Maillon *dernier = NULL;
    char ligne[200];

    for (int i = 0; i < n; i++) {
        if (fgets(ligne, sizeof(ligne), f) == NULL) {
            libererClients(tete);
            fclose(f);
            return 0;
        }
        ligne[strcspn(ligne, "\r\n")] = '\0';

        Client c;
        if (sscanf(ligne, "%d|%49[^|]|%49[^|]|%19[^|]|%8s",
                   &c.id, c.nom, c.prenom, c.telephone, c.cin) != 5 ||
            c.id <= 0 || !chiffres(c.cin, 8)) {
            libererClients(tete);
            fclose(f);
            return 0;
        }

        Maillon *nouv = malloc(sizeof(Maillon));
        if (nouv == NULL) {
            libererClients(tete);
            fclose(f);
            return 0;
        }
        nouv->donnee = c;
        nouv->suivant = NULL;

        if (tete == NULL)
            tete = nouv;
        else
            dernier->suivant = nouv;

        dernier = nouv;
    }

    fclose(f);
    *liste = tete;
    return 1;
}
