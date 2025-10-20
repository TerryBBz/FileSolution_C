#include <stdio.h>
#include "date.h"

void AfficherDate(const struct tm *date)
{
	printf("Date de naissance : %02d/%02d/%d\n", date->tm_mday, date->tm_mon, date->tm_year);
}

void SaisirDate(struct tm *date)
{
	printf("Veuillez saisir la date au format jour/mois/an\n");
	scanf("%d/%d/%d", &date->tm_mday, &date->tm_mon, &date->tm_year);
}

void ModifierDate(struct tm *date)
{
	printf("Veuillez saisir la nouvelle date au format jour/mois/an\n");
	scanf("%d/%d/%d", &date->tm_mday, &date->tm_mon, &date->tm_year);
}
