#ifndef FAKER_H
#define FAKER_H

typedef struct {
    char **isimler;
    int toplam_isim;
} Faker;

void Faker_init(Faker *f);
const char* Faker_get_random_name(Faker *f);
void Faker_destroy(Faker *f);

#endif