#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "eleve.h"

#ifndef CLASSE_H
#define CLASSE_H

typedef struct Classe
{
  int nbEleves;
  char nomProf[50];
  char nom[5];
  eleve_t tabEleves[25];
} classe_t;

void AfficherClasse(const classe_t *classe);

void SaisirClasse(classe_t *classe);

void RechercherEleve(const classe_t *classe, char *nom, char *prenom);

void RepartitionClasse(const char *niveau);

void Aff(const char *NomClasse);

void RechercherDansClasse(char *nom, char *prenom, char *classe);

#endif