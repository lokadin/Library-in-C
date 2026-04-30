#ifndef MODFUGGVENYFILEKEZELOS_H
#define MODFUGGVENYFILEKEZELOS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "modfuggvenynemlistas.h"
char* olvaso2str(Olvaso olvaso);


char* kolcsonzes2str(Kolcsonzes kolcsonzes);

Konyv* olvas_konyvek(int *n);

Olvaso* olvas_olvasok(int *n);

Kolcsonzes* olvas_kolcsonzesek(int *n);

int letezik_olvaso(char * olvasonev);

int letezik_konyv(char * cim);


void hozzaad_konyv(Konyv konyv);

void hozzaad_olvaso(Olvaso olvaso);

void hozzaad_kolcsonzes(Kolcsonzes kolcsonzes);

// FILE muveletek - iras - w flaggel - folulcsapja a meglevo filet
void ir_konyvek(Konyv *konyvek, int n);

void ir_olvasok(Olvaso *olvasok, int n);

void ir_kolcsonzesek(Kolcsonzes *kolcsonzesek, int n);

void torol_konyv(char *cim);

void torol_kolcsonzes(char *cim);

void modosit_konyv(Konyv konyv);

Konyv* keres_konyv_cim(char *cim);

Kolcsonzes* ki_van_adva(char *cim);

Konyv* olvasonal_levo_konyvek(char *nev, int *n);
#endif
