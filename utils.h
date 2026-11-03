#ifndef UTILS_H
#define UTILS_H

#include "types.h"

void lireLigne(char ligne[], int taille);
void lireTexte(char message[], char texte[], int taille);
int estNombre(char texte[]);
int lireEntier(char message[], int min, int max);
float lireReel(char message[], float min, float max);
int estBissextile(int annee);
int dateValide(Date d);
void lireDate(Date *d);
int emailValide(char email[]);
int chiffresValides(char texte[], int longueur);
float arrondir(float valeur);

#endif
