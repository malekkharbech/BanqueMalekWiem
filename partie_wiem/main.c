#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "banque.h"

/* ============================================================
   FONCTIONS DE SAISIE + TEMPORAIRES AVANT INTEGRATION
============================================================ */

double saisir(char message[], int decimales) {
    char ligne[100];
    int i, chif, apres, point, valide;

    do {
        printf("%s", message);
        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
            return -1;

        chif = 0;
        apres = 0;
        point = 0;
        valide = 1;
        for (i = 0; ligne[i] != '\0' && ligne[i] != '\n'; i++) {
            if (ligne[i] >= '0' && ligne[i] <= '9') {
                if (point == 0) chif++;
                else apres++;
            } else if (ligne[i] == '.' && point == 0 && decimales > 0) {
                point = 1;
            } else {
                valide = 0;
            }
        }

        if (ligne[i] != '\n') {
            int ch;
            do { ch = getchar(); } while (ch != '\n' && ch != EOF);
            valide = 0;
        }

        if (valide && chif > 0 && chif <= 9 && apres <= decimales
            && (point == 0 || apres > 0))
            return atof(ligne);

        printf(ROUGE "Saisie invalide. Reessayez.\n" FIN);
    } while (1);
}

/* Temporaire : fournie par comptes.c lors de l'integration */
int chiffres(char texte[], int longueur) {
    if ((int)strlen(texte) != longueur)
        return 0;
    for (int i = 0; i < longueur; i++) {
        if (texte[i] < '0' || texte[i] > '9')
            return 0;
    }
    return 1;
}

/* Temporaire : fournie par comptes.c lors de l'integration */
int rechercherCompte(Compte *tab, int taille, char numero[]) {
    if (taille == 0)
        return -1;
    if (strcmp(tab[taille - 1].numero, numero) == 0)
        return taille - 1;
    return rechercherCompte(tab, taille - 1, numero);
}

/* Temporaire : fournie par historique.c lors de l'integration */
int ajouterTransaction(Transaction **historique, char numero[], char type[], double montant) {
    Transaction *p = malloc(sizeof(Transaction));
    if (p == NULL)
        return 0;

    p->id = 1;
    strcpy(p->numeroCompte, numero);
    strcpy(p->type, type);
    p->montant = montant;

    time_t maintenant = time(NULL);
    struct tm *date = localtime(&maintenant);
    if (maintenant == (time_t)-1 || date == NULL ||
        strftime(p->dateHeure, 20, "%d/%m/%Y %H:%M:%S", date) == 0) {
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

/* Temporaire : fournie par historique.c lors de l'integration */
void afficherHistorique(Transaction *p, char numero[]) {
    if (p == NULL)
        return;
    afficherHistorique(p->suivant, numero);
    if (strcmp(p->numeroCompte, numero) == 0)
        printf("  #%d | %s | %-15s | %.3f DT\n", p->id, p->dateHeure, p->type, p->montant);
}

/* Temporaire : fournie par historique.c lors de l'integration */
void libererHistorique(Transaction *p) {
    Transaction *tmp;
    while (p != NULL) {
        tmp = p;
        p = p->suivant;
        free(tmp);
    }
}

static void lireNumeroSimple(char msg[], char numero[]) {
    do {
        printf("%s", msg);
        if (fgets(numero, 100, stdin) == NULL) return;
        if (strchr(numero, '\n') == NULL) {
            int ch;
            do { ch = getchar(); } while (ch != '\n' && ch != EOF);
        }
        numero[strcspn(numero, "\n")] = '\0';
        if (chiffres(numero, 13))
            return;
        printf(ROUGE "Entrez un numero a 13 chiffres (ex: 0000000001001).\n" FIN);
    } while (1);
}

/* ============================================================
   MAIN DE TEST (PARTIE WIEM UNIQUEMENT)
============================================================ */

int main(void) {
    Maillon *listeClients = NULL;
    if (chargerClients(&listeClients) == 0) {
        printf(ROUGE "Erreur de lecture de clients.txt.\n" FIN);
        return 1;
    }

    int taille = 3;
    Compte *tab = malloc(taille * sizeof(Compte));
    tab[0] = (Compte){"0000000001001", "10006000000000100100", 1, 500.0, "Courant", {1, 1, 2026}, "Actif", "TND", 1000.0};
    tab[1] = (Compte){"0000000001002", "10006000000000100200", 2, 200.0, "Epargne", {1, 1, 2026}, "Actif", "TND", 1000.0};
    tab[2] = (Compte){"0000000001003", "10006000000000100300", 1,   0.0, "Courant", {1, 1, 2026}, "Actif", "TND", 1000.0};

    Transaction *historique = NULL;
    int choix, i, iDest;
    char num[100], numDest[100];
    double montant;

    do {
        printf(BLEU "\n========================================\n" FIN);
        printf(BLEU "        TEST PARTIE WIEM (AUTONOME)\n" FIN);
        printf(BLEU "========================================\n" FIN);
        printf("1. Ajouter un client\n");
        printf("2. Afficher tous les clients\n");
        printf("3. Modifier un compte\n");
        printf("4. Supprimer un compte\n");
        printf("5. Effectuer un virement bancaire\n");
        printf("6. Afficher les comptes & historique (verification)\n");
        printf(ROUGE "0. Quitter\n" FIN);
        printf(BLEU "========================================\n" FIN);

        choix = (int)saisir("Votre choix : ", 0);
        if (choix <= 0)
            break;

        switch (choix) {
            case 1:
                listeClients = ajouterClient(listeClients);
                sauvegarderClients(listeClients);
                break;

            case 2:
                afficherClients(listeClients);
                break;

            case 3:
                lireNumeroSimple("Numero du compte a modifier (13 chiffres) : ", num);
                i = rechercherCompte(tab, taille, num);
                if (i == -1)
                    printf(ROUGE "Compte introuvable.\n" FIN);
                else
                    modifierCompte(&tab[i]);
                break;

            case 4:
                lireNumeroSimple("Numero du compte a supprimer (13 chiffres) : ", num);
                supprimerCompte(&tab, &taille, num, &historique);
                break;

            case 5:
                lireNumeroSimple("Compte source (13 chiffres) : ", num);
                i = rechercherCompte(tab, taille, num);
                if (i == -1) {
                    printf(ROUGE "Compte source introuvable.\n" FIN);
                    break;
                }
                lireNumeroSimple("Compte destinataire (13 chiffres) : ", numDest);
                iDest = rechercherCompte(tab, taille, numDest);
                if (iDest == -1) {
                    printf(ROUGE "Compte destinataire introuvable.\n" FIN);
                    break;
                }
                montant = saisir("Montant du virement en DT : ", 3);
                if (montant >= 0)
                    transfert(&tab[i], &tab[iDest], montant, &historique);
                break;

            case 6:
                printf(JAUNE "\n--- COMPTES ACTUELS (%d) ---\n" FIN, taille);
                for (int k = 0; k < taille; k++) {
                    printf("%s | Type: %-7s | Etat: %-7s | Plafond: %8.3f | Solde: %.3f DT\n",
                           tab[k].numero, tab[k].type, tab[k].etat,
                           tab[k].plafondRetrait, tab[k].solde);
                    afficherHistorique(historique, tab[k].numero);
                }
                break;

            default:
                printf(ROUGE "Choix invalide.\n" FIN);
        }
    } while (choix != 0);

    libererClients(listeClients);
    libererHistorique(historique);
    free(tab);

    return 0;
}
