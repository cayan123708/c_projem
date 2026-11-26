#include "ilce.h"
#include <stdlib.h>
#include <string.h>

Ilce* Ilce_create(Faker *faker, int mahalle_sayisi, int mahalle_basi_nufus) {
    Ilce *i = (Ilce*)malloc(sizeof(Ilce));
    if (!i) return NULL;

    const char *ad = Faker_get_random_name(faker);
    i->super = Yerlesim_create(ad, 0);

    i->mahalle_kapasitesi = mahalle_sayisi > 0 ? mahalle_sayisi : 4;
    i->mahalle_sayisi = 0;
    i->mahalleler = (Mahalle**)malloc(i->mahalle_kapasitesi * sizeof(Mahalle*));

    for (int j = 0; j < mahalle_sayisi; j++) {
        i->mahalleler[i->mahalle_sayisi++] = Mahalle_create(faker, mahalle_basi_nufus);
    }

    i->super->set_nufus(i->super, Ilce_get_toplam_nufus(i));
    return i;
}

Ilce* Ilce_create_from_split(Ilce *kaynak, int tasinacak_mahalle_sayisi) {
    Ilce *yeni = (Ilce*)malloc(sizeof(Ilce));
    if (!yeni) return NULL;

    yeni->super = Yerlesim_create(kaynak->super->get_ad(kaynak->super), 0);
    yeni->mahalle_kapasitesi = tasinacak_mahalle_sayisi > 0 ? tasinacak_mahalle_sayisi : 4;
    yeni->mahalle_sayisi = 0;
    yeni->mahalleler = (Mahalle**)malloc(yeni->mahalle_kapasitesi * sizeof(Mahalle*));
    
    for(int j = 0; j < tasinacak_mahalle_sayisi; j++) {
        if (kaynak->mahalle_sayisi > 0) {
            yeni->mahalleler[yeni->mahalle_sayisi++] = kaynak->mahalleler[--kaynak->mahalle_sayisi];
        }
    }

    kaynak->super->set_nufus(kaynak->super, Ilce_get_toplam_nufus(kaynak));
    yeni->super->set_nufus(yeni->super, Ilce_get_toplam_nufus(yeni));
    return yeni;
}

int Ilce_get_toplam_nufus(const Ilce *i) {
    int toplam = 0;
    for (int j = 0; j < i->mahalle_sayisi; j++) {
        toplam += Mahalle_get_nufus(i->mahalleler[j]);
    }
    return toplam;
}

void Ilce_nufus_artir(Ilce *i, int artis_katsayisi, Faker *faker) {
    for (int j = 0; j < i->mahalle_sayisi; j++) {
        Mahalle_nufus_artir(i->mahalleler[j], artis_katsayisi, faker);
    }
    i->super->set_nufus(i->super, Ilce_get_toplam_nufus(i));
}

void Ilce_yaslari_arttir(Ilce *i) {
    for (int j = 0; j < i->mahalle_sayisi; j++) {
        Mahalle_yaslari_arttir(i->mahalleler[j]);
    }
}

const char* Ilce_get_ad(const Ilce *i) { 
    return i->super->get_ad(i->super); 
}

int Ilce_get_mahalle_sayisi(const Ilce *i) { 
    return i->mahalle_sayisi; 
}

Mahalle* Ilce_get_mahalle(const Ilce *i, int index) {
    if (index >= 0 && index < i->mahalle_sayisi) return i->mahalleler[index];
    return NULL;
}

void Ilce_destroy(Ilce *i) {
    if (i) {
        for (int j = 0; j < i->mahalle_sayisi; j++) {
            Mahalle_destroy(i->mahalleler[j]);
        }
        free(i->mahalleler);
        if (i->super) i->super->destroy(i->super);
        free(i);
    }
}