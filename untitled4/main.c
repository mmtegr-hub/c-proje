#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

struct ogrenci {
    char no[20];
    char ad[20];
    char soyad[20];
    double quiz;
    double standart_not;
};

void ekleDegistir(struct ogrenci ogr[], int n) {
    FILE *dosya = fopen("quiz.txt", "r");
    if (dosya == NULL) {
        printf("quiz.txt dosyasi acilamadi.\n");
        exit(1);
    }

    double toplam = 0.0;
    double kareToplam = 0.0;

    for (int i = 0; i < n; i++) {
        fscanf(dosya, "%s %s %s %lf", ogr[i].no, ogr[i].ad, ogr[i].soyad, &ogr[i].quiz);
        toplam += ogr[i].quiz;
        kareToplam += (ogr[i].quiz * ogr[i].quiz);
    }
    fclose(dosya);

    double ortalama = toplam / n;
    double varyans = (n * kareToplam - (toplam * toplam)) / (n * (n - 1));
    double standartSapma = sqrt(varyans);

    for (int i = 0; i < n; i++) {
        ogr[i].standart_not = (ogr[i].quiz - ortalama) / standartSapma;
    }
}

void siralayarakYazdir(struct ogrenci ogr[], int n) {
    struct ogrenci gecici;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (ogr[j].standart_not < ogr[j + 1].standart_not) {
                gecici = ogr[j];
                ogr[j] = ogr[j + 1];
                ogr[j + 1] = gecici;
            }
        }
    }

    FILE *dosya = fopen("stdquiz.txt", "w");
    if (dosya == NULL) {
        printf("stdquiz.txt dosyasi olusturulamadi.\n");
        exit(1);
    }

    for (int i = 0; i < n; i++) {
        fprintf(dosya, "%s %s %s %.2lf\n", ogr[i].no, ogr[i].ad, ogr[i].soyad, ogr[i].standart_not);
    }
    fclose(dosya);
}

int main() {
    struct ogrenci ogrenciler[24];

    ekleDegistir(ogrenciler, 24);
    siralayarakYazdir(ogrenciler, 24);

    return 0;
}