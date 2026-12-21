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

#define BANQUE "10"
#define AGENCE "006"

/* Couleurs console */
#define BLEU  "\033[94m"
#define VERT  "\033[92m"
#define ROUGE "\033[91m"
#define JAUNE "\033[93m"
#define FIN   "\033[0m"

/* ========== PARTIE SAHBTEK ========== */
int chiffres(char texte[], int longueur);
void construireRIB(char numero[], char rib[]);
Compte *creerCompte(Compte *tab, int *taille, Client client, int type, double solde, Transaction **historique);
void afficherCompte(Compte c, Maillon *liste);
int rechercherCompte(Compte *tab, int taille, char numero[]);
void cloturerCompte(Compte *c);
void afficherComptes(Compte *tab, int taille, Maillon *liste);

int depot(Compte *c, double montant, Transaction **historique);
int retrait(Compte *c, double montant, Transaction **historique);

int ajouterTransaction(Transaction **historique, char numero[], char type[], double montant);
void afficherHistorique(Transaction *p, char numero[]);
void libererHistorique(Transaction *p);

int sauvegarderComptes(Compte *tab, int taille);
int chargerComptes(Compte **tab, int *taille);
int sauvegarderHistorique(Transaction *p);
int chargerHistorique(Transaction **historique, Compte *tab, int taille);
void sauvegarder(Compte *tab, int taille, Transaction *historique);

void statistiques(Compte *tab, int n, Transaction *p);
void releve(Compte c, Maillon *liste, Transaction *p);

/* ========== PARTIE WIEM ========== */
double saisir(char message[], int decimales);

/* clients.c */
Maillon *chercherParCIN(Maillon *p, char cin[]);
Maillon *chercherClientParID(Maillon *p, int id);
Maillon *ajouterClient(Maillon *liste);
void afficherClients(Maillon *liste);
void libererClients(Maillon *liste);

/* fichiers_clients.c */
int sauvegarderClients(Maillon *liste);
int chargerClients(Maillon **liste);

/* modif_compte.c */
void modifierCompte(Compte *c);

/* suppression_compte.c */
int supprimerCompte(Compte **tab, int *taille, char numero[], Transaction **historique);

/* virement.c */
int transfert(Compte *src, Compte *dst, double montant, Transaction **historique);

#endif
