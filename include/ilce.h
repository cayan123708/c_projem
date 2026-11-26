#ifndef ILCE_H
#define ILCE_H

#include "yerlesim.h"
#include "mahalle.h"
#include "faker.h"

typedef struct Ilce {
    Yerlesim *super;        /* Kalıtım bağlantısı */
    Mahalle **mahalleler;
    int mahalle_sayisi;
    int mahalle_kapasitesi;
} Ilce;

/* Yapıcı ve Bölünme Metotları */
Ilce* Ilce_create(Faker *faker, int mahalle_sayisi, int mahalle_basi_nufus);
Ilce* Ilce_create_from_split(Ilce *kaynak, int tasinacak_mahalle_sayisi);

/* Oyun Mantığı */
void Ilce_nufus_artir(Ilce *i, int artis_katsayisi, Faker *faker);
void Ilce_yaslari_arttir(Ilce *i);

/* Erişimciler */
int         Ilce_get_toplam_nufus(const Ilce *i);
const char* Ilce_get_ad(const Ilce *i);
int         Ilce_get_mahalle_sayisi(const Ilce *i);
Mahalle* Ilce_get_mahalle(const Ilce *i, int index);

/* Yıkıcı */
void Ilce_destroy(Ilce *i);

#endif