#include "client.h"
#include "utils.h"

// renvoie l'indice du client qui a ce numero ou -1
int chercherClient(Boutique *b, int id)
{
    int i;

    for (i = 0; i < b->nbClients; i++)
    {
        if (b->clients[i].idClient == id)
        {
            return i;
        }
    }
    return -1;
}

// renvoie 1 si un autre client utilise deja cet email
int emailExiste(Boutique *b, char email[], int idIgnore)
{
    int i;

    for (i = 0; i < b->nbClients; i++)
    {
        if (b->clients[i].idClient != idIgnore && strcmp(b->clients[i].email, email) == 0)
        {
            return 1;
        }
    }
    return 0;
}

// ajoute un client a la fin du tableau des clients
int enregistrerClient(Boutique *b, Client c)
{
    Client *temp;

    if (emailValide(c.email) == 0)
    {
        printf("Erreur : l'email doit contenir un @.\n");
        return 0;
    }
    if (emailExiste(b, c.email, 0) == 1)
    {
        printf("Erreur : cet email est deja utilise.\n");
        return 0;
    }
    if (b->nbClients == b->capaciteClients)
    {
        temp = realloc(b->clients, b->capaciteClients * 2 * sizeof(Client));
        if (temp == NULL)
        {
            printf("Erreur : memoire insuffisante.\n");
            return 0;
        }
        b->clients = temp;
        b->capaciteClients = b->capaciteClients * 2;
    }
    c.idClient = b->idClientSuivant;
    b->idClientSuivant++;
    c.pointsFidelite = 0;
    c.nbCommandes = 0;
    c.capaciteCommandes = 0;
    c.commandes = NULL;
    c.actif = 1;
    b->clients[b->nbClients] = c;
    b->nbClients++;
    return 1;
}

// compte les commandes du client qui ne sont pas annulees
int nbCommandesActives(Client *c)
{
    int i;
    int nb = 0;

    for (i = 0; i < c->nbCommandes; i++)
    {
        if (strcmp(c->commandes[i].statut, ANNULEE) != 0)
        {
            nb++;
        }
    }
    return nb;
}

// calcule le total HT des commandes non annulees du client
float chiffreAffairesClient(Client *c)
{
    int i;
    float total = 0;

    for (i = 0; i < c->nbCommandes; i++)
    {
        if (strcmp(c->commandes[i].statut, ANNULEE) != 0)
        {
            total = total + c->commandes[i].montantHT;
        }
    }
    return total;
}

// demande une adresse complete
void lireAdresse(Adresse *a)
{
    lireTexte("Rue : ", a->rue, 80);
    lireTexte("Ville : ", a->ville, 50);
    do
    {
        lireTexte("Code postal : ", a->codePostal, 6);
        if (chiffresValides(a->codePostal, 5) == 0)
        {
            printf("Erreur : le code postal doit avoir 5 chiffres.\n");
        }
    } while (chiffresValides(a->codePostal, 5) == 0);
    lireTexte("Pays : ", a->pays, 50);
}

// demande les informations d'un nouveau client et l'ajoute
void ajouterClient(Boutique *b)
{
    Client c;
    int ok;

    lireTexte("Nom : ", c.nom, 50);
    lireTexte("Prenom : ", c.prenom, 50);
    do
    {
        lireTexte("Email : ", c.email, 80);
        ok = 1;
        if (emailValide(c.email) == 0)
        {
            printf("Erreur : l'email doit contenir un @.\n");
            ok = 0;
        }
        else if (emailExiste(b, c.email, 0) == 1)
        {
            printf("Erreur : cet email est deja utilise.\n");
            ok = 0;
        }
    } while (ok == 0);
    do
    {
        lireTexte("Telephone : ", c.telephone, 15);
        if (chiffresValides(c.telephone, 10) == 0)
        {
            printf("Erreur : le telephone doit avoir 10 chiffres.\n");
        }
    } while (chiffresValides(c.telephone, 10) == 0);
    lireAdresse(&c.adresse);
    if (enregistrerClient(b, c) == 1)
    {
        printf("Client ajoute avec le numero %d.\n", b->idClientSuivant - 1);
    }
}

// modifie les informations d'un client
void modifierClient(Boutique *b)
{
    Client *c;
    char email[80];
    int id;
    int index;
    int ok;

    id = lireEntier("Numero du client : ", 1, 100000);
    index = chercherClient(b, id);
    if (index == -1)
    {
        printf("Erreur : client introuvable.\n");
        return;
    }
    c = &b->clients[index];
    lireTexte("Nom : ", c->nom, 50);
    lireTexte("Prenom : ", c->prenom, 50);
    do
    {
        lireTexte("Email : ", email, 80);
        ok = 1;
        if (emailValide(email) == 0)
        {
            printf("Erreur : l'email doit contenir un @.\n");
            ok = 0;
        }
        else if (emailExiste(b, email, c->idClient) == 1)
        {
            printf("Erreur : cet email est deja utilise.\n");
            ok = 0;
        }
    } while (ok == 0);
    strcpy(c->email, email);
    do
    {
        lireTexte("Telephone : ", c->telephone, 15);
        if (chiffresValides(c->telephone, 10) == 0)
        {
            printf("Erreur : le telephone doit avoir 10 chiffres.\n");
        }
    } while (chiffresValides(c->telephone, 10) == 0);
    lireAdresse(&c->adresse);
    printf("Client modifie.\n");
}

// supprime un client en le rendant inactif
void supprimerClient(Boutique *b)
{
    int id;
    int index;

    id = lireEntier("Numero du client : ", 1, 100000);
    index = chercherClient(b, id);
    if (index == -1)
    {
        printf("Erreur : client introuvable.\n");
        return;
    }
    if (b->clients[index].actif == 0)
    {
        printf("Erreur : client deja supprime.\n");
        return;
    }
    if (nbCommandesActives(&b->clients[index]) > 0)
    {
        printf("Erreur : ce client a des commandes non annulees.\n");
        return;
    }
    printf("Client : %s %s\n", b->clients[index].prenom, b->clients[index].nom);
    if (lireEntier("Confirmer ? (1 = oui, 0 = non) : ", 0, 1) == 1)
    {
        b->clients[index].actif = 0;
        printf("Client supprime.\n");
    }
    else
    {
        printf("Suppression annulee.\n");
    }
}

// affiche tous les clients sous forme de tableau
void afficherListeClients(Boutique *b)
{
    int i;

    printf("\n=== Liste des clients ===\n");
    printf("%-4s %-15s %-15s %-28s %-15s %5s %10s %6s %s\n", "Num", "Nom", "Prenom", "Email",
           "Ville", "Cmd", "CA HT", "Points", "Etat");
    for (i = 0; i < b->nbClients; i++)
    {
        printf("%-4d %-15s %-15s %-28s %-15s %5d %10.2f %6d ", b->clients[i].idClient,
               b->clients[i].nom, b->clients[i].prenom, b->clients[i].email,
               b->clients[i].adresse.ville, b->clients[i].nbCommandes,
               chiffreAffairesClient(&b->clients[i]), b->clients[i].pointsFidelite);
        if (b->clients[i].actif == 1)
        {
            printf("actif\n");
        }
        else
        {
            printf("supprime\n");
        }
    }
}

// affiche la fiche d'un client avec ses commandes
void afficherFicheClient(Boutique *b)
{
    Client *c;
    Commande *cmd;
    int id;
    int index;
    int i;

    id = lireEntier("Numero du client : ", 1, 100000);
    index = chercherClient(b, id);
    if (index == -1)
    {
        printf("Erreur : client introuvable.\n");
        return;
    }
    c = &b->clients[index];
    printf("\n=== Fiche du client %d ===\n", c->idClient);
    printf("Nom : %s\n", c->nom);
    printf("Prenom : %s\n", c->prenom);
    printf("Email : %s\n", c->email);
    printf("Telephone : %s\n", c->telephone);
    printf("Adresse : %s, %s %s, %s\n", c->adresse.rue, c->adresse.codePostal, c->adresse.ville,
           c->adresse.pays);
    printf("Points de fidelite : %d\n", c->pointsFidelite);
    if (c->actif == 1)
    {
        printf("Etat : actif\n");
    }
    else
    {
        printf("Etat : supprime\n");
    }
    printf("Historique des commandes :\n");
    if (c->nbCommandes == 0)
    {
        printf("Aucune commande.\n");
    }
    else
    {
        printf("%-6s %-10s %-10s %6s %10s %10s\n", "Numero", "Date", "Statut", "Lignes",
               "Total HT", "Total TTC");
        for (i = 0; i < c->nbCommandes; i++)
        {
            cmd = &c->commandes[i];
            printf("%-6d %02d/%02d/%d %-10s %6d %10.2f %10.2f\n", cmd->numero,
                   cmd->dateCommande.jour, cmd->dateCommande.mois, cmd->dateCommande.annee,
                   cmd->statut, cmd->nbLignes, cmd->montantHT, cmd->montantTTC);
        }
    }
    printf("Chiffre d'affaires : %.2f EUR HT\n", chiffreAffairesClient(c));
}
