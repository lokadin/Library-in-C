#include "debugmalloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "modfuggvenyfilekezelos.h"
#include "modfuggvenynemlistas.h"
int main()
{
    int mod;

    while(1==1)
    {
        printf("Commands: \n");
        printf("1 - List the books\n");
        printf("2 - Add books\n");
        printf("3 - Change a book\n");
        printf("4 - Delete a book\n");
        printf("5 - Rent a book\n");
        printf("6 - Is this book here?\n");
        printf("7 - Can I rent this book?\n");
        printf("8 - Find book based on title\n");
        printf("9 - Find book based on author\n");
        printf("10 - Number of rents\n");
        printf("11 - Number of readers\n");
        printf("0 - Exit\n");
        printf("\nGive a Command -> ");
        scanf("%d", &mod);
        switch (mod)
        {
        case 1:
        {
            int konyvek_szama;
            Konyv *konyvek_fileban = olvas_konyvek(&konyvek_szama);
            kiir_konyvek(konyvek_fileban, konyvek_szama);
            free(konyvek_fileban);
            break;
        }
        case 2:
        {
            Konyv uj_konyv = beolvas_konyv();
            kiir_konyv(uj_konyv);
            hozzaad_konyv(uj_konyv);
            printf("\nHozzadtam a konyvet: \n");
            kiir_konyv(uj_konyv);
            break;
        }
        case 3:
        {
            Konyv modositk=beolvas_konyv();
            modosit_konyv(modositk);
            modositk=beolvas_konyv();
            printf("konyv modositva");
            kiir_konyv(modositk);
            break;
        }
        case 4:
        {
            char* nemkellk;
            printf("ez a konyv nem kell:");
            scanf(" %s",nemkellk);
            if(keres_konyv_cim(nemkellk)==NULL)
                printf("nincs meg a konyv\n");
            else
                torol_konyv(nemkellk);
            printf("konyv torolve\n");
            break;

        }
        case 5:
        {
            Kolcsonzes uj_kolcsonzes = beolvas_kolcsonzes();

            if (letezik_olvaso(uj_kolcsonzes.olvasonev) == 1)
            {
                hozzaad_kolcsonzes(uj_kolcsonzes);
                printf("\nSikeres kolcsonzes: \n");
                kiir_kolcsonzes(uj_kolcsonzes);
            }
            else
            {
                printf("Nem letezik ilyen nevu olvaso. Probald megint. \n");
                break;
            }

            break;
        }
        case 6:
        {
            char* kcim;
            printf("a konyv cime:");
            scanf("%s",&kcim);
            if (letezik_konyv(kcim) == 0)
                printf("nem letezik ez a konyv\n");
            else
            {
                printf("letezik ez a konyv\n");
                break;
            }
            break;
        }

        case 7:
        {
            Kolcsonzes randkolcs=beolvas_kolcsonzes();
            if (letezik_kolcsonzes(randkolcs.cim) == 1)
            {
                ki_van_adva(randkolcs.cim);
                printf("\n");
                printf("ki van adva ez a konyv\n");
            }
            else
                printf("nincs kiadva\n");
            break;
        }
        case 8:
        {
            Konyv keresettkonyv=beolvas_konyv();
            if(keres_konyv_cim(keresettkonyv.cim)!=NULL)
            {
                printf("megvan a konyv\n");
                kiir_konyv(keresettkonyv);
            }
            else
            {
                printf("nincs meg a konyv");
                break;
            }
            break;
        }
        case 9:
        {
            Konyv keresettkonyv=beolvas_konyv();
            if(keres_konyv_szerzo(keresettkonyv.szerzo)!=NULL)
            {
                printf("megvan a konyv\n");
                kiir_konyv(keresettkonyv);
            }
            else
            {
                printf("nincs meg a konyv");
                break;
            }
            break;
        }
        break;

        case 10:
        {
            int kolocsonzesek_szama;
            Kolcsonzes *kolcsonzeseek_fileban = olvas_kolcsonzesek(&kolocsonzesek_szama);
            kiir_kolcsonzesek(kolcsonzeseek_fileban, kolocsonzesek_szama);
            free(kolcsonzeseek_fileban);
            break;
        }
        case 11:
        {
            int olvasok_szama;
            Olvaso *olvasok_fileban = olvas_olvasok(&olvasok_szama);
            kiir_olvasok(olvasok_fileban, olvasok_szama);
            free(olvasok_fileban);
            break;
        }
        case 0:
        {
            printf("Tovabbi szep napot!\n");
            return 0;
        }
        default:
        {

            printf("Helytelen parancs, probald megint.\n");
            break;
        }


        printf("\n\n");


        }


    }


}
