#ifndef KISI_H
#define KISI_H

#include "faker.h"
#include <stddef.h>

/* * Kisi Yapısı
 * Java'daki Kisi sınıfının C karşılığı.
 */
typedef struct {
    int id;
    char *ad_soyad;
    int yas;
} Kisi;

/* Yapıcı (Constructor) - Eşsiz ID ve rastgele yaş atar */
Kisi* Kisi_create(Faker *faker);

/* Her turun sonunda yaşı 1 artırır */
void  Kisi_yas_arttir(Kisi *k);

/* Kişi bilgilerini "ID-İsim Soyisim - Yaş" formatında döner */
void  Kisi_to_string(const Kisi *k, char *buffer, size_t buf_size);

/* Yıkıcı (Destructor) - Belleği serbest bırakır */
void  Kisi_destroy(Kisi *k);

#endif /* KISI_H */