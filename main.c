#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "banque.h"

/* Lire une ligne et verifier les chiffres avant la conversion.
   decimales = 0 pour un entier, 3 pour un montant en DT. */
double saisir(char message[], int decimales) {
    char ligne[100];
    int i, chiffres, apres, point, valide;

    do {
        printf("%s", message);
        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
            return -1;

        chiffres = 0;
        apres = 0;
        point = 0;
        valide = 1;
        for (i = 0; ligne[i] != '\0' && ligne[i] != '\n'; i++) {
            if (ligne[i] >= '0' && ligne[i] <= '9') {
                if (point == 0)
                    chiffres++;
                else
                    apres++;
            } else if (ligne[i] == '.' && point == 0 && decimales > 0) {
                point = 1;
            } else {
                valide = 0;
            }
        }

        if (ligne[i] != '\n') {
            int ch;
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);
            valide = 0;
        }

        if (valide && chiffres > 0 && chiffres <= 9 && apres <= decimales
            && (point == 0 || apres > 0))
            return atof(ligne);

        printf("Saisie invalide. Reessayez.\n");
    } while (1);
}

/* Recherche dans la liste simple des clients. */
Maillon *chercherParCIN(Maillon *p, char cin[]) {
    while (p != NULL) {
        if (strcmp(p->donnee.cin, cin) == 0)
            return p;
        p = p->suivant;
    }
    return NULL;
}

Compte *ouvrirCompte(Compte *tab, int *taille, Maillon *liste, Transaction **historique) {
    char cin[100], reponse[100];
    Maillon *client;
    int type, avant = *taille;
    double solde;

    printf("\n===== CREATION D'UN COMPTE BANCAIRE =====\n");
    do {
        printf("CIN du client (8 chiffres) : ");
        if (fgets(cin, sizeof(cin), stdin) == NULL)
            return tab;
        if (strchr(cin, '\n') == NULL) {
            int ch;
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);
        }
        cin[strcspn(cin, "\n")] = '\0';
        if (!chiffres(cin, 8))
            printf("CIN invalide.\n");
    } while (!chiffres(cin, 8));

    client = chercherParCIN(liste, cin);
    if (client == NULL) {
        printf("Client introuvable. Creation annulee.\n");
        return tab;
    }

    printf("Client : %s %s\nID client : %d\n", client->donnee.prenom,
           client->donnee.nom, client->donnee.id);
    do {
        printf("Confirmer la creation (O/N) : ");
        if (fgets(reponse, sizeof(reponse), stdin) == NULL)
            return tab;
        if (strchr(reponse, '\n') == NULL) {
            int ch;
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);
            continue;
        }
        if (reponse[1] == '\n') {
            if (reponse[0] == 'N' || reponse[0] == 'n')
                return tab;
            if (reponse[0] == 'O' || reponse[0] == 'o')
                break;
        }
    } while (1);

    printf("\n1. Compte courant\n2. Compte epargne\n");
    do {
        type = (int)saisir("Votre choix (1 ou 2) : ", 0);
        if (type < 0)
            return tab;
    } while (type != 1 && type != 2);

    solde = saisir("Solde initial en DT : ", 3);
    if (solde < 0)
        return tab;
    tab = creerCompte(tab, taille, client->donnee, type, solde, historique);
    if (*taille > avant) {
        printf(VERT "Compte cree avec succes !\n" FIN);
        afficherCompte(tab[avant], liste);
    }
    return tab;
}

int lireNumero(char numero[]) {
    char ligne[100], rib[21];
    do {
        printf("Numero (13 chiffres) ou RIB (20 chiffres) sans espaces : ");
        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
            return 0;
        if (strchr(ligne, '\n') == NULL) {
            int ch;
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);
            printf("Saisie trop longue.\n");
            continue;
        }
        ligne[strcspn(ligne, "\n")] = '\0';

        if (chiffres(ligne, 13)) {
            strcpy(numero, ligne);
            return 1;
        }
        if (chiffres(ligne, 20)) {
            for (int i = 0; i < 13; i++)
                numero[i] = ligne[i + 5];
            numero[13] = '\0';
            construireRIB(numero, rib);
            if (strcmp(ligne, rib) == 0)
                return 1;
            printf("Verifiez la banque, l'agence et la cle RIB.\n");
        } else {
            printf("Longueur incorrecte ou caracteres interdits.\n");
        }
    } while (1);
}

int main(void) {

    Compte *tab = NULL;
    int taille = 0;

    Transaction *historique = NULL;
    Transaction *p;
    /* Chargement automatique des donnees */

int a = chargerComptes(&tab, &taille);

int b = chargerHistorique(&historique, tab, taille);

if (a == 0 || b == 0 || a != b) {

    printf("Sauvegarde illisible ou incomplete.\n");
    printf("Verifiez les deux fichiers.\n");

    libererHistorique(historique);
    free(tab);

    return 1;
}

printf("%d compte(s) charge(s).\n", taille);

    char numero[14];

    int choix, i, succes;
    double montant;

    /* Clients temporaires avant integration avec Wiem */

    Maillon second = {
        {2, "Mansour", "Ines", "", "01234567"}, NULL
    };

    Maillon premier = {
        {1, "Ben Ali", "Ahmed", "", "12345678"}, &second
    };

    Maillon *listeClients = &premier;

    do {

        printf(BLEU "\n========================================\n" FIN);
printf(BLEU "          GESTION BANCAIRE\n" FIN);
printf(BLEU "========================================\n" FIN);

printf(JAUNE "\n--- GESTION DES COMPTES ---\n" FIN);

printf("1. Creer un compte\n");
printf("2. Rechercher un compte\n");
printf("3. Modifier un compte\n");
printf("4. Cloturer un compte\n");

printf(JAUNE "\n--- OPERATIONS BANCAIRES ---\n" FIN);

printf("5. Effectuer un depot\n");
printf("6. Effectuer un retrait\n");
printf("7. Historique des transactions\n");

printf(JAUNE "\n--- CONSULTATION ET RAPPORTS ---\n" FIN);

printf("8. Afficher tous les comptes\n");
printf("9. Statistiques bancaires\n");
printf("10. Generer un releve bancaire\n");

printf(ROUGE "\n0. Quitter\n" FIN);

printf(BLEU "========================================\n" FIN);

        choix = (int)saisir("Votre choix : ", 0);

        if (choix <= 0)
            break;

        if (choix > 10) {
            printf(JAUNE "Choix invalide.\n" FIN);
            continue;
        }

        /* Creation d'un compte */

        if (choix == 1) {

    int avant = taille;

    tab = ouvrirCompte(tab, &taille,
                       listeClients, &historique);

    if (taille > avant)
        sauvegarder(tab, taille, historique);

    continue;
}

        /* Affichage de tous les comptes */

        if (choix == 8) {

            afficherComptes(tab, taille, listeClients);

            continue;
        }
        if (choix == 9) {

    statistiques(tab, taille, historique);

    printf(JAUNE "\nAppuyez sur Entree pour retourner au menu..." FIN);

    getchar();

    continue;
}

        /* Recherche du compte */

        if (!lireNumero(numero))
            break;

        i = rechercherCompte(tab, taille, numero);

        if (i == -1) {
            printf(ROUGE "Compte introuvable.\n" FIN);
            continue;
        }

        switch (choix) {

            case 10:

    releve(tab[i], listeClients, historique);

    break;

            case 2:

                afficherCompte(tab[i], listeClients);
                break;

            case 3:

                modifierCompte(&tab[i]);
                break;

            case 4:

                cloturerCompte(&tab[i]);
                break;

            case 5:
            case 6:

                montant = saisir("Montant en DT : ", 3);

                if (montant < 0)
                    break;

                if (choix == 5)

                    succes = depot(&tab[i], montant,
                                   &historique);

                else

                    succes = retrait(&tab[i], montant,
                                     &historique);

                if (succes)

                    printf("Nouveau solde : %.3f DT\n",
                           tab[i].solde);

                break;

            
            case 7:

                p = historique;

                while (p != NULL &&
                       strcmp(p->numeroCompte, numero) != 0)

                    p = p->suivant;

                if (p == NULL)

                    printf("Aucune transaction.\n");

                else

                    afficherHistorique(p, numero);

                break;

        } // Fin du switch

        /* Sauvegarde automatique */

        if (choix >= 3 && choix <= 6) {

            sauvegarder(tab, taille, historique);
        }

    } while (choix != 0);

    libererHistorique(historique);

    free(tab);

    return 0;
}