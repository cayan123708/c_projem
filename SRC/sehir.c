#include "sehir.h"
#include <stdlib.h>
#include <string.h>

/* Önce fonksiyon prototipini tanımlayalım ki içeride kullanabilelim */
int Sehir_get_toplam_nufus(const Sehir *s);

/* Bölünme sonucunda yeni şehir oluşturmak için kullanılan dahili yapıcı */
static Sehir* Sehir_create_from_split(const char *ad, Ilce **tasinan_ilceler, int tasinan_sayisi) {
    Sehir *s = (Sehir*)malloc(sizeof(Sehir));
    if (!s) return NULL;
    
    s->super = Yerlesim_create(ad, 0);
    s->ilce_kapasitesi = tasinan_sayisi > 0 ? tasinan_sayisi : 4;
    s->ilce_sayisi = tasinan_sayisi;
    s->ilceler = tasinan_ilceler;
    
    s->super->set_nufus(s->super, Sehir_get_toplam_nufus(s));
    return s;
}

Sehir* Sehir_create(Faker *faker, int ilce_sayisi, int mahalle_sayisi_ilce_basi, int mahalle_basi_nufus) {
    Sehir *s = (Sehir*)malloc(sizeof(Sehir));
    if (!s) return NULL;

    const char *ad = Faker_get_random_name(faker);
    s->super = Yerlesim_create(ad, 0);

    s->ilce_kapasitesi = ilce_sayisi > 0 ? ilce_sayisi : 4;
    s->ilce_sayisi = 0;
    s->ilceler = (Ilce**)malloc(s->ilce_kapasitesi * sizeof(Ilce*));

    for (int i = 0; i < ilce_sayisi; i++) {
        s->ilceler[s->ilce_sayisi++] = Ilce_create(faker, mahalle_sayisi_ilce_basi, mahalle_basi_nufus);
    }
    
    s->super->set_nufus(s->super, Sehir_get_toplam_nufus(s));
    return s;
}

int Sehir_get_toplam_nufus(const Sehir *s) {
    int toplam = 0;
    for (int i = 0; i < s->ilce_sayisi; i++) {
        toplam += Ilce_get_toplam_nufus(s->ilceler[i]);
    }
    return toplam;
}

void Sehir_tur_gecir(Sehir *s, Faker *faker) {
    int nufus = Sehir_get_toplam_nufus(s);
    
    /* PDF Kuralı: Artış oranı, nüfusun birler ve onlar basamağındaki sayıların toplamıdır */
    int onlar = (nufus / 10) % 10;
    int birler = nufus % 10;
    int artis_katsayisi = onlar + birler;

    for (int i = 0; i < s->ilce_sayisi; i++) {
        Ilce_nufus_artir(s->ilceler[i], artis_katsayisi, faker);
        Ilce_yaslari_arttir(s->ilceler[i]);
    }
    
    s->super->set_nufus(s->super, Sehir_get_toplam_nufus(s));
}

Sehir* Sehir_bolunme_kontrol(Sehir *s, Faker *faker) {
    /* PDF Kuralı: Nüfus 4 basamaklı (>=1000) olursa şehir bölünür */
    if (Sehir_get_toplam_nufus(s) >= 1000) {
        int toplam_ilce = s->ilce_sayisi;
        
        /* PDF Kuralı: İlçe sayısı 1 olsa bile bölünme olur (Mahalleler üzerinden) */
        if (toplam_ilce == 1) {
            Ilce *mevcut_ilce = s->ilceler[0];
            if (mevcut_ilce->mahalle_sayisi > 1) {
                int tasinacak = mevcut_ilce->mahalle_sayisi / 2;
                Ilce *yeni_ilce = Ilce_create_from_split(mevcut_ilce, tasinacak);
                
                Ilce **tasinanlar = (Ilce**)malloc(sizeof(Ilce*));
                tasinanlar[0] = yeni_ilce;
                return Sehir_create_from_split(Faker_get_random_name(faker), tasinanlar, 1);
            }
        } 
        else {
            /* Birden fazla ilçe varsa ilçeleri böl */
            int tasinacak_sayi = toplam_ilce / 2;
            Ilce **tasinanlar = (Ilce**)malloc(tasinacak_sayi * sizeof(Ilce*));
            for (int i = 0; i < tasinacak_sayi; i++) {
                tasinanlar[i] = s->ilceler[--s->ilce_sayisi];
            }
            return Sehir_create_from_split(Faker_get_random_name(faker), tasinanlar, tasinacak_sayi);
        }
    }
    return NULL;
}

const char* Sehir_get_ad(const Sehir *s) { 
    return s->super->get_ad(s->super); 
}

int Sehir_get_ilce_sayisi(const Sehir *s) { 
    return s->ilce_sayisi; 
}

Ilce* Sehir_get_ilce(const Sehir *s, int index) {
    if (index >= 0 && index < s->ilce_sayisi) return s->ilceler[index];
    return NULL;
}

void Sehir_destroy(Sehir *s) {
    if (s) {
        for (int i = 0; i < s->ilce_sayisi; i++) {
            Ilce_destroy(s->ilceler[i]);
        }
        free(s->ilceler);
        if (s->super) {
            s->super->destroy(s->super);
        }
        free(s);
    }
}