#ifndef COMMANDE_H
#define COMMANDE_H

#include "types.h"

float tauxRemise(float montantBrut);
int pointsFidelite(float montantTTC);
void calculCommande(Commande *cmd);
Commande *chercherCommande(Boutique *b, int numero, int *indexClient);
int chercherLigne(Commande *cmd, char reference[]);
Commande *nouvelleCommande(Boutique *b, int indexClient, Date d);
void validerCommande(Boutique *b, int indexClient);
int ajouterLigne(Boutique *b, Commande *cmd, char reference[], int quantite);
int supprimerLigne(Boutique *b, Commande *cmd, char reference[]);
void reintegrerStock(Boutique *b, Commande *cmd);
int annulerCommande(Boutique *b, Client *c, Commande *cmd);
void mettreAJourPoints(Client *c, float ancienTTC, float nouveauTTC);
void afficherCommande(Boutique *b, Commande *cmd);
void creerCommande(Boutique *b);
void saisirAjoutLigne(Boutique *b);
void saisirSuppressionLigne(Boutique *b);
void saisirChangementStatut(Boutique *b);
void saisirAnnulation(Boutique *b);
void afficherUneCommande(Boutique *b);

#endif
