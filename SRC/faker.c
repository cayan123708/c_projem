#include "faker.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void Faker_init(Faker *f) {
    f->toplam_isim = 0;
    f->isimler = NULL;
    srand((unsigned int)time(NULL));

    FILE *dosya = fopen("isimler.txt", "r");
    if (!dosya) {
        f->isimler = malloc(sizeof(char*));
        f->isimler[0] = strdup("Adsiz Kisi");
        f->toplam_isim = 1;
        return;
    }

    f->isimler = malloc(10000 * sizeof(char*));
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), dosya) && f->toplam_isim < 10000) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if(strlen(buffer) > 0) {
            f->isimler[f->toplam_isim++] = strdup(buffer);
        }
    }
    fclose(dosya);
}

const char* Faker_get_random_name(Faker *f) {
    if (f->toplam_isim == 0) return "Adsiz";
    return f->isimler[rand() % f->toplam_isim];
}

void Faker_destroy(Faker *f) {
    if (f->isimler) {
        for (int i = 0; i < f->toplam_isim; i++) free(f->isimler[i]);
        free(f->isimler);
    }
}