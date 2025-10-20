#include "eleve.h"

void AfficherEleve(const eleve_t *eleve) // Terry
{
    printf("%s %s ", eleve->nom, eleve->prenom);
    AfficherDate(&eleve->date);
}

void SaisirEleve(eleve_t *eleve) // Terry
{
    printf("Saisir nom eleve\n");
    scanf("%s", eleve->nom);
    printf("Saisir prenom eleve\n");
    scanf("%s", eleve->prenom);
    SaisirDate(&eleve->date);
}

void ModifierEleve(eleve_t *eleve) // Terry
{
    printf("Modifier nom eleve\n");
    scanf("%s", eleve->nom);
    printf("Modifier prenom eleve\n");
    scanf("%s", eleve->prenom);
    SaisirDate(&eleve->date);
}
void DeterminerNiveau(int annee, char *niveau)
{
    switch (annee)
    {
    case 2019:
        strcpy(niveau, "CP");
        break;

    case 2018:
        strcpy(niveau, "CE1");
        break;

    case 2017:
        strcpy(niveau, "CE2");
        break;

    case 2016:
        strcpy(niveau, "CM1");
        break;

    case 2015:
        strcpy(niveau, "CM2");
        break;

    default:
        // strcpy(niveau, "!!!!!!!!!!!!!!!!!Erreur!!!!!!!!!!!!!!!\n");
        break;
    }
}

int Rechercher(char *nom, char *prenom)
{
    FILE *fichierEcole;
    fichierEcole = fopen("ListeEnfants.csv", "r");
    if (!fichierEcole)
    {
        perror("/!!!!/ fichier Ecole pas ouvert");
        exit(EXIT_FAILURE);
    }
    char temp[50000];
    int i = 0;
    while (fgets(temp, sizeof(temp), fichierEcole))
    {
        eleve_t courant;
        int annee = 0, jour = 0, mois = 0;

        sscanf(temp, " %s ; %s ; %d/%d/%d ;", courant.nom, courant.prenom, &jour, &mois, &annee);
        if (strcmp(courant.nom, nom) == 0 && strcmp(courant.prenom, prenom) == 0)
        {
            return (i);
        }
        i++;
    }
    fclose(fichierEcole);
    return (-1);
}
void ModifierEleveListe()
{
    eleve_t amodifier;
    FILE *fichierEcole;
    fichierEcole = fopen("ListeEnfants.csv", "r");
    if (!fichierEcole)
    {
        perror("/!!!!/ fichier Ecole pas ouvert");
        exit(EXIT_FAILURE);
    }
    SaisirEleve(&amodifier);
    int ligne = Rechercher(amodifier.nom, amodifier.prenom);
    if (ligne == -1)
    {
        printf("Eleve non present pour modification\n");
        return;
    }
    printf("Modification informations: \n");
    eleve_t elevemodif;
    SaisirEleve(&elevemodif);
    FILE *nvfichierecole;
    nvfichierecole = fopen("Liste.csv", "w");
    if (!nvfichierecole)
    {
        perror("// fichier Ecole pas ouvert");
        exit(EXIT_FAILURE);
    }
    char temp[50000];
    int i = 0;
    eleve_t courant;
    while (fgets(temp, sizeof(temp), fichierEcole))
    {
        if (i == ligne)
        {
            fprintf(nvfichierecole, "%s ; %s ; %d/%d/%d ;\n", elevemodif.nom, elevemodif.prenom,
                    elevemodif.date.tm_mday, elevemodif.date.tm_mon, elevemodif.date.tm_year);
            i++;
        }
        else
            fprintf(nvfichierecole, temp);

        i++;
    }
    fclose(nvfichierecole);

    fclose(fichierEcole);

    // Remplacement du fichier d'origine
    remove("ListeEnfants.csv");
    rename("Liste.csv", "ListeEnfants.csv");
}

void AjouterEleve()
{

    eleve_t nouveau;
    SaisirEleve(&nouveau);
    int ligne = Rechercher(nouveau.nom, nouveau.prenom);
    if (ligne != -1)
    {
        printf("L'éléve  %s %s est déjà inscrit\n", nouveau.nom, nouveau.prenom);
        return;
    }
    FILE *fichierEcole;
    fichierEcole = fopen("ListeEnfants.csv", "a");
    if (!fichierEcole)
    {
        perror("Erreur d'ouverture du fichier");
        exit(EXIT_FAILURE);
    }
    fprintf(fichierEcole, "%s ; %s ; %02d/%02d/%02d ;\n", nouveau.nom, nouveau.prenom, nouveau.date.tm_mday, nouveau.date.tm_mon, nouveau.date.tm_year);
    fclose(fichierEcole);
    printf("L'éléve a bien été ajouté\n");
}
void Supprimer(char *nom, char *prenom)
{
    char tempNom[50];
    char tempPrenom[50];
    char tempDate[50];

    char buff[50];
    char *token;

    // Ouverture des fichiers (un en lecture, un en ecriture)
    FILE *fichierEcole = fopen("ListeEnfants.csv", "r");
    FILE *fichierTemp = fopen("temp.csv", "w");

    // Gestion des erreurs d'ouverture des fichiers
    if (fichierEcole == NULL)
    {
        perror("Erreur d'ouverture en lecture de la liste d'enfants : ");
        exit(EXIT_FAILURE);
    }
    if (fichierTemp == NULL)
    {
        perror("Erreur d'ouverture en ecriture du fichier de travail : ");
        exit(EXIT_FAILURE);
    }

    int numLigne = 0;
    int numLigneASupprimer = Rechercher(nom, prenom);

    if (numLigneASupprimer == -1)
    {
        printf("Eleve non present pour suppression\n");

        // Nettoyage, puis on sort de la fonction
        fclose(fichierEcole);
        fclose(fichierTemp);
        remove("temp.csv");
        return;
    }

    // Boucle sur le fichier ecole
    while (fgets(buff, sizeof(buff), fichierEcole))
    {
        // Lecture des données de l'élève

        token = strtok(buff, ";");
        strcpy(tempNom, token);

        token = strtok(NULL, ";");
        strcpy(tempPrenom, token);

        token = strtok(NULL, ";");
        strcpy(tempDate, token);

        // Si l'élève n'est pas celui à effacer, on le garde
        if (numLigne != numLigneASupprimer)
        {
            fprintf(fichierTemp, "%s;%s;%s;\n", tempNom, tempPrenom, tempDate);
        }
        // Incrémentation du numéro de ligne
        numLigne++;
    }

    // Fermeture des fichiers
    fclose(fichierEcole);
    fclose(fichierTemp);

    // Remplacement du fichier d'origine
    remove("ListeEnfants.csv");
    rename("temp.csv", "ListeEnfants.csv");
}

void RechercheGlobalEleve(char *nom, char *prenom)
{
    FILE *fichierEcole;
    fichierEcole = fopen("ListeEnfants.csv", "r");
    char eleve[500];
    int j = Rechercher(nom, prenom);

    if (j == -1)
    {
        printf("Eleve non trouvé\n");
    }
    else
    {
        for (int i = 0; i <= j; i++)
        {
            fgets(eleve, sizeof(eleve), fichierEcole);
        }
        printf("%s", eleve);
    }
}