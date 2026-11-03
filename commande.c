#include "commande.h"
#include "produit.h"
#include "client.h"
#include "utils.h"

// renvoie le taux de remise selon le montant brut HT
float tauxRemise(float montantBrut)
{
    float taux;

    if (montantBrut < 100)
    {
        taux = 0;
    }
    else if (montantBrut < 300)
    {
        taux = 5;
    }
    else if (montantBrut < 600)
    {
        taux = 10;
    }
    else
    {
        taux = 15;
    }
    return taux;
}

// renvoie 1 point par tranche complete de 10 euros TTC
int pointsFidelite(float montantTTC)
{
    long long centimes;

    centimes = (long long)(montantTTC * 100 + 0.5);
    return centimes / 1000;
}

// recalcule tous les montants de la commande
void calculCommande(Commande *cmd)
{
    int i;
    long long brutCentimes;
    long long remiseCentimes;

    cmd->montantBrutHT = 0;
    for (i = 0; i < cmd->nbLignes; i++)
    {
        cmd->lignes[i].sousTotalHT = arrondir(cmd->lignes[i].quantite * cmd->lignes[i].prixUnitaireHT);
        cmd->montantBrutHT = cmd->montantBrutHT + cmd->lignes[i].sousTotalHT;
    }
    cmd->montantBrutHT = arrondir(cmd->montantBrutHT);
    cmd->tauxRemise = tauxRemise(cmd->montantBrutHT);
    brutCentimes = (long long)(cmd->montantBrutHT * 100 + 0.5);
    remiseCentimes = (brutCentimes * (int)cmd->tauxRemise + 50) / 100;
    cmd->montantRemise = remiseCentimes / 100.0;
    cmd->montantHT = arrondir(cmd->montantBrutHT - cmd->montantRemise);
    cmd->montantTVA = arrondir(cmd->montantHT * TAUX_TVA);
    if (cmd->nbLignes > 0 && cmd->montantBrutHT < SEUIL_PORT_OFFERT)
    {
        cmd->fraisPort = FRAIS_PORT;
    }
    else
    {
        cmd->fraisPort = 0;
    }
    cmd->montantTTC = arrondir(cmd->montantHT + cmd->montantTVA + cmd->fraisPort);
}

// cherche une commande par son numero dans tous les clients
Commande *chercherCommande(Boutique *b, int numero, int *indexClient)
{
    int i;
    int j;
    Commande *resultat = NULL;

    for (i = 0; i < b->nbClients; i++)
    {
        for (j = 0; j < b->clients[i].nbCommandes; j++)
        {
            if (b->clients[i].commandes[j].numero == numero)
            {
                *indexClient = i;
                resultat = &b->clients[i].commandes[j];
            }
        }
    }
    return resultat;
}

// renvoie l'indice de la ligne du produit ou -1
int chercherLigne(Commande *cmd, char reference[])
{
    int j;
    int indice = -1;

    for (j = 0; j < cmd->nbLignes; j++)
    {
        if (strcmp(cmd->lignes[j].refProduit, reference) == 0)
        {
            indice = j;
        }
    }
    return indice;
}

// prepare une commande vide pour le client sans la compter
Commande *nouvelleCommande(Boutique *b, int indexClient, Date d)
{
    Client *c;
    Commande *cmd;
    Commande *temp;
    int nouvelleCapacite;

    c = &b->clients[indexClient];
    if (c->nbCommandes == c->capaciteCommandes)
    {
        if (c->capaciteCommandes == 0)
        {
            nouvelleCapacite = 2;
        }
        else
        {
            nouvelleCapacite = c->capaciteCommandes * 2;
        }
        temp = (Commande*) realloc(c->commandes, nouvelleCapacite * sizeof(Commande));
        if (temp == NULL)
        {
            printf("Erreur : memoire insuffisante.\n");
            return NULL;
        }
        c->commandes = temp;
        c->capaciteCommandes = nouvelleCapacite;
    }

    cmd = &c->commandes[c->nbCommandes];
    cmd->lignes = (LigneCommande*) malloc(4 * sizeof(LigneCommande));
    if (cmd->lignes == NULL)
    {
        printf("Erreur : memoire insuffisante.\n");
        return NULL;
    }
    cmd->capaciteLignes = 4;
    cmd->nbLignes = 0;
    cmd->numero = 0;
    cmd->idClient = c->idClient;
    cmd->dateCommande = d;
    strcpy(cmd->statut, EN_COURS);
    cmd->adresseLivraison = c->adresse;
    calculCommande(cmd);
    return cmd;
}

// donne un numero a la commande et la compte chez le client
void validerCommande(Boutique *b, int indexClient)
{
    Client *c;
    Commande *cmd;

    c = &b->clients[indexClient];
    cmd = &c->commandes[c->nbCommandes];
    cmd->numero = b->numeroSuivant;
    b->numeroSuivant++;
    c->nbCommandes++;
    c->pointsFidelite = c->pointsFidelite + pointsFidelite(cmd->montantTTC);
}

// ajoute un produit a la commande et diminue le stock
int ajouterLigne(Boutique *b, Commande *cmd, char reference[], int quantite)
{
    int indexProduit;
    int j;
    int nouvelleCapacite;
    Produit *p;
    LigneCommande *temp;

    if (strcmp(cmd->statut, EN_COURS) != 0)
    {
        printf("Erreur : la commande n'est plus EN_COURS.\n");
        return 0;
    }
    indexProduit = chercherProduit(b, reference);
    if (indexProduit == -1)
    {
        printf("Erreur : produit introuvable.\n");
        return 0;
    }
    p = &b->produits[indexProduit];
    if (p->actif == 0)
    {
        printf("Erreur : ce produit n'est plus vendu.\n");
        return 0;
    }
    if (quantite > p->quantiteStock)
    {
        printf("Erreur : stock insuffisant (%d disponible(s)).\n", p->quantiteStock);
        return 0;
    }

    j = chercherLigne(cmd, reference);
    if (j != -1)
    {
        cmd->lignes[j].quantite = cmd->lignes[j].quantite + quantite;
    }
    else
    {
        if (cmd->nbLignes == cmd->capaciteLignes)
        {
            nouvelleCapacite = cmd->capaciteLignes * 2;
            temp = (LigneCommande*) realloc(cmd->lignes, nouvelleCapacite * sizeof(LigneCommande));
            if (temp == NULL)
            {
                printf("Erreur : memoire insuffisante.\n");
                return 0;
            }
            cmd->lignes = temp;
            cmd->capaciteLignes = nouvelleCapacite;
        }
        strcpy(cmd->lignes[cmd->nbLignes].refProduit, p->reference);
        strcpy(cmd->lignes[cmd->nbLignes].designation, p->designation);
        cmd->lignes[cmd->nbLignes].quantite = quantite;
        cmd->lignes[cmd->nbLignes].prixUnitaireHT = p->prixUnitaireHT;
        cmd->nbLignes++;
    }
    p->quantiteStock = p->quantiteStock - quantite;
    calculCommande(cmd);
    return 1;
}

// enleve une ligne de la commande et remet le stock
int supprimerLigne(Boutique *b, Commande *cmd, char reference[])
{
    int j;
    int k;
    int indexProduit;

    if (strcmp(cmd->statut, EN_COURS) != 0)
    {
        printf("Erreur : la commande n'est plus EN_COURS.\n");
        return 0;
    }
    j = chercherLigne(cmd, reference);
    if (j == -1)
    {
        printf("Erreur : ligne introuvable.\n");
        return 0;
    }
    if (cmd->nbLignes == 1)
    {
        printf("Erreur : une commande doit garder au moins une ligne (utilisez l'annulation).\n");
        return 0;
    }
    indexProduit = chercherProduit(b, reference);
    if (indexProduit != -1)
    {
        b->produits[indexProduit].quantiteStock = b->produits[indexProduit].quantiteStock + cmd->lignes[j].quantite;
    }
    for (k = j; k < cmd->nbLignes - 1; k++)
    {
        cmd->lignes[k] = cmd->lignes[k + 1];
    }
    cmd->nbLignes--;
    calculCommande(cmd);
    return 1;
}

// remet en stock les quantites de toutes les lignes
void reintegrerStock(Boutique *b, Commande *cmd)
{
    int i;
    int indexProduit;

    for (i = 0; i < cmd->nbLignes; i++)
    {
        indexProduit = chercherProduit(b, cmd->lignes[i].refProduit);
        if (indexProduit != -1)
        {
            b->produits[indexProduit].quantiteStock = b->produits[indexProduit].quantiteStock + cmd->lignes[i].quantite;
        }
    }
}

// annule une commande en cours et retire les points du client
int annulerCommande(Boutique *b, Client *c, Commande *cmd)
{
    if (strcmp(cmd->statut, EN_COURS) != 0)
    {
        printf("Erreur : seule une commande EN_COURS peut etre annulee.\n");
        return 0;
    }
    reintegrerStock(b, cmd);
    strcpy(cmd->statut, ANNULEE);
    c->pointsFidelite = c->pointsFidelite - pointsFidelite(cmd->montantTTC);
    if (c->pointsFidelite < 0)
    {
        c->pointsFidelite = 0;
    }
    return 1;
}

// corrige les points du client apres une modification de commande
void mettreAJourPoints(Client *c, float ancienTTC, float nouveauTTC)
{
    c->pointsFidelite = c->pointsFidelite - pointsFidelite(ancienTTC) + pointsFidelite(nouveauTTC);
    if (c->pointsFidelite < 0)
    {
        c->pointsFidelite = 0;
    }
}

// affiche le detail complet d'une commande
void afficherCommande(Boutique *b, Commande *cmd)
{
    int i;
    int indexClient;

    printf("\n===== Commande %d =====\n", cmd->numero);
    indexClient = chercherClient(b, cmd->idClient);
    if (indexClient == -1)
    {
        printf("Client : %d\n", cmd->idClient);
    }
    else
    {
        printf("Client : %d - %s %s\n", cmd->idClient, b->clients[indexClient].prenom, b->clients[indexClient].nom);
    }
    printf("Date : %02d/%02d/%d\n", cmd->dateCommande.jour, cmd->dateCommande.mois, cmd->dateCommande.annee);
    printf("Statut : %s\n", cmd->statut);
    printf("Livraison : %s, %s %s, %s\n", cmd->adresseLivraison.rue, cmd->adresseLivraison.codePostal,
           cmd->adresseLivraison.ville, cmd->adresseLivraison.pays);

    printf("\n%-12s %-30s %5s %12s %12s\n", "Reference", "Designation", "Qte", "Prix HT", "Sous-total");
    for (i = 0; i < cmd->nbLignes; i++)
    {
        printf("%-12s %-30s %5d %12.2f %12.2f\n", cmd->lignes[i].refProduit, cmd->lignes[i].designation,
               cmd->lignes[i].quantite, cmd->lignes[i].prixUnitaireHT, cmd->lignes[i].sousTotalHT);
    }

    printf("\nMontant brut HT          : %10.2f EUR\n", cmd->montantBrutHT);
    printf("Remise (%.0f %%)", cmd->tauxRemise);
    if (cmd->tauxRemise < 10)
    {
        printf(" ");
    }
    printf("            : %10.2f EUR\n", cmd->montantRemise);
    printf("Montant HT apres remise  : %10.2f EUR\n", cmd->montantHT);
    printf("TVA (20 %%)               : %10.2f EUR\n", cmd->montantTVA);
    if (cmd->fraisPort == 0)
    {
        printf("Frais de port            : %10s\n", "offerts");
    }
    else
    {
        printf("Frais de port            : %10.2f EUR\n", cmd->fraisPort);
    }
    printf("Total TTC                : %10.2f EUR\n", cmd->montantTTC);
    printf("Points de fidelite       : %10d\n", pointsFidelite(cmd->montantTTC));
}

// cree une nouvelle commande avec les produits choisis
void creerCommande(Boutique *b)
{
    int id;
    int index;
    int quantite;
    int continuer;
    char reference[12];
    Date d;
    Commande *cmd;

    id = lireEntier("Numero du client : ", 1, 100000);
    index = chercherClient(b, id);
    if (index == -1)
    {
        printf("Erreur : client introuvable.\n");
        return;
    }
    if (b->clients[index].actif == 0)
    {
        printf("Erreur : ce client est supprime.\n");
        return;
    }
    printf("Date de la commande :\n");
    lireDate(&d);
    cmd = nouvelleCommande(b, index, d);
    if (cmd == NULL)
    {
        return;
    }

    afficherProduitsDisponibles(b);
    do
    {
        lireTexte("Reference du produit : ", reference, 12);
        quantite = lireEntier("Quantite : ", 1, 1000);
        ajouterLigne(b, cmd, reference, quantite);
        continuer = lireEntier("Ajouter un autre produit ? (1 = oui, 0 = non) : ", 0, 1);
    } while (continuer == 1);

    if (cmd->nbLignes == 0)
    {
        free(cmd->lignes);
        cmd->lignes = NULL;
        printf("Aucun produit : commande abandonnee.\n");
    }
    else
    {
        validerCommande(b, index);
        printf("Commande %d creee.\n", cmd->numero);
        afficherCommande(b, cmd);
    }
}

// ajoute une ligne a une commande existante
void saisirAjoutLigne(Boutique *b)
{
    int numero;
    int index;
    int quantite;
    float ancien;
    char reference[12];
    Commande *cmd;

    numero = lireEntier("Numero de la commande : ", 1, 1000000);
    cmd = chercherCommande(b, numero, &index);
    if (cmd == NULL)
    {
        printf("Erreur : commande introuvable.\n");
        return;
    }
    ancien = cmd->montantTTC;
    lireTexte("Reference du produit : ", reference, 12);
    quantite = lireEntier("Quantite : ", 1, 1000);
    if (ajouterLigne(b, cmd, reference, quantite) == 1)
    {
        mettreAJourPoints(&b->clients[index], ancien, cmd->montantTTC);
        afficherCommande(b, cmd);
    }
}

// supprime une ligne d'une commande existante
void saisirSuppressionLigne(Boutique *b)
{
    int numero;
    int index;
    float ancien;
    char reference[12];
    Commande *cmd;

    numero = lireEntier("Numero de la commande : ", 1, 1000000);
    cmd = chercherCommande(b, numero, &index);
    if (cmd == NULL)
    {
        printf("Erreur : commande introuvable.\n");
        return;
    }
    ancien = cmd->montantTTC;
    lireTexte("Reference du produit : ", reference, 12);
    if (supprimerLigne(b, cmd, reference) == 1)
    {
        mettreAJourPoints(&b->clients[index], ancien, cmd->montantTTC);
        afficherCommande(b, cmd);
    }
}

// fait passer la commande au statut suivant
void saisirChangementStatut(Boutique *b)
{
    int numero;
    int index;
    Commande *cmd;

    numero = lireEntier("Numero de la commande : ", 1, 1000000);
    cmd = chercherCommande(b, numero, &index);
    if (cmd == NULL)
    {
        printf("Erreur : commande introuvable.\n");
        return;
    }
    if (strcmp(cmd->statut, EN_COURS) == 0)
    {
        strcpy(cmd->statut, EXPEDIEE);
        printf("Nouveau statut : %s\n", cmd->statut);
    }
    else if (strcmp(cmd->statut, EXPEDIEE) == 0)
    {
        strcpy(cmd->statut, LIVREE);
        printf("Nouveau statut : %s\n", cmd->statut);
    }
    else
    {
        printf("Erreur : aucun changement possible (statut %s).\n", cmd->statut);
    }
}

// annule une commande apres confirmation
void saisirAnnulation(Boutique *b)
{
    int numero;
    int index;
    int confirmation;
    Commande *cmd;

    numero = lireEntier("Numero de la commande : ", 1, 1000000);
    cmd = chercherCommande(b, numero, &index);
    if (cmd == NULL)
    {
        printf("Erreur : commande introuvable.\n");
        return;
    }
    afficherCommande(b, cmd);
    confirmation = lireEntier("Confirmer ? (1 = oui, 0 = non) : ", 0, 1);
    if (confirmation == 1 && annulerCommande(b, &b->clients[index], cmd) == 1)
    {
        printf("Commande annulee, stock remis a jour.\n");
    }
}

// affiche une commande choisie par son numero
void afficherUneCommande(Boutique *b)
{
    int numero;
    int index;
    Commande *cmd;

    numero = lireEntier("Numero de la commande : ", 1, 1000000);
    cmd = chercherCommande(b, numero, &index);
    if (cmd == NULL)
    {
        printf("Erreur : commande introuvable.\n");
        return;
    }
    afficherCommande(b, cmd);
}
