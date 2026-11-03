#ifndef PRODUIT_H
#define PRODUIT_H

#include "types.h"

int chercherProduit(Boutique *b, char reference[]);
int enregistrerProduit(Boutique *b, Produit p);
int produitDansCommande(Boutique *b, char reference[]);
void afficherProduit(Produit p);
void afficherCatalogue(Boutique *b);
void afficherProduitsDisponibles(Boutique *b);
void afficherAlertes(Boutique *b);
void ajouterProduit(Boutique *b);
void modifierProduit(Boutique *b);
void supprimerProduit(Boutique *b);
void rechercherProduit(Boutique *b);
void rechercheMultiCriteres(Boutique *b);

#endif
