#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef DATE_H
#define DATE_H

void AfficherDate(const struct tm *date);

void SaisirDate(struct tm *date);

#endif