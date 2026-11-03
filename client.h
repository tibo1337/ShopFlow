#ifndef CLIENT_H
#define CLIENT_H

#include "types.h"

int chercherClient(Boutique *b, int id);
int emailExiste(Boutique *b, char email[], int idIgnore);
int enregistrerClient(Boutique *b, Client c);
int nbCommandesActives(Client *c);
float chiffreAffairesClient(Client *c);
void lireAdresse(Adresse *a);
void ajouterClient(Boutique *b);
void modifierClient(Boutique *b);
void supprimerClient(Boutique *b);
void afficherListeClients(Boutique *b);
void afficherFicheClient(Boutique *b);

#endif
