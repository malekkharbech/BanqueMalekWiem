#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "banque.h"

/* =====================================
       UTILITAIRES CLIENTS
===================================== */

static int prochainIdClient(Maillon *p) {
    int maxId = 0;
    while (p != NULL) {
        if (p->donnee.id > maxId)
            maxId = p->donnee.id;
        p = p->suivant;
    }
    return maxId + 1;
}

static void lireChaine(char message[], char dest[], int taille) {
    do {
        printf("%s", message);
        if (fgets(dest, taille, stdin) == NULL) {
            dest[0] = '\0';
            return;
        }
        if (strchr(dest, '\n') == NULL) {
            int ch;
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);
            printf(ROUGE "Saisie trop longue. Reessayez.\n" FIN);
            continue;
        }
        dest[strcspn(dest, "\n")] = '\0';
        if (strlen(dest) == 0 || strchr(dest, '|') != NULL) {
            printf(ROUGE "Champ vide ou caractere '|' interdit.\n" FIN);
            continue;
        }
        break;
    } while (1);
}

/* Recherche dans la liste des clients par CIN */
Maillon *chercherParCIN(Maillon *p, char cin[]) {
    while (p != NULL) {
        if (strcmp(p->donnee.cin, cin) == 0)
            return p;
        p = p->suivant;
    }
    return NULL;
}

/* Recherche recursive d'un client par ID */
Maillon *chercherClientParID(Maillon *p, int id) {
    if (p == NULL)
        return NULL;
    if (p->donnee.id == id)
        return p;
    return chercherClientParID(p->suivant, id);
}

/* =====================================
       AJOUT D'UN CLIENT
===================================== */

Maillon *ajouterClient(Maillon *liste) {
    Client c;
    char cin[20], tel[30];

    printf(BLEU "\n===== AJOUT D'UN CLIENT =====\n" FIN);

    do {
        lireChaine("CIN (8 chiffres) : ", cin, sizeof(cin));
        if (!chiffres(cin, 8))
            printf(ROUGE "CIN invalide (8 chiffres requis).\n" FIN);
    } while (!chiffres(cin, 8));

    if (chercherParCIN(liste, cin) != NULL) {
        printf(ROUGE "Un client avec ce CIN existe deja.\n" FIN);
        return liste;
    }

    c.id = prochainIdClient(liste);
    strcpy(c.cin, cin);
    lireChaine("Nom : ", c.nom, sizeof(c.nom));
    lireChaine("Prenom : ", c.prenom, sizeof(c.prenom));

    do {
        lireChaine("Telephone (8 chiffres) : ", tel, sizeof(tel));
        if (!chiffres(tel, 8))
            printf(ROUGE "Telephone invalide (8 chiffres requis).\n" FIN);
    } while (!chiffres(tel, 8));
    strcpy(c.telephone, tel);

    Maillon *nouv = malloc(sizeof(Maillon));
    if (nouv == NULL) {
        printf(ROUGE "Allocation memoire impossible.\n" FIN);
        return liste;
    }

    nouv->donnee = c;
    nouv->suivant = liste;

    printf(VERT "Client ajoute avec succes !\n" FIN);
    printf("ID : %d | CIN : %s | %s %s | Tel : %s\n",
           c.id, c.cin, c.prenom, c.nom, c.telephone);

    return nouv;
}

/* =====================================
       AFFICHAGE & LIBERATION
===================================== */

void afficherClients(Maillon *liste) {
    if (liste == NULL) {
        printf("Aucun client enregistre.\n");
        return;
    }

    printf(BLEU "\n=============== LISTE DES CLIENTS ===============\n" FIN);
    while (liste != NULL) {
        printf("ID: %-3d | CIN: %s | %-15s %-15s | Tel: %s\n",
               liste->donnee.id,
               liste->donnee.cin,
               liste->donnee.nom,
               liste->donnee.prenom,
               liste->donnee.telephone);
        liste = liste->suivant;
    }
    printf(BLEU "=================================================\n" FIN);
}

void libererClients(Maillon *liste) {
    Maillon *temp;
    while (liste != NULL) {
        temp = liste;
        liste = liste->suivant;
        free(temp);
    }
}
