#ifndef BANQUE_H
#define BANQUE_H

/* Structures communes avec Wiem */
typedef struct {
    int id;
    char nom[50];
    char prenom[50];
    char telephone[20];
    char cin[9];
} Client;

typedef struct {
    int jour, mois, annee;
} Date;

typedef struct {
    char numero[14];
    char rib[21];
    int idClient;
    double solde;
    char type[20];
    Date dateCreation;
    char etat[20];
    char devise[5];
    double plafondRetrait;
} Compte;

typedef struct Transaction {
    int id;
    char numeroCompte[14];
    char type[20];
    double montant;
    char dateHeure[20];
    struct Transaction *suivant;
    struct Transaction *precedent;
} Transaction;

typedef struct Maillon {
    Client donnee;
    struct Maillon *suivant;
} Maillon;

/* Codes fixes pour la simulation d'une agence. */
#define BANQUE "10"
#define AGENCE "006"

/* comptes.c */
int chiffres(char texte[], int longueur);
void construireRIB(char numero[], char rib[]);
Compte *creerCompte(Compte *tab, int *taille, Client client, int type, double solde, Transaction **historique);
void afficherCompte(Compte c, Maillon *liste);
int rechercherCompte(Compte *tab, int taille, char numero[]);

/* operations.c */
int depot(Compte *c, double montant, Transaction **historique);
int retrait(Compte *c, double montant, Transaction **historique);

/* historique.c */
int ajouterTransaction(Transaction **historique, char numero[], char type[], double montant);
void afficherHistorique(Transaction *p, char numero[]);
void libererHistorique(Transaction *p);

/* Modification et gestion des comptes */

double saisir(char message[], int decimales);

void modifierCompte(Compte *c); //compte *c change les information original donc utilise passage par adresse 

void cloturerCompte(Compte *c);

void afficherComptes(Compte *tab, int taille, Maillon *liste);

/* Gestion des fichiers */

int sauvegarderComptes(Compte *tab, int taille);

int chargerComptes(Compte **tab, int *taille);

int sauvegarderHistorique(Transaction *p);

int chargerHistorique(Transaction **historique,
                      Compte *tab, int taille);

void sauvegarder(Compte *tab, int taille,
                 Transaction *historique);


/* Statistiques bancaires */

void statistiques(Compte *tab, int n, Transaction *p);

/* Releve bancaire */

void releve(Compte c, Maillon *liste, Transaction *p);
#define BLEU  "\033[94m"
#define VERT  "\033[92m"
#define ROUGE "\033[91m"
#define JAUNE "\033[93m"
#define FIN   "\033[0m"

#endif
