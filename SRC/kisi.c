#include "kisi.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* * global_id_sayaci
 * PDF Kuralı: Oyun boyunca aynı ID'ye sahip iki kişi olmayacaktır.
 */
static int global_id_sayaci = 1; 

Kisi* Kisi_create(Faker *faker) {
    Kisi* yeni = (Kisi*)malloc(sizeof(Kisi));
    if (yeni == NULL) return NULL;

    yeni->id = global_id_sayaci++;
    
    /* Faker üzerinden dosyadan rastgele isim çekilir */
    const char* rastgele_ad = Faker_get_random_name(faker);
    yeni->ad_soyad = (char*)malloc(strlen(rastgele_ad) + 1);
    if (yeni->ad_soyad != NULL) {
        strcpy(yeni->ad_soyad, rastgele_ad);
    }
    
    /* PDF Kuralı: Yaşlar oyun başlarken 0-50 arası rastgele atanır. */
    yeni->yas = rand() % 51; 

    return yeni;
}

void Kisi_yas_arttir(Kisi *k) {
    if (k != NULL) {
        k->yas++; /* Her turun sonunda yaşlar 1 artar. */
    }
}

void Kisi_to_string(const Kisi *k, char *buffer, size_t buf_size) {
    if (k != NULL && buffer != NULL) {
        /* PDF Kuralı: ID - isim soyisim - Yaş sırası kullanılacaktır. */
        snprintf(buffer, buf_size, "%d-%s - %d", k->id, k->ad_soyad, k->yas); 
    }
}

void Kisi_destroy(Kisi *k) {
    if (k != NULL) {
        if (k->ad_soyad != NULL) {
            free(k->ad_soyad);
        }
        free(k);
    }
}