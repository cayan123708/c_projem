#ifndef SEHIR_H
#define SEHIR_H

#include "yerlesim.h"
#include "ilce.h"
#include "faker.h"

/* * Sehir Yapısı
 * PDF Kuralı: Yerlesim yapısından kalıtım benzetimi için 'super' kullanılır.
 */
typedef struct Sehir {
    Yerlesim *super;        /* Kalıtım (Inheritance) bağlantısı */
    Ilce **ilceler;          /* Dinamik ilçe pointer dizisi */
    int ilce_sayisi;
    int ilce_kapasitesi;
} Sehir;

/* ---- Yapıcı ve Bölünme Metotları ---- */

/* Şehri ve alt birimlerini oluşturur */
Sehir* Sehir_create(Faker *faker, int ilce_sayisi, int mahalle_sayisi_ilce_basi, int mahalle_basi_nufus);

/* Nüfus 1000'i aşınca şehri bölerek yeni bir şehir nesnesi döner */
Sehir* Sehir_bolunme_kontrol(Sehir *s, Faker *faker);

/* ---- Oyun Mantığı Metotları ---- */

/* Tur içindeki nüfus artışını ve yaşlanmayı yönetir */
void Sehir_tur_gecir(Sehir *s, Faker *faker);

/* ---- Erişimciler (Getters) ---- */

/* Şehrin toplam nüfusunu ilçelerden hesaplar */
int         Sehir_get_toplam_nufus(const Sehir *s);

/* İsim bilgisini 'super' (Yerlesim) üzerinden döner */
const char* Sehir_get_ad(const Sehir *s);

int         Sehir_get_ilce_sayisi(const Sehir *s);

/* Belirli indeksteki ilçeye erişim sağlar */
Ilce* Sehir_get_ilce(const Sehir *s, int index);

/* ---- Yıkıcı Metot ---- */
void Sehir_destroy(Sehir *s);

#endif /* SEHIR_H */