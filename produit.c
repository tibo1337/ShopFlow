#include "produit.h"
#include "utils.h"

// renvoie l'indice du produit qui a cette reference ou -1
int chercherProduit(Boutique *b, char reference[])
{
    int i;

    for (i = 0; i < b->nbProduits; i++)
    {
        if (strcmp(b->produits[i].reference, reference) == 0)
        {
            return i;
        }
    }
    return -1;
}

// ajoute un produit a la fin du tableau des produits
int enregistrerProduit(Boutique *b, Produit p)
{
    Produit *temp;

    if (chercherProduit(b, p.reference) != -1)
    {
        printf("Erreur : la reference %s existe deja.\n", p.reference);
        return 0;
    }
    if (b->nbProduits == b->capaciteProduits)
    {
        temp = realloc(b->produits, b->capaciteProduits * 2 * sizeof(Produit));
        if (temp == NULL)
        {
            printf("Erreur : memoire insuffisante.\n");
            return 0;
        }
        b->produits = temp;
        b->capaciteProduits = b->capaciteProduits * 2;
    }
    p.actif = 1;
    b->produits[b->nbProduits] = p;
    b->nbProduits++;
    return 1;
}

// renvoie 1 si le produit est dans une commande non annulee
int produitDansCommande(Boutique *b, char reference[])
{
    int i;
    int j;
    int k;
    Commande *cmd;

    for (i = 0; i < b->nbClients; i++)
    {
        for (j = 0; j < b->clients[i].nbCommandes; j++)
        {
            cmd = &b->clients[i].commandes[j];
            if (strcmp(cmd->statut, ANNULEE) != 0)
            {
                for (k = 0; k < cmd->nbLignes; k++)
                {
                    if (strcmp(cmd->lignes[k].refProduit, reference) == 0)
                    {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// affiche un produit sur une ligne du tableau
void afficherProduit(Produit p)
{
    printf("%-10s %-22s %-14s %8.2f %6d %6d %10.2f ", p.reference, p.designation, p.categorie,
           p.prixUnitaireHT, p.quantiteStock, p.seuilAlerte, p.prixUnitaireHT * p.quantiteStock);
    if (p.actif == 0)
    {
        printf("supprime\n");
    }
    else if (p.quantiteStock <= p.seuilAlerte)
    {
        printf("ALERTE\n");
    }
    else
    {
        printf("ok\n");
    }
}

// affiche tous les produits et la valeur du stock
void afficherCatalogue(Boutique *b)
{
    int i;
    float valeurTotale = 0;

    printf("\n=== Catalogue des produits ===\n");
    printf("%-10s %-22s %-14s %8s %6s %6s %10s %s\n", "Reference", "Designation", "Categorie",
           "Prix HT", "Stock", "Seuil", "Valeur", "Etat");
    for (i = 0; i < b->nbProduits; i++)
    {
        afficherProduit(b->produits[i]);
        if (b->produits[i].actif == 1)
        {
            valeurTotale = valeurTotale + b->produits[i].prixUnitaireHT * b->produits[i].quantiteStock;
        }
    }
    printf("Valeur totale du stock (produits actifs) : %.2f EUR\n", valeurTotale);
}

// affiche les produits actifs qui sont en stock
void afficherProduitsDisponibles(Boutique *b)
{
    int i;

    printf("\n=== Produits disponibles ===\n");
    printf("%-10s %-22s %8s %6s\n", "Reference", "Designation", "Prix HT", "Stock");
    for (i = 0; i < b->nbProduits; i++)
    {
        if (b->produits[i].actif == 1 && b->produits[i].quantiteStock > 0)
        {
            printf("%-10s %-22s %8.2f %6d\n", b->produits[i].reference, b->produits[i].designation,
                   b->produits[i].prixUnitaireHT, b->produits[i].quantiteStock);
        }
    }
}

// affiche les produits dont le stock est sous le seuil d'alerte
void afficherAlertes(Boutique *b)
{
    int i;
    int nbAlertes = 0;

    printf("\n=== Alertes de stock ===\n");
    for (i = 0; i < b->nbProduits; i++)
    {
        if (b->produits[i].actif == 1 && b->produits[i].quantiteStock <= b->produits[i].seuilAlerte)
        {
            if (nbAlertes == 0)
            {
                printf("%-10s %-22s %6s %6s\n", "Reference", "Designation", "Stock", "Seuil");
            }
            printf("%-10s %-22s %6d %6d\n", b->produits[i].reference, b->produits[i].designation,
                   b->produits[i].quantiteStock, b->produits[i].seuilAlerte);
            nbAlertes++;
        }
    }
    if (nbAlertes == 0)
    {
        printf("Aucun produit en alerte.\n");
    }
}

// demande les informations d'un nouveau produit et l'ajoute
void ajouterProduit(Boutique *b)
{
    Produit p;

    lireTexte("Reference : ", p.reference, 12);
    if (chercherProduit(b, p.reference) != -1)
    {
        printf("Erreur : la reference %s existe deja.\n", p.reference);
        return;
    }
    lireTexte("Designation : ", p.designation, 60);
    lireTexte("Categorie : ", p.categorie, 30);
    p.prixUnitaireHT = lireReel("Prix unitaire HT : ", 0.01, 10000);
    p.quantiteStock = lireEntier("Quantite en stock : ", 0, 1000);
    p.seuilAlerte = lireEntier("Seuil d'alerte : ", 0, 1000);
    if (enregistrerProduit(b, p) == 1)
    {
        printf("Produit ajoute.\n");
    }
}

// modifie le prix, le stock et le seuil d'un produit
void modifierProduit(Boutique *b)
{
    char reference[12];
    int index;

    lireTexte("Reference du produit : ", reference, 12);
    index = chercherProduit(b, reference);
    if (index == -1)
    {
        printf("Erreur : produit introuvable.\n");
        return;
    }
    afficherProduit(b->produits[index]);
    b->produits[index].prixUnitaireHT = lireReel("Nouveau prix unitaire HT : ", 0.01, 10000);
    b->produits[index].quantiteStock = lireEntier("Nouvelle quantite en stock : ", 0, 1000);
    b->produits[index].seuilAlerte = lireEntier("Nouveau seuil d'alerte : ", 0, 1000);
    printf("Produit modifie.\n");
}

// supprime un produit en le rendant inactif
void supprimerProduit(Boutique *b)
{
    char reference[12];
    int index;

    lireTexte("Reference du produit : ", reference, 12);
    index = chercherProduit(b, reference);
    if (index == -1)
    {
        printf("Erreur : produit introuvable.\n");
        return;
    }
    if (b->produits[index].actif == 0)
    {
        printf("Erreur : produit deja supprime.\n");
        return;
    }
    if (produitDansCommande(b, reference) == 1)
    {
        printf("Erreur : produit utilise dans une commande non annulee.\n");
        return;
    }
    afficherProduit(b->produits[index]);
    if (lireEntier("Confirmer ? (1 = oui, 0 = non) : ", 0, 1) == 1)
    {
        b->produits[index].actif = 0;
        printf("Produit supprime.\n");
    }
    else
    {
        printf("Suppression annulee.\n");
    }
}

// recherche un produit par reference ou par mot-cle
void rechercherProduit(Boutique *b)
{
    char reference[12];
    char mot[60];
    int choix;
    int index;
    int i;
    int nbTrouves = 0;

    choix = lireEntier("1 = par reference exacte, 2 = par mot-cle : ", 1, 2);
    if (choix == 1)
    {
        lireTexte("Reference : ", reference, 12);
        index = chercherProduit(b, reference);
        if (index == -1)
        {
            printf("Produit introuvable.\n");
        }
        else
        {
            afficherProduit(b->produits[index]);
        }
    }
    else
    {
        lireTexte("Mot-cle : ", mot, 60);
        for (i = 0; i < b->nbProduits; i++)
        {
            if (strstr(b->produits[i].designation, mot) != NULL)
            {
                afficherProduit(b->produits[i]);
                nbTrouves++;
            }
        }
        if (nbTrouves == 0)
        {
            printf("Aucun produit trouve.\n");
        }
    }
}

// recherche les produits selon la categorie, le prix et le stock
void rechercheMultiCriteres(Boutique *b)
{
    char categorie[30];
    float prixMax;
    int enStock;
    int i;
    int nbTrouves = 0;

    lireTexte("Categorie : ", categorie, 30);
    prixMax = lireReel("Prix maximum : ", 0, 10000);
    enStock = lireEntier("En stock uniquement ? (1 = oui, 0 = non) : ", 0, 1);
    for (i = 0; i < b->nbProduits; i++)
    {
        if (b->produits[i].actif == 1 && strcmp(b->produits[i].categorie, categorie) == 0
            && b->produits[i].prixUnitaireHT <= prixMax
            && (enStock == 0 || b->produits[i].quantiteStock > 0))
        {
            afficherProduit(b->produits[i]);
            nbTrouves++;
        }
    }
    printf("%d produit(s) trouve(s).\n", nbTrouves);
}
