#include "oyun.h"
#include "sehir.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define YENI_SEHIR_BASLANGIC_KAP 4
#define GIRDI_KOP_BOYUT 512

/* Şehir listesini genişleten yardımcı metod */
static int Oyun_kapasite_artir(Oyun *o) {
    int yeni_kap = o->sehir_kapasitesi * 2;
    Sehir **yeni_dizi = (Sehir **)realloc(o->sehirler, (size_t)yeni_kap * sizeof(Sehir *));
    if (!yeni_dizi) return 0;
    o->sehirler = yeni_dizi;
    o->sehir_kapasitesi = yeni_kap;
    return 1;
}

/* Listeye yeni şehir ekler */
static int Oyun_sehir_ekle(Oyun *o, Sehir *sehir) {
    if (o->sehir_sayisi >= o->sehir_kapasitesi) {
        if (!Oyun_kapasite_artir(o)) return 0;
    }
    o->sehirler[o->sehir_sayisi++] = sehir;
    return 1;
}

/* Java'daki sehirleriOlustur metodunun C karşılığı */
static void Oyun_sehirleri_olustur(Oyun *o, const char *girdi) {
    char kopya[GIRDI_KOP_BOYUT];
    strncpy(kopya, girdi, GIRDI_KOP_BOYUT - 1);
    kopya[GIRDI_KOP_BOYUT - 1] = '\0';

    char *token = strtok(kopya, " \t\r\n");
    while (token != NULL) {
        int val = atoi(token);
        int ilce_sayisi = val / 10;
        int birler = val % 10;

        if (ilce_sayisi == 0) ilce_sayisi = 1;
        int toplam_mahalle = (birler == 0) ? 1 : birler;

        while (toplam_mahalle % ilce_sayisi != 0) {
            toplam_mahalle++;
            if (toplam_mahalle > 9) toplam_mahalle = 1;
        }

        int nufus = (ilce_sayisi * 10) + toplam_mahalle;
        while (nufus % toplam_mahalle != 0) nufus++;

        int ilce_basi_mahalle = toplam_mahalle / ilce_sayisi;
        int mahalle_basi_nufus = nufus / toplam_mahalle;

        Sehir *yeni = Sehir_create(&o->faker, ilce_sayisi, ilce_basi_mahalle, mahalle_basi_nufus);
        if (yeni) Oyun_sehir_ekle(o, yeni);

        token = strtok(NULL, " \t\r\n");
    }
}

/* PDF'te istenen her satıra 5 şehir gelecek şekilde yazdırma */
static void Oyun_grid_yazdir(const Oyun *o) {
    for (int i = 0; i < o->sehir_sayisi; i++) {
        printf("[%d]", Sehir_get_toplam_nufus(o->sehirler[i]));
        if ((i + 1) % 5 == 0 || i == o->sehir_sayisi - 1) {
            printf("\n");
        } else {
            printf("-");
        }
    }
}

Oyun* Oyun_create(int tur_sayisi, const char *girdi_sayilar) {
    Oyun *o = (Oyun *)malloc(sizeof(Oyun));
    if (!o) return NULL;

    o->sehir_kapasitesi = 10;
    o->sehir_sayisi = 0;
    o->sehirler = (Sehir **)malloc((size_t)o->sehir_kapasitesi * sizeof(Sehir *));
    o->toplam_tur = tur_sayisi;

    Faker_init(&o->faker);
    Oyun_sehirleri_olustur(o, girdi_sayilar);
    return o;
}

void Oyun_baslat(Oyun *o) {
    for (int t = 1; t <= o->toplam_tur; t++) {
        int yeni_kap = YENI_SEHIR_BASLANGIC_KAP;
        int yeni_sayisi = 0;
        Sehir **yeni_sehirler = (Sehir **)malloc((size_t)yeni_kap * sizeof(Sehir *));

        if (yeni_sehirler != NULL) {
            for (int i = 0; i < o->sehir_sayisi; i++) {
                Sehir_tur_gecir(o->sehirler[i], &o->faker);
                Sehir *bolunmus = Sehir_bolunme_kontrol(o->sehirler[i], &o->faker);
                
                if (bolunmus != NULL) {
                    if (yeni_sayisi >= yeni_kap) {
                        yeni_kap *= 2;
                        yeni_sehirler = (Sehir **)realloc(yeni_sehirler, (size_t)yeni_kap * sizeof(Sehir *));
                    }
                    yeni_sehirler[yeni_sayisi++] = bolunmus;
                }
            }

            for (int i = 0; i < yeni_sayisi; i++) {
                Oyun_sehir_ekle(o, yeni_sehirler[i]);
            }
            free(yeni_sehirler);
        }

        printf("=== TUR %d ===\n", t);
        Oyun_grid_yazdir(o);
    }
    printf("=== OYUN BITTI ===\n");
    Oyun_grid_yazdir(o);
}

void Oyun_destroy(Oyun *o) {
    if (o) {
        for (int i = 0; i < o->sehir_sayisi; i++) Sehir_destroy(o->sehirler[i]);
        free(o->sehirler);
        Faker_destroy(&o->faker);
        free(o);
    }
}