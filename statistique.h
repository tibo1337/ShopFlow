#ifndef STATISTIQUE_H
#define STATISTIQUE_H

#include "types.h"

void chiffreAffaires(Boutique *b, int mois, int annee, float *totalHT, float *totalTTC);
void afficherChiffreAffaires(Boutique *b);
void afficherChiffreAffairesMois(Boutique *b);
void afficherChiffreAffairesAnnee(Boutique *b);
void palmaresProduits(Boutique *b);
void palmaresClients(Boutique *b);
void statistiquesCategories(Boutique *b);

#endif
