/*
 * TP : Système de Gestion de Consommation Énergétique
 * Bibliothèques : stdio, stdlib, string, time, ctype
 *
 * Compilation : gcc -Wall -Wextra -o gestion gestion_consommation.c
 * Exécution   : ./gestion
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

/* ---------- Structure de données ---------- */
typedef struct {
    char  nom_complet[50];
    char  ville[30];
    float consommation_kwh;
    char  date_enregistrement[25];
} Client;

/* ---------- Fonctions utilitaires ---------- */

/* Vide le reste du buffer d'entrée jusqu'au '\n' */
static void vider_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* Lit une chaîne avec fgets, enlève le '\n' et sécurise le buffer */
static void lire_chaine(const char *invite, char *dest, size_t taille)
{
    printf("%s", invite);
    if (fgets(dest, (int)taille, stdin) == NULL) {
        dest[0] = '\0';
        return;
    }
    size_t len = strcspn(dest, "\n");
    if (dest[len] == '\n') {
        dest[len] = '\0';      /* ligne complète : on enlève le \n */
    } else {
        vider_buffer();        /* saisie trop longue : on jette le reste */
    }
}

/* Lit un entier positif (> 0), redemande tant que la saisie est invalide */
static int lire_entier_positif(const char *invite)
{
    char ligne[64];
    int valeur;
    while (1) {
        lire_chaine(invite, ligne, sizeof(ligne));
        if (sscanf(ligne, "%d", &valeur) == 1 && valeur > 0) {
            return valeur;
        }
        printf("  -> Valeur invalide, entrez un entier strictement positif.\n");
    }
}

/* Lit un float >= 0, redemande tant que la saisie est invalide */
static float lire_float_positif(const char *invite)
{
    char ligne[64];
    float valeur;
    while (1) {
        lire_chaine(invite, ligne, sizeof(ligne));
        if (sscanf(ligne, "%f", &valeur) == 1 && valeur >= 0.0f) {
            return valeur;
        }
        printf("  -> Valeur invalide, entrez un nombre positif (ex: 245.5).\n");
    }
}

/* <ctype.h> : met la première lettre en majuscule */
static void formater_nom(char *nom)
{
    if (nom[0] != '\0') {
        nom[0] = (char)toupper((unsigned char)nom[0]);
    }
}

/* <time.h> : écrit la date/heure actuelles dans dest */
static void horodater(char *dest, size_t taille)
{
    time_t maintenant = time(NULL);
    struct tm *info = localtime(&maintenant);

    if (info == NULL ||
        strftime(dest, taille, "%d/%m/%Y %H:%M:%S", info) == 0) {
        strncpy(dest, "Date inconnue", taille - 1);
        dest[taille - 1] = '\0';
    }
}

/* ---------- Affichage du bilan ---------- */
static void afficher_bilan(const Client *clients, int n)
{
    float total = 0.0f;

    printf("\n==================== BILAN DE CONSOMMATION ====================\n");
    printf("%-4s | %-25s | %-15s | %12s | %-19s\n",
           "N°", "Nom complet", "Ville", "Conso (kWh)", "Date");
    printf("-----+---------------------------+-----------------+--------------+--------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-4d | %-25s | %-15s | %12.2f | %-19s\n",
               i + 1,
               clients[i].nom_complet,
               clients[i].ville,
               clients[i].consommation_kwh,
               clients[i].date_enregistrement);
        total += clients[i].consommation_kwh;
    }

    printf("-----+---------------------------+-----------------+--------------+--------------------\n");
    printf("Total : %.2f kWh | Moyenne : %.2f kWh\n", total, total / n);
}

/* ---------- Programme principal ---------- */
int main(void)
{
    /* 1. Saisie de la dimension */
    int n = lire_entier_positif("Nombre de clients a enregistrer : ");

    /* 2. Allocation dynamique + vérification */
    Client *clients = (Client *)malloc((size_t)n * sizeof(Client));
    if (clients == NULL) {
        fprintf(stderr, "Erreur : allocation memoire echouee.\n");
        return EXIT_FAILURE;
    }

    /* 3. Saisie des informations */
    for (int i = 0; i < n; i++) {
        printf("\n--- Client %d/%d ---\n", i + 1, n);

        lire_chaine("Nom complet : ", clients[i].nom_complet,
                    sizeof(clients[i].nom_complet));
        formater_nom(clients[i].nom_complet);          /* ctype.h */

        lire_chaine("Ville       : ", clients[i].ville,
                    sizeof(clients[i].ville));

        clients[i].consommation_kwh =
            lire_float_positif("Consommation (kWh) : ");

        horodater(clients[i].date_enregistrement,      /* time.h */
                  sizeof(clients[i].date_enregistrement));
    }

    /* 4. Affichage du bilan */
    afficher_bilan(clients, n);

    /* 5. Nettoyage de la mémoire */
    free(clients);
    clients = NULL;

    return EXIT_SUCCESS;
}