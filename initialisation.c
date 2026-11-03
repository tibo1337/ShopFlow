#include "initialisation.h"
#include "produit.h"
#include "client.h"
#include "commande.h"

// Prepare une boutique vide et alloue les tableaux de depart
int initialiserBoutique(Boutique *b)
{
    strcpy(b->nom, "ShopFlow");
    b->produits = NULL;
    b->clients = NULL;
    b->nbProduits = 0;
    b->nbClients = 0;
    b->capaciteProduits = 0;
    b->capaciteClients = 0;
    b->numeroSuivant = 1001;
    b->idClientSuivant = 1;

    b->produits = (Produit*) malloc(10 * sizeof(Produit));
    if (b->produits == NULL)
    {
        printf("Erreur : memoire insuffisante.\n");
        return 0;
    }
    b->capaciteProduits = 10;

    b->clients = (Client*) malloc(8 * sizeof(Client));
    if (b->clients == NULL)
    {
        printf("Erreur : memoire insuffisante.\n");
        return 0;
    }
    b->capaciteClients = 8;

    return 1;
}

// Cree une commande de demonstration complete pour un client
void commandeDemo(Boutique *b, int idClient, Date d, char statut[], char refs[][12], int quantites[], int nb)
{
    int index;
    int i;
    Commande *cmd;

    index = chercherClient(b, idClient);
    if (index == -1)
    {
        return;
    }

    cmd = nouvelleCommande(b, index, d);
    if (cmd == NULL)
    {
        return;
    }

    for (i = 0; i < nb; i++)
    {
        ajouterLigne(b, cmd, refs[i], quantites[i]);
    }

    validerCommande(b, index);

    if (strcmp(statut, ANNULEE) == 0)
    {
        annulerCommande(b, &b->clients[index], cmd);
    }
    else
    {
        strcpy(cmd->statut, statut);
    }
}

// Remplit la boutique avec des produits, clients et commandes de test
void initialiserDonneesTest(Boutique *b)
{
    int i;
    Produit modele[8] = {
        {"PRD-0001", "Clavier mecanique", "Informatique", 79.90, 42, 10, 1},
        {"PRD-0002", "Souris sans fil", "Informatique", 24.50, 8, 15, 1},
        {"PRD-0003", "Ecran 27 pouces", "Informatique", 199.00, 6, 5, 1},
        {"PRD-0004", "Casque audio", "Audio", 89.90, 25, 10, 1},
        {"PRD-0005", "Enceinte Bluetooth", "Audio", 59.90, 12, 8, 1},
        {"PRD-0006", "Cable HDMI 2 m", "Accessoires", 9.90, 120, 30, 1},
        {"PRD-0007", "Hub USB-C 7 ports", "Accessoires", 49.90, 4, 10, 1},
        {"PRD-0008", "Disque SSD 1 To", "Stockage", 109.00, 18, 6, 1}
    };
    Client modeles[5] = {
        {0, "Martin", "Lucas", "lucas.martin@mail.fr", "0611223344",
         {"5 avenue Foch", "Lyon", "69006", "France"}, 0, 0, 0, NULL, 1},
        {0, "Dubois", "Emma", "emma.dubois@mail.fr", "0622334455",
         {"18 rue Nationale", "Lille", "59000", "France"}, 0, 0, 0, NULL, 1},
        {0, "Bernard", "Julie", "j.bernard@mail.fr", "0612345678",
         {"12 rue de la Paix", "Paris", "75002", "France"}, 0, 0, 0, NULL, 1},
        {0, "Petit", "Hugo", "hugo.petit@mail.fr", "0633445566",
         {"7 cours Mirabeau", "Aix-en-Provence", "13100", "France"}, 0, 0, 0, NULL, 1},
        {0, "Leroy", "Chloe", "chloe.leroy@mail.fr", "0644556677",
         {"3 place du Capitole", "Toulouse", "31000", "France"}, 0, 0, 0, NULL, 1}
    };
    char refs1[3][12] = {"PRD-0001", "PRD-0002", "PRD-0006"};
    int qtes1[3] = {1, 2, 3};
    Date d1 = {12, 3, 2026};
    char refs2[4][12] = {"PRD-0003", "PRD-0008", "PRD-0004", "PRD-0006"};
    int qtes2[4] = {2, 2, 1, 2};
    Date d2 = {20, 4, 2026};
    char refs3[1][12] = {"PRD-0005"};
    int qtes3[1] = {1};
    Date d3 = {5, 5, 2026};
    char refs4[2][12] = {"PRD-0007", "PRD-0004"};
    int qtes4[2] = {2, 1};
    Date d4 = {18, 6, 2026};
    char refs5[3][12] = {"PRD-0004", "PRD-0005", "PRD-0007"};
    int qtes5[3] = {2, 1, 1};
    Date d5 = {2, 9, 2026};
    char refs6[3][12] = {"PRD-0003", "PRD-0001", "PRD-0002"};
    int qtes6[3] = {1, 1, 1};
    Date d6 = {15, 10, 2026};

    for (i = 0; i < 8; i++)
    {
        enregistrerProduit(b, modele[i]);
    }

    for (i = 0; i < 5; i++)
    {
        enregistrerClient(b, modeles[i]);
    }

    commandeDemo(b, 1, d1, LIVREE, refs1, qtes1, 3);
    commandeDemo(b, 3, d2, EXPEDIEE, refs2, qtes2, 4);
    commandeDemo(b, 2, d3, LIVREE, refs3, qtes3, 1);
    commandeDemo(b, 4, d4, ANNULEE, refs4, qtes4, 2);
    commandeDemo(b, 3, d5, EN_COURS, refs5, qtes5, 3);
    commandeDemo(b, 5, d6, EN_COURS, refs6, qtes6, 3);
}

// Libere toute la memoire de la boutique de l interieur vers l exterieur
void detruireBoutique(Boutique *b)
{
    int i;
    int j;

    for (i = 0; i < b->nbClients; i++)
    {
        for (j = 0; j < b->clients[i].nbCommandes; j++)
        {
            free(b->clients[i].commandes[j].lignes);
            b->clients[i].commandes[j].lignes = NULL;
        }
        free(b->clients[i].commandes);
        b->clients[i].commandes = NULL;
        b->clients[i].nbCommandes = 0;
        b->clients[i].capaciteCommandes = 0;
    }

    free(b->clients);
    b->clients = NULL;
    b->nbClients = 0;
    b->capaciteClients = 0;

    free(b->produits);
    b->produits = NULL;
    b->nbProduits = 0;
    b->capaciteProduits = 0;
}
