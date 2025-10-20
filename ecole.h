#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "classe.h"

#ifndef ECOLE_H
#define ECOLE_H

typedef struct ecole
{
  char nom[50];
  int nbClasses;
  classe_t tabClasses[20];
} ecole_t;

void AfficherEcole(const ecole_t *ecole);

void SaisirEcole(ecole_t *ecole);

void DeterminerNiveau(int age, char *niveau);

void RepartitionNiveau();

void Update();

void AfficherEcoleBIN();

void afficherMenu();

void BackUpEcole();

#endif