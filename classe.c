#include "classe.h"

void AfficherClasse(const classe_t *classe)
{
    printf("Nombre d'eleves : %d\n", classe->nbEleves);
    printf("Nom du Prof : %s\n", classe->nomProf);
    printf("Nom de la classe : %s\n", classe->nom);
    for (int i = 0; i < classe->nbEleves; i++)
    {
        AfficherEleve(&classe->tabEleves[i]);
    }
}

void SaisirClasse(classe_t *classe)
{
    printf("Saisissez le nombre d'eleves: \n");
    scanf("%d", &classe->nbEleves);
    printf("Saisissez le nom de l'instructeur: \n");
    scanf("%s", classe->nomProf);
    printf("Saisissez le nom de la classe: \n");
    scanf("%s", classe->nom);
    for (int i = 0; i < classe->nbEleves; i++)
    {
        SaisirEleve(&classe->tabEleves[i]);
    }
}

void RepartitionClasse(const char *niveau)
{
    int nbclasse = 1;
    char nv[10];
    strcpy(nv, niveau);
    strcat(nv, ".bin");

    FILE *ptrFichierNiveau = fopen(nv, "rb");
    if (ptrFichierNiveau == NULL)
    {
        perror("Erreur lecture fichier");
        exit(EXIT_FAILURE);
    }
    fseek(ptrFichierNiveau, 0, SEEK_END);
    int nbeleves = ftell(ptrFichierNiveau) / sizeof(eleve_t);
    rewind(ptrFichierNiveau);
    eleve_t *eleves = malloc(sizeof(eleve_t) * nbeleves);
    for (int i = 0; i < nbeleves; i++)
    {
        fread(&eleves[i], sizeof(eleve_t), 1, ptrFichierNiveau);
    }
    fclose(ptrFichierNiveau);
    while ((nbeleves / nbclasse) > 25)
    {
        nbclasse++;
    }

    for (int j = 0; j < nbeleves; j++)
    {
        for (int i = 0; i < nbclasse && j < nbeleves; i++)
        {
            char classe[10];
            sprintf(classe, "%s%c.bin", niveau, ('A' + i));
            FILE *ptrfichierclasse = fopen(classe, "ab");

            fwrite(&eleves[j], sizeof(eleve_t), 1, ptrfichierclasse);
            fclose(ptrfichierclasse);
            j++;
        }
        j--;
    }
    free(eleves);
}

void Aff(const char *NomClasse)
{
    char nomC[20];
    strcpy(nomC, NomClasse);
    strcat(nomC, ".bin");
    FILE *f1 = fopen(nomC, "rb");
    if (!f1)
    {
        perror("Erreur affichage du fichier classe");
        return;
    }
    fseek(f1, 0, SEEK_END);
    int nbeleves = ftell(f1) / sizeof(eleve_t);
    rewind(f1);
    eleve_t c;
    printf("CLASSE : %s\n---------------------------\n", NomClasse);
    for (int i = 0; i < nbeleves; i++)
    {
        fread(&c, sizeof(eleve_t), 1, f1);
        printf("%s %s %02d/%02d/%04d\n", c.nom, c.prenom, c.date.tm_mday, c.date.tm_mon + 1, c.date.tm_year + 1900);
    }
    fclose(f1);
}

void RechercherDansClasse(char *nom, char *prenom, char *classe)
{
    char tempnom[20];
    char tempprenom[20];
    strcpy(tempnom, nom);
    strcpy(tempprenom, prenom);
    char nomC[20];
    strcpy(nomC, classe);
    strcat(nomC, ".bin");
    FILE *f1 = fopen(nomC, "rb");

    if (!f1)
    {
        perror("Erreur ouverture CPA.bin");
        return;
    }
    fseek(f1, 0, SEEK_END);
    int nbeleves = ftell(f1) / sizeof(eleve_t);
    rewind(f1);
    eleve_t c;
    for (int i = 0; i < nbeleves; i++)
    {
        fread(&c, sizeof(eleve_t), 1, f1);
        sscanf("%s %s %02d/%02d/%04d\n", c.nom, c.prenom, c.date.tm_mday, c.date.tm_mon + 1, c.date.tm_year + 1900);
        if (strcmp(tempnom, c.nom) == 0)
        {
            if (strcmp(tempprenom, c.prenom) == 0)
            {
                printf("L'eleve %s %s est dans la classe de : %s \n", tempnom, tempprenom, classe);
                fclose(f1);
                return;
            }
        }
    }
    printf("L'eleve %s %s n'est pas dans la classe : %s \n", tempnom, tempprenom, classe);
    fclose(f1);
}