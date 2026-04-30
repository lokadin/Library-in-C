#include "debugmalloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "modfuggvenyfilekezelos.h"
#include "modfuggvenynemlistas.h"
char* olvaso2str(Olvaso olvaso)
{
    char* str = malloc(150 * sizeof(char));
    sprintf(str, "%s", olvaso.nev);
    return str;
}

char* kolcsonzes2str(Kolcsonzes kolcsonzes)
{
    char* str = malloc(150 * sizeof(char));
    sprintf(str, "%s_%s", kolcsonzes.cim, kolcsonzes.olvasonev);
    return str;
}
char* konyv2str(Konyv konyv)
{
    char* str = malloc(150 * sizeof(char));
    sprintf(str, "%s_%s_%s_%d", konyv.szerzo, konyv.cim,konyv.tema,konyv.kiadasev);
    return str;
}

// FILE muveletek - olvasas
// n kimeneti parameter - kiolvasott konyvek szama
Konyv* olvas_konyvek(int *n) {
    Konyv* konyvek = malloc(0); // [], [konyv], [konyv1, konyv2]
    int konyvek_szama = 0;

    FILE* konyv_file = fopen("konyvek.txt", "r");
    if (konyv_file == NULL) {
        printf("konyv file nem talalhato");
        exit(1);
    }

    char sor[150];
    // newline-okig olvasunk
    while (fscanf(konyv_file, "%[^\n] ", sor) != EOF) {
        Konyv ujkonyv;

        char delim[] = "_";

        char *p = strtok(sor, delim);

        strcpy(ujkonyv.szerzo, p);
        p = strtok(NULL, delim);

        strcpy(ujkonyv.cim, p);
        p = strtok(NULL, delim);

        strcpy(ujkonyv.tema, p);
        p = strtok(NULL, delim);

        ujkonyv.kiadasev = atoi(p);
        p = strtok(NULL, delim);

        konyvek = (Konyv *)realloc(konyvek, (konyvek_szama + 1) * sizeof(Konyv));
        konyvek[konyvek_szama] = ujkonyv;
        konyvek_szama++;
    }

    fclose(konyv_file);

    *n = konyvek_szama;
    return konyvek;
}

//olvasok beolvasasa
Olvaso* olvas_olvasok(int *n)
{
    Olvaso *olvasok = malloc(0);
       int olvasok_szama = 0;

    FILE* olvaso_file = fopen("olvasok.txt", "r");
    if (olvaso_file == NULL) {
        printf("konyv file nem talalhato");
        exit(1);
    }

    char sor[150];
    // newline-okig olvasunk
    while (fscanf(olvaso_file, "%[^\n] ", sor) != EOF) {
        Olvaso ujolvaso;

        char delim[] = "_";

        char *p = strtok(sor, delim);

        strcpy(ujolvaso.nev, p);
        p = strtok(NULL, delim);

        olvasok = (Olvaso *)realloc(olvasok, (olvasok_szama + 1) * sizeof(Olvaso));
        olvasok[olvasok_szama] = ujolvaso;
        olvasok_szama++;
    }

    fclose(olvaso_file);

    *n = olvasok_szama;
    return olvasok;
}
//kolcsonzesek beolvasa
Kolcsonzes* olvas_kolcsonzesek(int *n)
 {
    Kolcsonzes* kolcsonzesek = malloc(0);
    int kolcsonzesek_szama = 0;

    FILE* kolcsonzes_file = fopen("kolcsonzes.txt", "r");
    if (kolcsonzes_file == NULL) {
        printf("kolcsonzes file nem talalhato");
        exit(1);
    }

    char sor[150];
    // newline-okig olvasunk
    while (fscanf(kolcsonzes_file, "%[^\n] ", sor) != EOF) {
        Kolcsonzes ujkolcsonzes;

        char delim[] = "_";

        char *p = strtok(sor, delim);

        strcpy(ujkolcsonzes.cim, p);
        p = strtok(NULL, delim);

        strcpy(ujkolcsonzes.olvasonev, p);
        p = strtok(NULL, delim);

        kolcsonzesek = (Kolcsonzes *)realloc(kolcsonzesek, (kolcsonzesek_szama + 1) * sizeof(Kolcsonzes));
        kolcsonzesek[kolcsonzesek_szama] = ujkolcsonzes;
        kolcsonzesek_szama++;
    }

    fclose(kolcsonzes_file);

    *n = kolcsonzesek_szama;
    return kolcsonzesek;

}

// megnezi, hogy van-e olvaso
int letezik_olvaso(char * olvasonev) {
    int olvasok_szama;
    Olvaso *olvasok = olvas_olvasok(&olvasok_szama);

    kiir_olvasok(olvasok, olvasok_szama);

    for (int i = 0; i < olvasok_szama; i++) {
        printf("%s_%s", olvasok[i].nev, olvasonev);
        if (strcmp(olvasok[i].nev, olvasonev) == 0) {
            free(olvasok);
            return 1; // true
        }
    }

    free(olvasok);
    return 0;
}

int letezik_konyv(char *cim) {

    int konyvek_szama;
    Konyv *konyvek = olvas_konyvek(&konyvek_szama);
    //int j=0;
    //kiir_konyvek(konyvek, konyvek_szama);

    for (int i = 0; i < konyvek_szama; i++) {
       // printf("%s %s %s %d ", konyvek[i].szerzo, konyvek[i].cim, konyvek[i].tema,konyvek[i].kiadasev);
        if (strcmp(konyvek[i].cim, cim) == 0) {
            free(konyvek);
            //j=1; // true
            return 1;
        }
    }



    free(konyvek);
     return 0;
}

int letezik_kolcsonzes(char * knev) {
    int kolcsonzesek_szama;
   Kolcsonzes *kolcsonzesek = olvas_kolcsonzesek(&kolcsonzesek_szama);

    kiir_kolcsonzesek(kolcsonzesek, kolcsonzesek_szama);

    for (int i = 0; i < kolcsonzesek_szama; i++) {
        printf("%s_%s", kolcsonzesek[i].cim, knev);
        if (strcmp(kolcsonzesek[i].cim, knev) == 0) {
            free(kolcsonzesek);
            return 1; // true
        }
    }

    free(kolcsonzesek);
    return 0;
}

// FILE muveletek - iras - a flaggel - hozzacsatol (append)
void hozzaad_konyv(Konyv konyv)
{
    FILE* konyv_file = fopen("konyvek.txt", "a");
    if (konyv_file == NULL) {
        printf("konyv file nem talalhato");
        exit(1);
    }

    char* konyv_str = konyv2str(konyv);
    fprintf(konyv_file,"%s\n",konyv_str);
    free(konyv_str);

    fclose(konyv_file);

}

void hozzaad_olvaso(Olvaso olvaso)
{
    FILE* olvaso_file=fopen("olvasok.txt","a");
    if (olvaso_file == NULL) {
        printf("olvasok file nem talalhato");
        exit(1);
    }

    char* olvaso_str = olvaso2str(olvaso);
    fprintf(olvaso_file,"%s\n",olvaso_str);
    free(olvaso_str);

    fclose(olvaso_file);
}

void hozzaad_kolcsonzes(Kolcsonzes kolcsonzes)
{
    FILE* kolcsonzes_file=fopen("kolcsonzes.txt","a");
    if (kolcsonzes_file == NULL) {
        printf("kolcsonzes file nem talalhato");
        exit(1);
    }

    char * kolcsonzes_str = kolcsonzes2str(kolcsonzes);
    fprintf(kolcsonzes_file,"%s\n",kolcsonzes_str);
    free(kolcsonzes_str);

    fclose(kolcsonzes_file);

}

// FILE muveletek - iras - w flaggel - folulcsapja a meglevo filet
void ir_konyvek(Konyv *konyvek, int n)
{
    FILE* iraskonyvek=fopen("konyvek.txt", "w");
    if (iraskonyvek == NULL) {
        printf("konyv file nem talalhato");
        exit(1);
    }
    //int n; Konyvek *konyvek=olvas_konyvek(&n);
    for(int i=0;i<n;i++)
    {
        char * konyv_str = konyv2str(konyvek[i]);
        fprintf(iraskonyvek,"%s\n",konyv_str);
        free(konyv_str);
    }
    fclose(iraskonyvek);
}

void ir_olvasok(Olvaso *olvasok, int n)
{
    FILE* iras_olvasok=fopen("olvasok.txt", "w");
    if (iras_olvasok == NULL) {
        printf("olvasok file nem talalhato");
        exit(1);
    }

    for(int i=0; i<n; i++)
    {
        char * olvaso_str = olvaso2str(olvasok[i]);
        fprintf(iras_olvasok,"%s\n",olvaso_str);
        free(olvaso_str);
    }
    fclose(iras_olvasok);
}

void ir_kolcsonzesek(Kolcsonzes *kolcsonzesek, int n)
{
    FILE* iras_kolcsonzes=fopen("kolcsonzes.txt", "w");
    if (iras_kolcsonzes == NULL) {
        printf("kolcsonzes file nem talalhato");
        exit(1);
    }

    for(int i=0; i<n; i++)
    {
        char* kolcsonzes_str = kolcsonzes2str(kolcsonzesek[i]);
        fprintf(iras_kolcsonzes,"%s\n",kolcsonzes_str);
        free(kolcsonzes_str);
    }
    fclose(iras_kolcsonzes);
}

// -olvas_k, torol,visszairja
void torol_konyv(char *cim) {
    int konyvek_szama;
    Konyv *konyvek_fileban = olvas_konyvek(&konyvek_szama);

    int cim_letezik = 0;

    for (int i=0; i<konyvek_szama; i++) {
        // ha egyenlo a parameterben kapott cimmel
        if (strcmp(konyvek_fileban[i].cim, cim) == 0) {
            cim_letezik = 1;
            konyvek_fileban[i] = konyvek_fileban[konyvek_szama - 1];
            break;
        }
    }

    if (cim_letezik) {
        ir_konyvek(konyvek_fileban, konyvek_szama - 1);
    }

    free(konyvek_fileban);
}


void torol_olvaso(char *neve) {
    int olvasok_szama;
   Olvaso *olv_fileban = olvas_olvasok(&olvasok_szama);

    int olvasok_letezik = 0;

    for (int i=0; i<olvasok_szama; i++) {
        // ha egyenlo a parameterben kapott cimmel
        if (strcmp(olv_fileban[i].nev, neve) == 0) {
            olvasok_letezik = 1;
           olv_fileban[i] = olv_fileban[olvasok_szama - 1];
            break;
        }
    }

    if (olvasok_letezik) {
        ir_olvasok(olv_fileban, olvasok_szama - 1);
    }

    free(olv_fileban);
}

// polcra valo visszarakas
// kiolvassa az osszes kolcsonzest, kitorlik amelyiknek ugyanez a cime, visszairja fileba utana a tombot
void torol_kolcsonzes(char *cim) {
    int kolcsonzesek_szama;
    Kolcsonzes *kolcsonzesek_fileban = olvas_kolcsonzesek(&kolcsonzesek_szama);

    kiir_kolcsonzesek(kolcsonzesek_fileban, kolcsonzesek_szama);

    int cim_letezik = 0;

    for (int i=0; i<kolcsonzesek_szama; i++) {
        printf("kolcs.cim = %s,  param cim = %s\n", kolcsonzesek_fileban[i].cim, cim);
        // ha egyenlo a parameterben kapott cimmel
        if (strcmp(kolcsonzesek_fileban[i].cim, cim) == 0) {
            cim_letezik = 1;
            kolcsonzesek_fileban[i] = kolcsonzesek_fileban[kolcsonzesek_szama - 1];
            break;
        }
    }

    if (cim_letezik) {
        ir_kolcsonzesek(kolcsonzesek_fileban, kolcsonzesek_szama - 1);
    }

    free(kolcsonzesek_fileban);
}


// -lecsekkolja van e ilyen cimu konyv,
// -meghivja az olvas_k, modosit(), visszairjuk
void modosit_konyv(Konyv konyv)
{
    int konyvek_szama;
    Konyv *konyvek_fileban = olvas_konyvek(&konyvek_szama);

    int cim_letezik = 0;

    for (int i=0; i<konyvek_szama; i++) {
        // ha egyenlo a parameterben kapott cimmel
        if (strcmp(konyvek_fileban[i].cim, konyv.cim) == 0) {
            cim_letezik = 1;
            konyvek_fileban[i] = konyv;
            break;
        }
    }

    if (cim_letezik) {
        ir_konyvek(konyvek_fileban, konyvek_szama);
    }

    free(konyvek_fileban);
}

// olvas_l, for... if(pontoscim)...
Konyv* keres_konyv_cim(char *cim) {
    int konyvek_szama;
    Konyv *konyvek_fileban = olvas_konyvek(&konyvek_szama);

    Konyv *keresett_konyv = NULL;

    for (int i=0; i<konyvek_szama; i++) {
        // ha egyenlo a parameterben kapott cimmel
        if (strcmp(konyvek_fileban[i].cim, cim) == 0) {
            keresett_konyv = malloc(sizeof(Konyv));
            *keresett_konyv = konyvek_fileban[i];
            break;
        }
    }

    free(konyvek_fileban);
    return keresett_konyv;
}

Konyv* keres_konyv_szerzo(char *szerzo) {
    int konyvek_szama;
    Konyv *konyvek_fileban = olvas_konyvek(&konyvek_szama);

    Konyv *keresett_konyv = NULL;

    for (int i=0; i<konyvek_szama; i++) {
        // ha egyenlo a parameterben kapott cimmel
        if (strcmp(konyvek_fileban[i].szerzo,szerzo) == 0) {
            keresett_konyv = malloc(sizeof(Konyv));
            *keresett_konyv = konyvek_fileban[i];
            break;
        }
    }

    free(konyvek_fileban);
    return keresett_konyv;
}
// ha nincs kiadva akkor NULL-t terit. Hivo feladata leellenorizni
Kolcsonzes* ki_van_adva(char *cim) {
    int kolcsonzesek_szama;
    Kolcsonzes *kolcsonzesek_fileban = olvas_kolcsonzesek(&kolcsonzesek_szama);

    Kolcsonzes *keresett_kolcsonzes = NULL;

    for (int i=0; i<kolcsonzesek_szama; i++) {
        // ha egyenlo a parameterben kapott cimmel
        if (strcmp(kolcsonzesek_fileban[i].cim, cim) == 0) {
            keresett_kolcsonzes = malloc(sizeof(Kolcsonzes));
            *keresett_kolcsonzes = kolcsonzesek_fileban[i];
            break;
        }
    }

    free(kolcsonzesek_fileban);

    return keresett_kolcsonzes;
}

// ures tombot terit ha egy sincs az olvasonal
Konyv* olvasonal_levo_konyvek(char *nev, int *n) {
    int kolcsonzesek_szama;
    Kolcsonzes *kolcsonzesek_fileban = olvas_kolcsonzesek(&kolcsonzesek_szama);

    int olvasonal_levo_konyvek_szama = 0;
    Konyv *konyvek = malloc(0);

    for (int i=0; i<kolcsonzesek_szama; i++) {
        // ha egyenlo a parameterben kapott nevvel
        if (strcmp(kolcsonzesek_fileban[i].olvasonev, nev) == 0) {
            Konyv *konyv = keres_konyv_cim(kolcsonzesek_fileban[i].cim);
            if (konyv) {
                konyvek = (Konyv *)realloc(konyvek, (olvasonal_levo_konyvek_szama + 1) * sizeof(Konyv));
                konyvek[olvasonal_levo_konyvek_szama] = *konyv;
                olvasonal_levo_konyvek_szama++;
            }
            free(konyv);
        }
    }

    free(kolcsonzesek_fileban);

    *n = olvasonal_levo_konyvek_szama;
    return konyvek;
}
