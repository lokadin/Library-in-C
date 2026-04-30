#ifndef MODFUGGVENYNEMLISTAS_H
#define MODFUGGVENYNEMLISTAS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Konyv {char szerzo[40]; char cim[40]; char tema[40]; int kiadasev; } Konyv;
typedef struct Olvaso {char nev[30]; } Olvaso;
typedef struct Kolcsonzes{char cim[100]; char olvasonev[100];} Kolcsonzes;

void kiir_konyv(Konyv konyv);
void kiir_olvaso(Olvaso olvaso);
void kiir_kolcsonzes(Kolcsonzes kolcsonzes);
void kiir_konyvek(Konyv *konyvek,int konyvek_szama);

void kiir_olvasok(Olvaso *olvasok,int olvasok_szama);

void kiir_kolcsonzesek(Kolcsonzes *kolcsonzesek,int kolcsonzesek_szama);

Konyv beolvas_konyv();

Kolcsonzes beolvas_kolcsonzes();
#endif
