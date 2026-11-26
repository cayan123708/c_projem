#ifndef YERLESIM_H
#define YERLESIM_H

typedef struct Yerlesim Yerlesim;

/* * Java'daki üst sınıf mantığı. 
 * Şehir, İlçe ve Mahalle bu yapıyı 'super' adıyla içerecek.
 */
struct Yerlesim {
    char* ad;
    int nufus;

    /* Fonksiyon Göstericileri (Function Pointers) - PDF Zorunluluğu */
    const char* (*get_ad)(Yerlesim* this);
    int         (*get_nufus)(Yerlesim* this);
    void        (*set_nufus)(Yerlesim* this, int yeni_nufus);
    void        (*destroy)(Yerlesim* this);
};

Yerlesim* Yerlesim_create(const char* ad, int baslangic_nufusu);

#endif