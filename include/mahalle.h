#ifndef MAHALLE_H
#define MAHALLE_H

#include "yerlesim.h"
#include "kisi.h"
#include "faker.h"

typedef struct Mahalle {
    Yerlesim *super; /* Kalıtım bağlantısı */
    Kisi **kisiler;
    int kisi_sayisi;
    int kisi_kapasitesi;
} Mahalle;

/* Yapıcı ve Bölünme Metotları */
Mahalle* Mahalle_create(Faker *faker, int baslangic_nufusu);
Mahalle* Mahalle_create_from_split(Mahalle *kaynak, int tasinacak_kisi_sayisi);

/* Oyun Mantığı */
void Mahalle_nufus_artir(Mahalle *m, int artis_katsayisi, Faker *faker);
void Mahalle_yaslari_arttir(Mahalle *m);

/* Erişimciler */
int         Mahalle_get_nufus(const Mahalle *m);
const char* Mahalle_get_ad(const Mahalle *m);
int         Mahalle_get_kisi_sayisi(const Mahalle *m);
Kisi* Mahalle_get_kisi(const Mahalle *m, int index);

/* Yıkıcı */
void Mahalle_destroy(Mahalle *m);

#endif