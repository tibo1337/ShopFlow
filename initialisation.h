#ifndef INITIALISATION_H
#define INITIALISATION_H

#include "types.h"

int initialiserBoutique(Boutique *b);
void commandeDemo(Boutique *b, int idClient, Date d, char statut[], char refs[][12], int quantites[], int nb);
void initialiserDonneesTest(Boutique *b);
void detruireBoutique(Boutique *b);

#endif
