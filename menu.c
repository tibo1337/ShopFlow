#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "utils.h"
#include "produit.h"
#include "client.h"
#include "commande.h"
#include "statistique.h"
#include "initialisation.h"

// affiche le menu des produits jusqu'au retour au menu principal
static void menuProduits(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES PRODUITS =====\n");
        printf("  1. Ajouter un produit\n");
        printf("  2. Modifier un produit\n");
        printf("  3. Supprimer un produit\n");
        printf("  4. Afficher le catalogue\n");
        printf("  5. Rechercher un produit\n");
        printf("  6. Recherche multi-criteres\n");
        printf("  7. Alertes de stock\n");
        printf("  0. Retour au menu principal\n");
        choix = lireEntier("  Votre choix : ", 0, 7);

        switch (choix)
        {
            case 1: ajouterProduit(b);         break;
            case 2: modifierProduit(b);        break;
            case 3: supprimerProduit(b);       break;
            case 4: afficherCatalogue(b);      break;
            case 5: rechercherProduit(b);      break;
            case 6: rechercheMultiCriteres(b); break;
            case 7: afficherAlertes(b);        break;
            case 0:                            break;
        }
    } while (choix != 0);
}

// affiche le menu des clients jusqu'au retour au menu principal
static void menuClients(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES CLIENTS =====\n");
        printf("  1. Ajouter un client\n");
        printf("  2. Modifier un client\n");
        printf("  3. Supprimer un client\n");
        printf("  4. Afficher la liste des clients\n");
        printf("  5. Afficher la fiche d'un client\n");
        printf("  0. Retour au menu principal\n");
        choix = lireEntier("  Votre choix : ", 0, 5);

        switch (choix)
        {
            case 1: ajouterClient(b);        break;
            case 2: modifierClient(b);       break;
            case 3: supprimerClient(b);      break;
            case 4: afficherListeClients(b); break;
            case 5: afficherFicheClient(b);  break;
            case 0:                          break;
        }
    } while (choix != 0);
}

// affiche le menu des commandes jusqu'au retour au menu principal
static void menuCommandes(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES COMMANDES =====\n");
        printf("  1. Creer une commande\n");
        printf("  2. Afficher une commande\n");
        printf("  3. Ajouter une ligne\n");
        printf("  4. Supprimer une ligne\n");
        printf("  5. Changer le statut\n");
        printf("  6. Annuler une commande\n");
        printf("  0. Retour au menu principal\n");
        choix = lireEntier("  Votre choix : ", 0, 6);

        switch (choix)
        {
            case 1: creerCommande(b);          break;
            case 2: afficherUneCommande(b);    break;
            case 3: saisirAjoutLigne(b);       break;
            case 4: saisirSuppressionLigne(b); break;
            case 5: saisirChangementStatut(b); break;
            case 6: saisirAnnulation(b);       break;
            case 0:                            break;
        }
    } while (choix != 0);
}

// affiche le menu des statistiques jusqu'au retour au menu principal
static void menuStatistiques(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== STATISTIQUES =====\n");
        printf("  1. Chiffre d'affaires global\n");
        printf("  2. Chiffre d'affaires d'un mois\n");
        printf("  3. Chiffre d'affaires d'une annee\n");
        printf("  4. Top 5 des produits\n");
        printf("  5. Palmares des clients\n");
        printf("  6. Alertes de stock\n");
        printf("  7. Statistiques par categorie\n");
        printf("  0. Retour au menu principal\n");
        choix = lireEntier("  Votre choix : ", 0, 7);

        switch (choix)
        {
            case 1: afficherChiffreAffaires(b);      break;
            case 2: afficherChiffreAffairesMois(b);  break;
            case 3: afficherChiffreAffairesAnnee(b); break;
            case 4: palmaresProduits(b);             break;
            case 5: palmaresClients(b);              break;
            case 6: afficherAlertes(b);              break;
            case 7: statistiquesCategories(b);       break;
            case 0:                                  break;
        }
    } while (choix != 0);
}

// programme principal : initialisation, menu principal, liberation de la memoire
int main(void)
{
    Boutique b;
    int choix;

    setvbuf(stdout, NULL, _IONBF, 0);

    if (initialiserBoutique(&b) == 0)
    {
        detruireBoutique(&b);
        return EXIT_FAILURE;
    }
    initialiserDonneesTest(&b);

    printf("  SHOPFLOW - Boutique en ligne\n");

    do
    {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("  1. Gestion des produits\n");
        printf("  2. Gestion des clients\n");
        printf("  3. Gestion des commandes\n");
        printf("  4. Statistiques\n");
        printf("  0. Quitter\n");
        choix = lireEntier("  Votre choix : ", 0, 4);

        switch (choix)
        {
            case 1: menuProduits(&b);     break;
            case 2: menuClients(&b);      break;
            case 3: menuCommandes(&b);    break;
            case 4: menuStatistiques(&b); break;
            case 0: printf("\n  Au revoir !\n"); break;
        }
    } while (choix != 0);

    detruireBoutique(&b);
    return EXIT_SUCCESS;
}
