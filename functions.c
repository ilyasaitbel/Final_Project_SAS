#include "header.h"

Client client;
int clientCree = 0;
int historique[100][2];
int historiqueCount = 0;
Produit produits[100] = {
    {1, "Ordinateur Portable", "Electronique", 799.00, 5, "Ordinateur portable"},
    {2, "Smartphone", "Electronique", 499.00, 10, "Smartphone avec grand ecran"},
    {3, "Casque Audio", "Accessoires", 89.00, 15, "Casque audio avec"},
    {4, "Souris", "Accessoires", 25.00, 20, "Souris sans fil"},
    {5, "Clavier", "Accessoires", 45.00, 12, "Clavier"}
};
int nbProduits = 5;

void menu() {
    int choix;
    do {
        printf("\n=== SYSTEME D'ACHAT CLIENT ===\n\n");
        printf("1. Gestion du profil client\n");
        printf("2. Gestion du solde virtuel\n");
        printf("3. Consultation des produits\n");
        printf("4. Effectuer un achat\n");
        printf("5. Mes statistiques\n");
        printf("0. Quitter l'application\n");

        printf("ENTRER VOTRE CHOIX: ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: gestionProfil(); break;
            case 2: gestionSolde(); break;
            case 3: consultationProduits(); break;
            case 4: effectuerAchat(); break;
            case 5: statistiques(); break;
            case 0: printf("Merci. Au revoir!\n"); break;
            default: printf("Choix invalide. Reessayez.\n");
        }
    } while (choix != 0);
}

void gestionProfil() {
    int choice;
    printf("\n--- Menu du profil client ---\n");
    printf("1. Creer un profil client\n2. Modifier le profil client\n3. Afficher le profil client\n");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Nom: "); scanf("%s", client.nom);
        printf("Prenom: "); scanf("%s", client.prenom);
        client.idClient = 1;
        sprintf(client.email, "%s.%s@client.com", client.prenom, client.nom);
        client.solde = 0.00;
        printf("Profil client cree avec succes!\n");
        clientCree = 1;
    } 
    else if (choice == 2) {
        if (clientCree == 1) {
            printf("Nouveau nom: "); scanf("%s", client.nom);
            printf("Nouveau prenom: "); scanf("%s", client.prenom);
            sprintf(client.email, "%s.%s@client.com", client.prenom, client.nom);
            printf("Profil modifie avec succes!\n");
        } else printf("Aucun profil trouve.\n");
    } 
    else if (choice == 3) {
        if (clientCree == 1) {
            printf("\n--- Profil Client ---\n");
            printf("ID: %d\nNom: %s\nPrenom: %s\nEmail: %s\nSolde: %.2f MAD\n", client.idClient, client.nom, client.prenom, client.email, client.solde);
        } else printf("Aucun profil trouve.\n");
    } 
    else printf("Choix invalide.\n");
}

void gestionSolde() {
    if (clientCree == 0) {
        printf("Veuillez d'abord creer un profil.\n");
        return;
    }
    int choice;
    printf("\n--- Menu du solde ---\n1. Affichage du montant\n2. Depot d'argent\n");
    scanf("%d", &choice);
    if (choice == 1) {
        printf("Solde actuel: %.2f MAD\n", client.solde);
    } else if (choice == 2) {
        float montant;
        printf("Montant a deposer: "); scanf("%f", &montant);
        if (montant > 0) {
            client.solde += montant;
            printf("Nouveau solde: %.2f MAD\n", client.solde);
        } else printf("Montant invalide.\n");
    }
}

void consultationProduits() {
    int choice;
    printf("\n--- Catalogue des produits ---\n");
    printf("1. Afficher tout\n2. Rechercher\n3. Trier\nVotre choix: ");
    scanf("%d", &choice);

    if (choice == 1) {
        for (int i = 0; i < nbProduits; i++)
            printf("%d - %s | %s | %.2f MAD | Stock: %d\n", produits[i].idProduit, produits[i].nom, produits[i].categorie, produits[i].prix, produits[i].stock);
    } 
    else if (choice == 2) {
        char recherche[50];
        printf("Nom ou categorie: "); scanf("%s", recherche);
        for (int i = 0; i < nbProduits; i++) {
            if (strstr(produits[i].nom, recherche) || strstr(produits[i].categorie, recherche))
                printf("%d - %s | %s | %.2f MAD | Stock: %d\n", produits[i].idProduit, produits[i].nom, produits[i].categorie, produits[i].prix, produits[i].stock);
        }
    }
    else if (choice == 3) {
        int n;
        printf("1. Prix croissant\n2. Prix decroissant\n3. Nom A-Z\nVotre choix: ");
        scanf("%d", &n);

        for (int i = 0; i < nbProduits - 1; i++) {
            for (int j = i + 1; j < nbProduits; j++) {
                int cond = 0;
                if (n == 1 && produits[i].prix > produits[j].prix) cond = 1;
                if (n == 2 && produits[i].prix < produits[j].prix) cond = 1;
                if (n == 3 && strcmp(produits[i].nom, produits[j].nom) > 0) cond = 1;
                if (cond) {
                    Produit tmp = produits[i];
                    produits[i] = produits[j];
                    produits[j] = tmp;
                }
            }
        }
        for (int i = 0; i < nbProduits; i++)
            printf("%d - %s | %s | %.2f MAD | Stock: %d\n", produits[i].idProduit, produits[i].nom, produits[i].categorie, produits[i].prix, produits[i].stock);
    }
}
void effectuerAchat() {
    if (clientCree == 0) {
        printf("Veuillez d'abord creer un profil.\n");
        return;
    }
    int id, qte;
    for (int i = 0; i < nbProduits; i++)
        printf("%d - %s | %.2f MAD | Stock: %d\n", produits[i].idProduit, produits[i].nom, produits[i].prix, produits[i].stock);

    printf("Choisissez ID produit: "); scanf("%d", &id);
    printf("Quantite: "); scanf("%d", &qte);

    if (id < 1 || id > nbProduits || qte < 1 || qte > produits[id - 1].stock) {
        printf("Achat invalide.\n"); return;
    }

    float total = produits[id - 1].prix * qte;
    if (client.solde >= total) {
        client.solde -= total;
        produits[id - 1].stock -= qte;
        historique[historiqueCount][0] = produits[id - 1].idProduit;
        historique[historiqueCount][1] = qte;
        historiqueCount++;
        printf("Achat reussi: %.2f MAD. Nouveau solde: %.2f\n", total, client.solde);
    } else printf("Solde insuffisant.\n");
}
void statistiques() {
    if (clientCree == 0) {
        printf("Veuillez d'abord creer un profil.\n");
        return;
    }
    printf("\n--- Statistiques Client ---\n");
    printf("ID: %d\nNom: %s\nPrenom: %s\nEmail: %s\nSolde: %.2f\n", client.idClient, client.nom, client.prenom, client.email, client.solde);

    printf("\n--- Historique des achats ---\n");
    if (historiqueCount == 0)
        printf("Aucun achat effectue.\n");
    else {
        for (int i = 0; i < historiqueCount; i++) {
            int id = historique[i][0], qte = historique[i][1];
            for (int j = 0; j < nbProduits; j++) {
                if (produits[j].idProduit == id) {
                    printf("%s | qauntete: %d | Prix: %.2f\n", produits[j].nom, qte, produits[j].prix);
                    break;
                }
            }
        }
    }
}