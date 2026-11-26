#include "mahalle.h"
#include <stdlib.h>
#include <string.h>

Mahalle* Mahalle_create(Faker *faker, int baslangic_nufusu) {
    Mahalle *m = (Mahalle*)malloc(sizeof(Mahalle));
    if (!m) return NULL;

    const char *ad = Faker_get_random_name(faker);
    m->super = Yerlesim_create(ad, baslangic_nufusu);

    m->kisi_kapasitesi = baslangic_nufusu > 0 ? baslangic_nufusu : 4;
    m->kisi_sayisi = 0;
    m->kisiler = (Kisi**)malloc(m->kisi_kapasitesi * sizeof(Kisi*));

    for (int i = 0; i < baslangic_nufusu; i++) {
        m->kisiler[m->kisi_sayisi++] = Kisi_create(faker);
    }
    
    m->super->set_nufus(m->super, m->kisi_sayisi);
    return m;
}

Mahalle* Mahalle_create_from_split(Mahalle *kaynak, int tasinacak_kisi_sayisi) {
    Mahalle *yeni = (Mahalle*)malloc(sizeof(Mahalle));
    if (!yeni) return NULL;

    yeni->super = Yerlesim_create(kaynak->super->get_ad(kaynak->super), tasinacak_kisi_sayisi);
    
    yeni->kisi_kapasitesi = tasinacak_kisi_sayisi > 0 ? tasinacak_kisi_sayisi : 4;
    yeni->kisi_sayisi = 0;
    yeni->kisiler = (Kisi**)malloc(yeni->kisi_kapasitesi * sizeof(Kisi*));
    
    for(int i = 0; i < tasinacak_kisi_sayisi; i++) {
        if (kaynak->kisi_sayisi > 0) {
            yeni->kisiler[yeni->kisi_sayisi++] = kaynak->kisiler[--kaynak->kisi_sayisi];
        }
    }

    kaynak->super->set_nufus(kaynak->super, kaynak->kisi_sayisi);
    yeni->super->set_nufus(yeni->super, yeni->kisi_sayisi);
    
    return yeni;
}

void Mahalle_nufus_artir(Mahalle *m, int artis_katsayisi, Faker *faker) {
    int mevcut = m->kisi_sayisi;
    int eklenecek = 0;

    if (artis_katsayisi == 0) {
        eklenecek = 1;
    } else {
        eklenecek = (mevcut * artis_katsayisi) - mevcut;
    }

    if (eklenecek > 0) {
        int yeni_toplam = m->kisi_sayisi + eklenecek;
        if (yeni_toplam > m->kisi_kapasitesi) {
            m->kisi_kapasitesi = yeni_toplam * 2;
            m->kisiler = (Kisi**)realloc(m->kisiler, m->kisi_kapasitesi * sizeof(Kisi*));
        }
        for (int i = 0; i < eklenecek; i++) {
            m->kisiler[m->kisi_sayisi++] = Kisi_create(faker);
        }
        m->super->set_nufus(m->super, m->kisi_sayisi);
    }
}

void Mahalle_yaslari_arttir(Mahalle *m) {
    for (int i = 0; i < m->kisi_sayisi; i++) {
        Kisi_yas_arttir(m->kisiler[i]);
    }
}

int Mahalle_get_nufus(const Mahalle *m) { return m->super->get_nufus(m->super); }
const char* Mahalle_get_ad(const Mahalle *m) { return m->super->get_ad(m->super); }
int Mahalle_get_kisi_sayisi(const Mahalle *m) { return m->kisi_sayisi; }

Kisi* Mahalle_get_kisi(const Mahalle *m, int index) {
    if (index >= 0 && index < m->kisi_sayisi) return m->kisiler[index];
    return NULL;
}

void Mahalle_destroy(Mahalle *m) {
    if (m) {
        for (int i = 0; i < m->kisi_sayisi; i++) {
            Kisi_destroy(m->kisiler[i]);
        }
        free(m->kisiler);
        if (m->super) {
            m->super->destroy(m->super);
        }
        free(m);
    }
}