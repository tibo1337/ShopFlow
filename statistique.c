#include "statistique.h"
#include "produit.h"
#include "client.h"
#include "utils.h"

// calcule le chiffre d'affaires HT et TTC des commandes non annulees (0 = tous)
void chiffreAffaires(Boutique *b, int mois, int annee, float *totalHT, float *totalTTC)
{
    int i;
    int j;
    Commande *cmd;

    *totalHT = 0;
    *totalTTC = 0;
    for (i = 0; i < b->nbClients; i++)
    {
        for (j = 0; j < b->clients[i].nbCommandes; j++)
        {
            cmd = &b->clients[i].commandes[j];
            if (strcmp(cmd->statut, ANNULEE) != 0)
            {
                if ((mois == 0 || cmd->dateCommande.mois == mois) && (annee == 0 || cmd->dateCommande.annee == annee))
                {
                    *totalHT = *totalHT + cmd->montantHT;
                    *totalTTC = *totalTTC + cmd->montantTTC;
                }
            }
        }
    }
}

// affiche le chiffre d'affaires total de la boutique
void afficherChiffreAffaires(Boutique *b)
{
    float ht;
    float ttc;

    chiffreAffaires(b, 0, 0, &ht, &ttc);
    printf("Chiffre d'affaires total : %.2f EUR HT / %.2f EUR TTC\n", ht, ttc);
}

// affiche le chiffre d'affaires d'un mois choisi par l'utilisateur
void afficherChiffreAffairesMois(Boutique *b)
{
    int mois;
    int annee;
    float ht;
    float ttc;

    mois = lireEntier("Mois : ", 1, 12);
    annee = lireEntier("Annee : ", 2000, 2100);
    chiffreAffaires(b, mois, annee, &ht, &ttc);
    printf("Chiffre d'affaires de %02d/%d : %.2f EUR HT / %.2f EUR TTC\n", mois, annee, ht, ttc);
}

// affiche le chiffre d'affaires d'une annee choisie par l'utilisateur
void afficherChiffreAffairesAnnee(Boutique *b)
{
    int annee;
    float ht;
    float ttc;

    annee = lireEntier("Annee : ", 2000, 2100);
    chiffreAffaires(b, 0, annee, &ht, &ttc);
    printf("Chiffre d'affaires de %d : %.2f EUR HT / %.2f EUR TTC\n", annee, ht, ttc);
}

// affiche les 5 produits les plus vendus (tri a bulles decroissant)
void palmaresProduits(Boutique *b)
{
    int *quantites;
    int *indices;
    int i;
    int j;
    int k;
    int p;
    int temp;
    Commande *cmd;

    if (b->nbProduits == 0)
    {
        printf("\n=== Top 5 des produits les plus vendus ===\n");
        printf("Aucune vente.\n");
        return;
    }

    quantites = malloc(b->nbProduits * sizeof(int));
    indices = malloc(b->nbProduits * sizeof(int));
    if (quantites == NULL || indices == NULL)
    {
        printf("Erreur : memoire insuffisante.\n");
        free(quantites);
        free(indices);
        quantites = NULL;
        indices = NULL;
        return;
    }

    for (i = 0; i < b->nbProduits; i++)
    {
        quantites[i] = 0;
        indices[i] = i;
    }

    for (i = 0; i < b->nbClients; i++)
    {
        for (j = 0; j < b->clients[i].nbCommandes; j++)
        {
            cmd = &b->clients[i].commandes[j];
            if (strcmp(cmd->statut, ANNULEE) != 0)
            {
                for (k = 0; k < cmd->nbLignes; k++)
                {
                    p = chercherProduit(b, cmd->lignes[k].refProduit);
                    if (p != -1)
                    {
                        quantites[p] = quantites[p] + cmd->lignes[k].quantite;
                    }
                }
            }
        }
    }

    for (i = 0; i < b->nbProduits - 1; i++)
    {
        for (j = 0; j < b->nbProduits - i - 1; j++)
        {
            if (quantites[j] < quantites[j + 1])
            {
                temp = quantites[j];
                quantites[j] = quantites[j + 1];
                quantites[j + 1] = temp;
                temp = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = temp;
            }
        }
    }

    printf("\n=== Top 5 des produits les plus vendus ===\n");
    if (quantites[0] == 0)
    {
        printf("Aucune vente.\n");
    }
    else
    {
        printf("%-5s %-12s %-40s %s\n", "Rang", "Reference", "Designation", "Quantite");
        for (i = 0; i < 5 && i < b->nbProduits; i++)
        {
            if (quantites[i] > 0)
            {
                p = indices[i];
                printf("%-5d %-12s %-40s %d\n", i + 1, b->produits[p].reference, b->produits[p].designation, quantites[i]);
            }
        }
    }

    free(quantites);
    quantites = NULL;
    free(indices);
    indices = NULL;
}

// affiche tous les clients classes par chiffre d'affaires decroissant
void palmaresClients(Boutique *b)
{
    float *ca;
    int *indices;
    int i;
    int j;
    int c;
    float tempCa;
    int temp;

    if (b->nbClients == 0)
    {
        printf("\n=== Palmares des clients ===\n");
        printf("Aucun client.\n");
        return;
    }

    ca = malloc(b->nbClients * sizeof(float));
    indices = malloc(b->nbClients * sizeof(int));
    if (ca == NULL || indices == NULL)
    {
        printf("Erreur : memoire insuffisante.\n");
        free(ca);
        free(indices);
        ca = NULL;
        indices = NULL;
        return;
    }

    for (i = 0; i < b->nbClients; i++)
    {
        ca[i] = chiffreAffairesClient(&b->clients[i]);
        indices[i] = i;
    }

    for (i = 0; i < b->nbClients - 1; i++)
    {
        for (j = 0; j < b->nbClients - i - 1; j++)
        {
            if (ca[j] < ca[j + 1])
            {
                tempCa = ca[j];
                ca[j] = ca[j + 1];
                ca[j + 1] = tempCa;
                temp = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = temp;
            }
        }
    }

    printf("\n=== Palmares des clients ===\n");
    for (i = 0; i < b->nbClients; i++)
    {
        c = indices[i];
        printf("%d. Client %d : %s %s - %d commande(s) - %.2f EUR HT\n", i + 1, b->clients[c].idClient, b->clients[c].prenom, b->clients[c].nom, nbCommandesActives(&b->clients[c]), ca[i]);
    }

    free(ca);
    ca = NULL;
    free(indices);
    indices = NULL;
}

// affiche pour chaque categorie les produits, les ventes et la valeur du stock
void statistiquesCategories(Boutique *b)
{
    int i;
    int j;
    int k;
    int l;
    int p;
    int dejaVue;
    int nbActifs;
    int quantite;
    float ca;
    float valeurStock;
    Commande *cmd;

    printf("\n=== Statistiques par categorie ===\n");
    if (b->nbProduits == 0)
    {
        printf("Aucun produit.\n");
        return;
    }

    printf("%-20s %-12s %-16s %12s %16s\n", "Categorie", "Nb produits", "Quantite vendue", "CA HT", "Valeur du stock");
    for (i = 0; i < b->nbProduits; i++)
    {
        dejaVue = 0;
        for (j = 0; j < i; j++)
        {
            if (strcmp(b->produits[j].categorie, b->produits[i].categorie) == 0)
            {
                dejaVue = 1;
            }
        }

        if (dejaVue == 0)
        {
            nbActifs = 0;
            quantite = 0;
            ca = 0;
            valeurStock = 0;

            for (j = 0; j < b->nbProduits; j++)
            {
                if (b->produits[j].actif == 1 && strcmp(b->produits[j].categorie, b->produits[i].categorie) == 0)
                {
                    nbActifs++;
                    valeurStock = valeurStock + b->produits[j].prixUnitaireHT * b->produits[j].quantiteStock;
                }
            }

            for (j = 0; j < b->nbClients; j++)
            {
                for (k = 0; k < b->clients[j].nbCommandes; k++)
                {
                    cmd = &b->clients[j].commandes[k];
                    if (strcmp(cmd->statut, ANNULEE) != 0)
                    {
                        for (l = 0; l < cmd->nbLignes; l++)
                        {
                            p = chercherProduit(b, cmd->lignes[l].refProduit);
                            if (p != -1)
                            {
                                if (strcmp(b->produits[p].categorie, b->produits[i].categorie) == 0)
                                {
                                    quantite = quantite + cmd->lignes[l].quantite;
                                    ca = ca + cmd->lignes[l].sousTotalHT * (100 - cmd->tauxRemise) / 100;
                                }
                            }
                        }
                    }
                }
            }

            printf("%-20s %-12d %-16d %12.2f %16.2f\n", b->produits[i].categorie, nbActifs, quantite, ca, valeurStock);
        }
    }
}
