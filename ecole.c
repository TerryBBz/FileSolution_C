#include "ecole.h"

void AfficherEcole(const ecole_t *ecole)
{
    printf("L'ecole s'appelle :  %s\n", ecole->nom);
    printf("Le nombre de classe est :  %d\n", ecole->nbClasses);
    for (int i = 0; i < ecole->nbClasses; i++)
    {
        printf("\nClasse numéro : %d\n", i + 1);
        AfficherClasse(&ecole->tabClasses[i]);
        printf("\n--------------------------\n");
    }
}

void SaisirEcole(ecole_t *ecole)
{
    printf("Saisir le nom de l'école : ");
    scanf("%s", ecole->nom);
    printf("Saisir le nombre de classe :");
    scanf("%d", &ecole->nbClasses);
    for (int i = 0; i < ecole->nbClasses; i++)
    {
        printf("\nClasse numéro : %d :\n", i + 1);
        SaisirClasse(&ecole->tabClasses[i]);
        printf("\n--------------------------\n");
    }
}
void RepartitionNiveau()
{
    system("rm *.bin");

    FILE *fichierEcole;
    fichierEcole = fopen("ListeEnfants.csv", "r");
    if (!fichierEcole)
    {
        perror("/!!!!/ fichierEcole pas ouvert");
        exit(EXIT_FAILURE);
    }
    char temp[50000];
    while (fgets(temp, sizeof(temp), fichierEcole))
    {
        eleve_t courant;
        int annee = 0, jour = 0, mois = 0;

        sscanf(temp, " %s ; %s ; %d/%d/%d ;", courant.nom, courant.prenom, &jour, &mois, &annee);
        courant.date.tm_mday = jour;
        courant.date.tm_mon = mois - 1;
        courant.date.tm_year = annee - 1900;
        char niv[5];
        DeterminerNiveau(annee, niv);
        char nomFichierbin[32]; // nom du fichier .bin
        strcpy(nomFichierbin, niv);
        strcat(nomFichierbin, ".bin");

        FILE *Fptrniv = fopen(nomFichierbin, "ab");
        if (!nomFichierbin)
        {
            perror("/!!!!/ nomFichierbin pas ouvert");
            exit(EXIT_FAILURE);
        }

        fwrite(&courant, sizeof(eleve_t), 1, Fptrniv);
        fclose(Fptrniv);
    }

    fclose(fichierEcole);
}

void Update()
{
    RepartitionNiveau();
    RepartitionClasse("CP");
    RepartitionClasse("CE1");
    RepartitionClasse("CE2");
    RepartitionClasse("CM1");
    RepartitionClasse("CM2");
}

void AfficherEcoleBIN()
{
    char niveaux[5][5] = {"CP", "CE1", "CE2", "CM1", "CM2"};
    for (int i = 0; i < 5; i++)
    {
        for (char lettre = 'A'; lettre < 'E'; lettre++)
        {
            char classe[16];
            sprintf(classe, "%s%c.bin", niveaux[i], lettre);
            FILE *fic = fopen(classe, "rb");
            if (!fic)
                continue;
            printf("La classe de %s%c :\n", niveaux[i], lettre);
            char classenumero[16];
            sprintf(classenumero, "%s%c", niveaux[i], lettre);
            Aff(classenumero);
            printf("\n\n");
            fclose(fic);
        }
    }
}

void afficherMenu()
{
    char nom[10];
    char prenom[10];
    char NomClasse[10];

    printf("\t\t\t---------------------------------------------\n");
    printf("\t\t\t\t\tGestion Ecole \n");
    printf("\t\t\t\t\tby FILE Solution \n");
    printf("\t\t\t---------------------------------------------\n\n");
    printf("\t\t\t1. Afficher une classe\n");
    printf("\t\t\t2. Afficher les informations sur un élève\n");
    printf("\t\t\t3. Inscrire un eleve\n");
    printf("\t\t\t4. Supprimer un eleve\n");
    printf("\t\t\t5. Modifier les informations d'un élève\n");
    printf("\t\t\t6. Savoir si un élève est inscrit\n");
    printf("\t\t\t7. Rechercher si un élève appartient à une classe\n");
    printf("\t\t\t8. Créer un Backup\n");
    printf("\t\t\t0.  Quitter\n\n\n");

    int choix;
    do
    {
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
            printf("Vous avez choisi d'afficher une classe\n");
            printf("Saisir la classe a afficher\n");
            scanf("%s", NomClasse);
            Aff(NomClasse);
            printf("0. Quitter\t\t 9.Retourner au Menu\n");
            break;
        case 2:
            printf("Vous avez choisi d'afficher les informations sur un élève\n");

            printf("Saisir le nom de l'eleve\n");
            scanf("%s", nom);
            printf("Saisir le prenom de l'eleve\n");
            scanf("%s", prenom);
            RechercheGlobalEleve(nom, prenom);
            printf("0. Quitter\t\t 9.Retourner au Menu\n");
            break;
        case 3:
            printf("Vous avez choisi de saisir un élève et l'affecter à une classe\n");
            AjouterEleve();
            Update();
            printf("0. Quitter\t\t 9.Retourner au Menu\n");
            break;
        case 4:
            printf("Vous avez choisi de supprimer un élève\n");
            printf("Saisir le nom de l'eleve\n");
            scanf("%s", nom);
            printf("Saisir le prenom de l'eleve\n");
            scanf("%s", prenom);
            Supprimer(nom, prenom);
            Update();
            printf("0. Quitter\t\t 9.Retourner au Menu\n");
            break;
        case 5:
            printf("Vous avez choisi de modifier les informations d'un élève\n");
            ModifierEleveListe();
            Update();
            printf("0. Quitter\t\t 9.Retourner au Menu\n");
            break;
        case 6:
            printf("Vous avez choisi de savoir si un élève est inscrit\n");
            printf("Saisir le nom de l'eleve\n");
            scanf("%s", nom);
            printf("Saisir le prenom de l'eleve\n");
            scanf("%s", prenom);
            if (Rechercher(nom, prenom) != -1)
                printf("L'éleve est inscrit\n");
            else
                printf("L'éleve n'est pas inscrit\n");
            printf("0. Quitter\t\t 9.Retourner au Menu\n");
            break;
        case 7:
            printf("Vous avez choisi de rechercher si un élève appartient à une classe\n");
            printf("Saisir le nom de l'eleve\n");
            scanf("%s", nom);
            printf("Saisir le prenom de l'eleve\n");
            scanf("%s", prenom);
            printf("Saisir la classe\n");
            scanf("%s", NomClasse);
            RechercherDansClasse(nom, prenom, NomClasse);
            printf("0. Quitter\t\t 9.Retourner au Menu\n");
            break;
        case 8:
            BackUpEcole();
            printf("Sauvegarde reussie\n");
            printf("0. Quitter\t\t 9.Retourner au Menu\n");
            break;
        case 9:
            system("clear");
            afficherMenu();
            break;
        case 0:
            printf("Au revoir\n");
            break;
        default:
            printf("Choix invalide. Veuillez réessayer.\n");
            break;
        }
    } while (choix != 10);
    return;
}

void BackUpEcole()
{
    eleve_t amodifier;
    FILE *fichierEcole;
    char chaineasave[50];
    char datedujour[50];
    printf("Saisir le nom du fichier a backup:\n");
    scanf("%s", chaineasave);
    printf("Saisir la date du jour xx_xx_xxxx:\n");
    scanf("%s", datedujour);
    char chainebackup[50];
    strcpy(chainebackup, "backup.");
    strcat(chainebackup, chaineasave);
    strcat(chainebackup, datedujour);
    strcat(chainebackup, ".csv");
    strcat(chaineasave, ".csv");

    fichierEcole = fopen(chaineasave, "r");
    if (!fichierEcole)
    {
        perror("/!!!!/ fichier Ecole pas ouvert");
        exit(EXIT_FAILURE);
    }

    FILE *nvfichierecole;
    nvfichierecole = fopen(chainebackup, "w");
    if (!nvfichierecole)
    {
        perror("// fichier Ecole pas ouvert");
        exit(EXIT_FAILURE);
    }
    char temp[50000];

    eleve_t courant;
    while (fgets(temp, sizeof(temp), fichierEcole))
    {
        fprintf(nvfichierecole, temp);
    }
    fclose(nvfichierecole);

    fclose(fichierEcole);
}