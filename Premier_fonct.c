#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//int  est_premier(int n);
int  remplir_tableau(char tab[][4]);
void ecrire_fichier(FILE *p_file, char tab[][4], int k);
int  remplacer_caractere(char tab[][4], int k, char ancien, char nouveau);
void inverser_ordre(char tab[][4], int k);
void garder_multiples_trois(char tab[][4], int *k);
void inverser_caracteres(char tab[][4], int k);
void réécrire_fichier(FILE **p_file, char tab[][4], int k);
void etape_remplacement(FILE *p_file, char tab[][4], int k);
void etape_inverser_ordre(FILE **p_file, char tab[][4], int k);
void etape_multiples_trois(FILE **p_file, char tab[][4], int *k);
void etape_inverser_caracteres(FILE **p_file, char tab[][4], int k);

int remplir_tableau(char tab[][4])
{
    int k = 0, n, i, est_premier;

    for (n = 2; k < 50; n++)
    {
        est_premier = 1;

        if (n < 2)
        {
            est_premier = 0;
        }
        else
        {
            for (i = 2; i * i <= n; i++)
            {
                if (n % i == 0)
                {
                    est_premier = 0;
                    break;
                }
            }
        }

        if (est_premier)
        {
            sprintf(tab[k], "%d", n);
            k = k + 1;
        }
    }
    return k;
}

/*
int est_premier(int n)
{
    int i;
    if (n < 2)
    {
        return 0;
    }
    for (i = 2; i < n / 2; i++)
    {
        if (n % i == 0)
        {
            return 0;
        }
        return 1;
    }
}

int remplir_tableau(char tab[][4])
{
    int k = 0, n;

    sprintf(tab[0], "%d", 2);
    k=1;
    for (n = 3; n <= 5; n += 2)
    {
        sprintf(tab[k], "%d", n);
        k=k+1;
    }
    k=3;
    for (n = 6; k < 50; n++)
    {
        if (est_premier(n))
        {
            sprintf(tab[k], "%d", n);
            k=k+1;
        }  
    return k;
    }
}
*/

void ecrire_fichier(FILE *p_file, char tab[][4], int k)
{
    int l;
    for (l = 0; l < k; l++)
    {
        fprintf(p_file, "%s\n", tab[l]);
    }
}

int remplacer_caractere(char tab[][4], int k, char ancien, char nouveau)
{
    int l, m, compt = 0;
    for (l = 0; l < k; l++)
    {
        for (m = 0; m < 3; m++)
        {
            if (tab[l][m] == ancien) 
            {
                tab[l][m] = nouveau;
                compt++;
            }
        }
    }
    return compt;
}

void inverser_ordre(char tab[][4], int k)
{
    int l;
    char tmp[4];
    for (l = 0; l < k / 2; l++) 
    {
        strcpy(tmp, tab[l]);
        strcpy(tab[l], tab[k - 1 - l]);
        strcpy(tab[k-1-l], tmp);
    }
}

void garder_multiples_trois(char tab[][4], int *k)
{
    int l, nouveau_k = 0;
    char tmp[50][4];
    for (l = 0; l < *k; l += 3)
    {
        strcpy(tmp[nouveau_k++], tab[l]);
    }
    for (l = 0; l < nouveau_k; l++)
    {
        strcpy(tab[l], tmp[l]);
    }
    *k = nouveau_k;
}

void inverser_caracteres(char tab[][4], int k)
{
    int l;
    char t;
    for (l = 0; l < k; l++) 
    {
        int len = strlen(tab[l]);
        if (len == 2) 
        {
            t = tab[l][0]; 
            tab[l][0] = tab[l][1]; 
            tab[l][1] = t;
        } 
        else if (len == 3)
        {
            t = tab[l][0]; 
            tab[l][0] = tab[l][2]; 
            tab[l][2] = t;
        }
    }
}

void réécrire_fichier(FILE **p_file, char tab[][4], int k)
{
    *p_file = freopen("NombresPremiers", "w", *p_file);
    ecrire_fichier(*p_file, tab, k);
}

void etape_remplacement(FILE *p_file, char tab[][4], int k)
{
    char choix, ancien, nouveau;
    int compt;

    printf("Voulez-vous changer un caractère chiffre en autre caractère ? [y/n]\n");
    scanf(" %c", &choix);

    if (choix == 'y' || choix == 'Y') 
    {
        printf("Écrivez le chiffre :\n");
        scanf(" %c", &ancien);
        printf("Écrivez son remplaçant :\n");
        scanf(" %c", &nouveau);int remplir_tableau(char tab[][4])
{
    int k = 0, n, i, est_premier;

    for (n = 2; k < 50; n++)
    {
        est_premier = 1;

        if (n < 2)
        {
            est_premier = 0;
        }
        else
        {
            for (i = 2; i * i <= n; i++)
            {
                if (n % i == 0)
                {
                    est_premier = 0;
                    break;
                }
            }
        }

        if (est_premier)
        {
            sprintf(tab[k], "%d", n);
            k = k + 1;
        }
    }
    return k;
}

        compt = remplacer_caractere(tab, k, ancien, nouveau);
        ecrire_fichier(p_file, tab, k);
        printf("Le nombre de '%c' changés en '%c' est : %d.\n", ancien, nouveau, compt);
    } 
    else 
    {
        ecrire_fichier(p_file, tab, k);
    }
}

void etape_inverser_ordre(FILE **p_file, char tab[][4], int k)
{
    char choix;
    printf("\nVoulez-vous que l'inverse de l'ordre des nombres premiers "
           "devienne le nouveau contenu du fichier ? [y/n]\n");
    scanf(" %c", &choix);

    if (choix == 'y' || choix == 'Y') 
    {
        inverser_ordre(tab, k);
        réécrire_fichier(p_file, tab, k);
    }
}

void etape_multiples_trois(FILE **p_file, char tab[][4], int *k)
{
    char choix;
    printf("\nVoulez-vous que toutes les lignes multiples de 3 "
           "deviennent le nouveau contenu du fichier ? [y/n]\n");
    scanf(" %c", &choix);

    if (choix == 'y' || choix == 'Y') 
    {
        garder_multiples_trois(tab, k);
        réécrire_fichier(p_file, tab, *k);
    }
}

void etape_inverser_caracteres(FILE **p_file, char tab[][4], int k)
{
    char choix;
    printf("\nVoulez-vous que les inverses de caractères dans l'ordre décroissant "
           "deviennent le nouveau contenu du fichier ? [y/n]\n");
    scanf(" %c", &choix);

    if (choix == 'y' || choix == 'Y') {
        inverser_ordre(tab, k);      
        inverser_caracteres(tab, k); 
        réécrire_fichier(p_file, tab, k);
    }
}

int main(void)
{
    FILE  *p_file;
    char   tab[50][4];
    int    k;

    k = remplir_tableau(tab);
 
    p_file = fopen("NombresPremiers", "w");
    printf("\nLe fichier \"NombresPremiers\" sera composé des 50 premiers nombres premiers.\n\n");

    etape_remplacement(p_file, tab, k);
    etape_inverser_ordre(&p_file, tab, k);
    etape_multiples_trois(&p_file, tab, &k);
    etape_inverser_caracteres(&p_file, tab, k);

    fclose(p_file);
    printf("\n");
    return 0;
}
