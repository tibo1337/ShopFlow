#include "utils.h"

// lit une ligne au clavier et enleve le retour a la ligne
void lireLigne(char ligne[], int taille)
{
    int longueur;
    int c;

    if (fgets(ligne, taille, stdin) == NULL)
    {
        printf("\nFin de la saisie : arret du programme.\n");
        exit(0);
    }
    longueur = strlen(ligne);
    if (longueur > 0 && ligne[longueur - 1] == '\n')
    {
        ligne[strcspn(ligne, "\n")] = '\0';
    }
    else
    {
        c = getchar();
        while (c != '\n' && c != EOF)
        {
            c = getchar();
        }
    }
}

// demande un texte non vide qui tient dans le tableau
void lireTexte(char message[], char texte[], int taille)
{
    char ligne[200];
    int longueur;

    do
    {
        printf("%s", message);
        lireLigne(ligne, 200);
        longueur = strlen(ligne);
        if (longueur == 0)
        {
            printf("Erreur : ce champ ne doit pas etre vide.\n");
        }
        else if (longueur > taille - 1)
        {
            printf("Erreur : %d caracteres maximum.\n", taille - 1);
        }
    } while (longueur == 0 || longueur > taille - 1);

    strcpy(texte, ligne);
}

// renvoie 1 si le texte ne contient que des chiffres
int estNombre(char texte[])
{
    int i;

    if (strlen(texte) == 0)
    {
        return 0;
    }
    for (i = 0; texte[i] != '\0'; i++)
    {
        if (texte[i] < '0' || texte[i] > '9')
        {
            return 0;
        }
    }
    return 1;
}

// demande un entier entre min et max
int lireEntier(char message[], int min, int max)
{
    char ligne[20];
    int valeur = 0;
    int ok = 0;

    do
    {
        printf("%s", message);
        lireLigne(ligne, 20);
        if (estNombre(ligne) == 0 || strlen(ligne) > 9)
        {
            printf("Erreur : saisir un nombre entier.\n");
        }
        else
        {
            valeur = atoi(ligne);
            if (valeur < min || valeur > max)
            {
                printf("Erreur : la valeur doit etre entre %d et %d.\n", min, max);
            }
            else
            {
                ok = 1;
            }
        }
    } while (ok == 0);

    return valeur;
}

// demande un nombre a virgule entre min et max
float lireReel(char message[], float min, float max)
{
    char ligne[20];
    float valeur = 0;
    int ok = 0;
    int correct;
    int nbPoints;
    int i;

    do
    {
        printf("%s", message);
        lireLigne(ligne, 20);
        correct = 1;
        nbPoints = 0;
        for (i = 0; ligne[i] != '\0'; i++)
        {
            if (ligne[i] == ',')
            {
                ligne[i] = '.';
            }
            if (ligne[i] == '.')
            {
                nbPoints++;
            }
            else if (ligne[i] < '0' || ligne[i] > '9')
            {
                correct = 0;
            }
        }
        if (strlen(ligne) == 0 || strlen(ligne) > 9 || correct == 0 || nbPoints > 1)
        {
            printf("Erreur : saisir un nombre (exemple : 79.90).\n");
        }
        else
        {
            valeur = atof(ligne);
            if (valeur < min || valeur > max)
            {
                printf("Erreur : la valeur doit etre entre %.2f et %.2f.\n", min, max);
            }
            else
            {
                ok = 1;
            }
        }
    } while (ok == 0);

    return arrondir(valeur);
}

// renvoie 1 si l'annee est bissextile
int estBissextile(int annee)
{
    if ((annee % 4 == 0 && annee % 100 != 0) || annee % 400 == 0)
    {
        return 1;
    }
    return 0;
}

// renvoie 1 si la date existe
int dateValide(Date d)
{
    int joursParMois[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (d.annee < 2000 || d.annee > 2100 || d.mois < 1 || d.mois > 12)
    {
        return 0;
    }
    if (estBissextile(d.annee) == 1)
    {
        joursParMois[1] = 29;
    }
    if (d.jour < 1 || d.jour > joursParMois[d.mois - 1])
    {
        return 0;
    }
    return 1;
}

// demande une date valide
void lireDate(Date *d)
{
    do
    {
        d->jour = lireEntier("Jour : ", 1, 31);
        d->mois = lireEntier("Mois : ", 1, 12);
        d->annee = lireEntier("Annee : ", 2000, 2100);
        if (dateValide(*d) == 0)
        {
            printf("Erreur : cette date n'existe pas.\n");
        }
    } while (dateValide(*d) == 0);
}

// renvoie 1 si l'email contient un seul @ qui n'est ni au debut ni a la fin
int emailValide(char email[])
{
    int i;
    int nbArobase = 0;
    int longueur = strlen(email);

    for (i = 0; i < longueur; i++)
    {
        if (email[i] == '@')
        {
            nbArobase++;
        }
    }
    if (nbArobase != 1 || email[0] == '@' || email[longueur - 1] == '@')
    {
        return 0;
    }
    return 1;
}

// renvoie 1 si le texte contient exactement "longueur" chiffres
int chiffresValides(char texte[], int longueur)
{
    if (estNombre(texte) == 1 && (int)strlen(texte) == longueur)
    {
        return 1;
    }
    return 0;
}

// arrondit un montant au centime
float arrondir(float valeur)
{
    return (long long)(valeur * 100 + 0.5) / 100.0;
}
