#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <string.h>

//Structures
typedef struct {
    int idProduit;
    char nom[50];
    char categorie[50];
    float prix;
    int stock;
    char description[100];
} Produit;

typedef struct {
    int idClient;
    char nom[50];
    char prenom[50];
    char email[50];
    float solde;
} Client;

//Variables globale
extern Client client;
extern int clientCree;
extern int historique[100][2];
extern int historiqueCount;
extern Produit produits[100];
extern int nbProduits;

//Prototypes
void menu();
void gestionProfil();
void gestionSolde();
void consultationProduits();
void effectuerAchat();
void statistiques();

#endif