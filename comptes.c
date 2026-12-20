#include <time.h> //pour insere date automatique
// bibliothèque standard du langage C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "banque.h"

int chiffres(char texte[], int longueur) {
    if ((int)strlen(texte) != longueur)
        return 0;
    for (int i = 0; i < longueur; i++) {
        if (texte[i] < '0' || texte[i] > '9')
            return 0;
    }
    return 1;
}

/* Le numero contient deja 13 chiffres.
   Calcul chiffre par chiffre pour ne pas stocker 20 chiffres dans un int. */
void construireRIB(char numero[], char rib[]) {
    int reste = 0;
    strcpy(rib, BANQUE);
    strcat(rib, AGENCE);
    strcat(rib, numero);

    for (int i = 0; i < 18; i++)
        reste = (reste * 10 + (rib[i] - '0')) % 97;

    int cle = 97 - (reste * 100) % 97;
    rib[18] = '0' + cle / 10;
    rib[19] = '0' + cle % 10;
    rib[20] = '\0';
}

/* Recherche recursive de la fin vers le debut. */
int rechercherCompte(Compte *tab, int taille, char numero[]) {
    if (taille == 0)
        return -1;

    if (strcmp(tab[taille - 1].numero, numero) == 0)
        return taille - 1;

    return rechercherCompte(tab, taille - 1, numero);
}

void afficherCompte(Compte c, Maillon *liste) {
    while (liste != NULL && liste->donnee.id != c.idClient)
        liste = liste->suivant;

    printf("\n========== FICHE DU COMPTE ==========\n");
    if (liste != NULL)
        printf("Titulaire       : %s %s\n", liste->donnee.prenom, liste->donnee.nom);
    printf("ID client       : %d\n", c.idClient);
    printf("Numero          : %s\n", c.numero);
    printf("RIB             : %s\n", c.rib);
    printf("Type            : %s\n", c.type);
    printf("Solde           : %.3f DT\n", c.solde);
    printf("Date creation   : %02d/%02d/%04d\n",
           c.dateCreation.jour, c.dateCreation.mois, c.dateCreation.annee);
    printf("Etat            : %s\n", c.etat);
    printf("Devise          : %s\n", c.devise);
    printf("Plafond/retrait : %.3f DT\n", c.plafondRetrait);
    printf("=====================================\n");
}

/* Modification d'un compte */

void modifierCompte(Compte *c) {

    if (strcmp(c->etat, "Cloture") == 0) { //compare deux chaine
        printf("Compte deja cloture.\n");
        return;
    }

    printf("\n===== MODIFICATION DU COMPTE =====\n");
    printf("1. Modifier le type\n");
    printf("2. Modifier le plafond\n");
    printf("3. Bloquer\n");
    printf("4. Debloquer\n");
    printf("0. Retour\n");

    int choix = (int)saisir("Votre choix : ", 0);

    if (choix == 1) {

        int type = (int)saisir("1. Courant  2. Epargne : ", 0);

        if (type == 1)
            strcpy(c->type, "Courant"); //midifiere les contune de chaine 

        else if (type == 2)
            strcpy(c->type, "Epargne");

        else {
            printf("Type invalide.\n");
            return;
        }

    } else if (choix == 2) {

        double plafond = saisir("Nouveau plafond en DT : ", 3);

        if (plafond <= 0) {
            printf("Plafond invalide.\n");
            return;
        }

        c->plafondRetrait = plafond;

    } else if (choix == 3) {

        strcpy(c->etat, "Bloque");

    } else if (choix == 4) {

        strcpy(c->etat, "Actif");

    } else {

        if (choix > 4)
            printf("Choix invalide.\n");

        return;
    }

    printf("Compte mis a jour.\n");
}

/* Cloture d'un compte */

void cloturerCompte(Compte *c) {

    if (strcmp(c->etat, "Cloture") == 0) {
        printf("Compte deja cloture.\n");
        return;
    }

    if (c->solde != 0) {
        printf("Solde non nul : %.3f DT.\n", c->solde);
        return;
    }

    printf("Compte %s\n", c->numero);

    if (saisir("Cloturer ? 1 = oui, 0 = non : ", 0) == 1) {

        strcpy(c->etat, "Cloture");

        printf("Compte cloture avec succes.\n");

    } else {

        printf("Cloture annulee.\n");
    }
}

/* Affichage de tous les comptes */

void afficherComptes(Compte *tab, int taille, Maillon *liste) {

    if (taille == 0)
        printf("Aucun compte.\n");

    for (int i = 0; i < taille; i++) {
        afficherCompte(tab[i], liste);
    }
}

Compte *creerCompte(Compte *tab, int *taille, Client client, int type,
                    double solde, Transaction **historique) {
    Compte c;
    Compte *newTab;
    int candidat = 1001 + *taille;

    if (client.id <= 0 || (type != 1 && type != 2) || solde < 0)
        return tab;

    /* %013d complete le numero avec des zeros a gauche. */
    do {
        sprintf(c.numero, "%013d", candidat);
        candidat++;
    } while (rechercherCompte(tab, *taille, c.numero) != -1);
    construireRIB(c.numero, c.rib);
    c.idClient = client.id;
    if (type == 1)
        strcpy(c.type, "Courant");
    else
        strcpy(c.type, "Epargne");

    c.solde = solde;
    strcpy(c.etat, "Actif");
    strcpy(c.devise, "TND");
    c.plafondRetrait = 1000;

    /* Date locale du PC. En C, janvier vaut 0 et les annees partent de 1900. */
    time_t maintenant = time(NULL); //recupere la data actuel
    struct tm *date = localtime(&maintenant); // localtime convertir en date et heure locales
    if (maintenant == (time_t)-1 || date == NULL) {
        printf("Date indisponible. Creation annulee.\n");
        return tab;
    }
    c.dateCreation.jour = date->tm_mday; // tm_mday jour de mois
    c.dateCreation.mois = date->tm_mon + 1; //	Mois, car janvier commence à 0
    c.dateCreation.annee = date->tm_year + 1900; //	Année, car le compteur commence en 1900

    if (*taille == 0)
        newTab = malloc(sizeof(Compte));
    else
        newTab = realloc(tab, (*taille + 1) * sizeof(Compte));
    if (newTab == NULL) {
        printf("Allocation impossible.\n");
        return tab;
    }

    /* Un solde initial positif apparait dans le releve. */
    if (solde > 0 && !ajouterTransaction(historique, c.numero, "Depot initial", solde)) {
        printf("Historique indisponible. Creation annulee.\n");
        if (*taille == 0) {
            free(newTab);
            return NULL;
        }
        return newTab;
    }

    newTab[*taille] = c;
    (*taille)++;
    return newTab;
}
