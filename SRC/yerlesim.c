#include "yerlesim.h"
#include <stdlib.h>
#include <string.h>

static const char* Yerlesim_get_ad_impl(Yerlesim* this) {
    return this ? this->ad : "";
}

static int Yerlesim_get_nufus_impl(Yerlesim* this) {
    return this ? this->nufus : 0;
}

static void Yerlesim_set_nufus_impl(Yerlesim* this, int yeni_nufus) {
    if (this) this->nufus = yeni_nufus;
}

static void Yerlesim_destroy_impl(Yerlesim* this) {
    if (this) {
        if (this->ad) free(this->ad);
        free(this);
    }
}

Yerlesim* Yerlesim_create(const char* ad, int baslangic_nufusu) {
    Yerlesim* this = (Yerlesim*)malloc(sizeof(Yerlesim));
    if (!this) return NULL;

    this->ad = strdup(ad ? ad : "Bilinmiyor");
    this->nufus = baslangic_nufusu;

    /* Metotları bağla */
    this->get_ad = Yerlesim_get_ad_impl;
    this->get_nufus = Yerlesim_get_nufus_impl;
    this->set_nufus = Yerlesim_set_nufus_impl;
    this->destroy = Yerlesim_destroy_impl;

    return this;
}