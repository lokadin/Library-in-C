#include "debugmalloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "modfuggvenynemlistas.h"

// Kiirasok
void kiir_konyv(Konyv konyv) {
    printf("Konyv - Cim: %s, szerzo: %s, tema: %s, kiadasev: %d\n", konyv.cim, konyv.szerzo, konyv.tema, konyv.kiadasev);
}

void kiir_olvaso(Olvaso olvaso)
{
    printf("Olvaso - nev: %s\n", olvaso.nev);
}

void kiir_kolcsonzes(Kolcsonzes kolcsonzes)
{
    printf("Kolcsonzes - konyv cime: %s, kolcsonzo neve: %s\n", kolcsonzes.cim, kolcsonzes.olvasonev);
}

void kiir_konyvek(Konyv *konyvek,int konyvek_szama)
{
    for (int i = 0; i < konyvek_szama; i++) {
        kiir_konyv(konyvek[i]);
    }
}
void kiir_olvasok(Olvaso *olvasok,int olvasok_szama)
{
    for (int i = 0; i < olvasok_szama; i++) {
        kiir_olvaso(olvasok[i]);
    }
}
void kiir_kolcsonzesek(Kolcsonzes *kolcsonzesek,int kolcsonzesek_szama)
{
    for (int i = 0; i < kolcsonzesek_szama; i++) {
        kiir_kolcsonzes(kolcsonzesek[i]);
    }
}

Konyv beolvas_konyv() {
    Konyv konyv;

    printf("cim -> ");
    scanf("%s", konyv.cim);

    printf("szerzo -> ");
    scanf("%s", konyv.szerzo);

    printf("tema -> ");
    scanf("%s", konyv.tema);

    printf("kiadasev -> ");
    scanf("%d", &konyv.kiadasev);

    return konyv;
}

Kolcsonzes beolvas_kolcsonzes() {
    Kolcsonzes kolcsonzes;

    printf("konyv cime -> ");
    scanf("%s", kolcsonzes.cim);

    printf("olvaso neve -> ");
    scanf("%s", kolcsonzes.olvasonev);

    return kolcsonzes;
}
Olvaso beolvas_olvaso() {
    Olvaso olvaso;

    printf("olvaso neve -> ");
    scanf("%s", olvaso.nev);

    return olvaso;
}




