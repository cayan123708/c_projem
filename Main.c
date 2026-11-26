#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "oyun.h"

#define SAYILAR_BUF_BOYUT 512

int main(void) {
    /* Windows terminali Türkçe karakter desteği */
    system("chcp 65001 > nul");

    int tur_sayisi = 0;
    char sayilar[SAYILAR_BUF_BOYUT];
    Oyun *oyun = NULL;

    printf("Kac tur oynanacak? ");
    if (scanf("%d", &tur_sayisi) != 1) return EXIT_FAILURE;

    /* Buffer temizleme */
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    printf("Sehir sayilarini girin (iki basamakli, boslukla ayrilmis):\n");
    printf("Ornek: 18 25 79 37 62 86 17 50\n> ");
    
    if (fgets(sayilar, SAYILAR_BUF_BOYUT, stdin) == NULL) return EXIT_FAILURE;

    size_t len = strlen(sayilar);
    if (len > 0 && sayilar[len - 1] == '\n') sayilar[len - 1] = '\0';

    oyun = Oyun_create(tur_sayisi, sayilar);
    if (oyun != NULL) {
        Oyun_baslat(oyun);
        Oyun_destroy(oyun);
    }

    return EXIT_SUCCESS;
}