#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "date.h"

#ifndef ELEVE_H
#define ELEVE_H

typedef struct eleve
{
  char nom[50];
  char prenom[50];
  struct tm date;

} eleve_t;

void AfficherEleve(const eleve_t *eleve);

void SaisirEleve(eleve_t *eleve);

void ModifierEleve(eleve_t *eleve);

int Rechercher(char *nom, char *prenom);

void ModifierEleveListe();

void AjouterEleve();

void Supprimer(char *nom, char *prenom);

void RechercheGlobalEleve(char *nom, char *prenom);

#endif