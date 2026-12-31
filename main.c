#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char marka[30];
    char model[30];
    double fiyat;
} Telefon;

/* Dosyadan bir telefon okur. Basarili ise 1, degilse 0 dondurur. */
int telefonOku(FILE *dosya, Telefon *t) {
    return fscanf(dosya, "%29s %29s %lf", t->marka, t->model, &t->fiyat) == 3;
}

int main(void) {
    FILE *giris, *ucuz, *pahali;
    Telefon t;
    double toplam = 0.0, ortalama;
    int adet = 0;

    giris = fopen("fiyatlar.txt", "r");
    if (giris == NULL) {
        printf("fiyatlar.txt acilamadi!\n");
        return EXIT_FAILURE;
    }

    /* 1. gecis: toplam ve adet hesapla */
    while (telefonOku(giris, &t)) {
        toplam += t.fiyat;
        adet++;
    }

    if (!feof(giris) || adet == 0) {
        printf("Dosya bos veya hatali satir var!\n");
        fclose(giris);
        return EXIT_FAILURE;
    }
    ortalama = toplam / adet;

    ucuz = fopen("ucuz.txt", "w");
    pahali = fopen("pahali.txt", "w");
    if (ucuz == NULL || pahali == NULL) {
        printf("Cikis dosyalari olusturulamadi!\n");
        if (ucuz != NULL) fclose(ucuz);
        if (pahali != NULL) fclose(pahali);
        fclose(giris);
        return EXIT_FAILURE;
    }

    /* 2. gecis: basa don ve ortalamaya gore ayir */
    rewind(giris);
    while (telefonOku(giris, &t)) {
        FILE *hedef = (t.fiyat <= ortalama) ? ucuz : pahali;
        fprintf(hedef, "%s %s %.2f\n", t.marka, t.model, t.fiyat);
    }

    fclose(giris);
    fclose(ucuz);
    fclose(pahali);

    printf("Telefon sayisi: %d\nOrtalama fiyat: %.2f\n", adet, ortalama);
    return EXIT_SUCCESS;
}


