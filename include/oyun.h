#ifndef OYUN_H
#define OYUN_H

#include "sehir.h"
#include "faker.h"

typedef struct {
    Sehir **sehirler;
    int sehir_sayisi;
    int sehir_kapasitesi;
    int toplam_tur;
    Faker faker;
} Oyun;

/* Yapıcı: Girdi sayılarına göre şehirleri başlatır */
Oyun* Oyun_create(int tur_sayisi, const char *girdi_sayilar);

/* Oyun döngüsünü başlatan ana metod */
void  Oyun_baslat(Oyun *o);

/* Belleği temizleyen yıkıcı metod */
void  Oyun_destroy(Oyun *o);

#endif /* OYUN_H */