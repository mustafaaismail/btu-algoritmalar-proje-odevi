#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define C_SU 4186.0

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);
void deney1(const char **malzeme, double *c, double *m, double *dT);
void deney2(const char **malzeme, double *c, double *Q, double *m);
void deney3(const char **malzeme, double *rho, double *V);
void deney4(const char **malzeme, double *rho, double *c, double *V);
void deney5(const char **malzeme, double *alpha, double *L0, double *dT);
void deney6(const char **malzeme, double *alpha, double *V0, double *dT);
void deney7(const char **malzeme, double *k, double *A, double *d, double *T1, double *T2);
void deney8(const char **malzeme, double *c, double *m, double *dT, double *P);
void deney9(const char **malzeme, double *c, double *m1, double *T1, double *m2, double *T2);

int main() {
    const char *malzemeler[8] = {
        "Alüminyum", "Bakır", "Demir", "Gümüş",
        "Altın", "Kurşun", "Titanyum", "Cam"
    };
    double c[8] = {900, 385, 450, 235, 129, 128, 523, 840};
    double rho[8] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    double alpha[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double k[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};

    char ad[60], sicil[30];
    int secim, sayac = 0, len;
    double m, dT, Q, V, L0, V0, A, d, T1, T2, P, m1, m2;

    printf("Muhendis adi: ");
    fgets(ad, 60, stdin);
    len = strlen(ad);
    while (len > 0 && (*(ad + len - 1) == '\n' || *(ad + len - 1) == '\r')) {
        *(ad + len - 1) = '\0';
        len--;
    }

    printf("Sicil no: ");
    fgets(sicil, 30, stdin);
    len = strlen(sicil);
    while (len > 0 && (*(sicil + len - 1) == '\n' || *(sicil + len - 1) == '\r')) {
        *(sicil + len - 1) = '\0';
        len--;
    }

    while (1) {
        printf("\n=== DENEY MENUSU ===\n");
        printf("1- Isi Miktari\n");
        printf("2- Sicaklik Degisimi\n");
        printf("3- Kutle Olcumu\n");
        printf("4- Isi Sigasi\n");
        printf("5- Boyca Uzama\n");
        printf("6- Hacimce Genlesme\n");
        printf("7- Isi Iletimi\n");
        printf("8- Isitici Suresi\n");
        printf("9- Isil Denge (Kalorimetre)\n");
        printf("0- Cikis\n");
        printf("Secim: ");
        scanf("%d", &secim);

        if (secim < 0 || secim > 9) {
            printf("Gecersiz secim 0 ile 9 arasi girin\n");
            continue;
        }

        if (secim == 0) {
            printf("\n=== OTURUM OZETI ===\n");
            printf("Muhendis: %s (%s)\n", ad, sicil);
            printf("Yapilan deney sayisi: %d\n", sayac);
            break;
        }

        switch (secim) {
            case 1:
                printf("Kutle m (kg): ");
                scanf("%lf", &m);
                m = (m < 0) ? -m : m;
                printf("Sicaklik degisimi dT (C): ");
                scanf("%lf", &dT);

                printf("\n========== DENEY TUTANAGI ==========\n");
                printf("Muhendis : %s\n", ad);
                printf("Sicil No : %s\n", sicil);
                printf("Deney 1  : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", m, dT);
                printf("------------------------------------\n");
                deney1(malzemeler, c, &m, &dT);
                sayac++;
                break;

            case 2:
                printf("Verilen isi Q (J): ");
                scanf("%lf", &Q);
                do {
                    printf("Kutle m (kg): ");
                    scanf("%lf", &m);
                    m = (m < 0) ? -m : m;
                    if (m == 0) {
                        printf("Kutle 0 olamaz tekrar girin\n");
                    }
                } while (m == 0);

                printf("\n========== DENEY TUTANAGI ==========\n");
                printf("Muhendis : %s\n", ad);
                printf("Sicil No : %s\n", sicil);
                printf("Deney 2  : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", Q, m);
                printf("------------------------------------\n");
                deney2(malzemeler, c, &Q, &m);
                sayac++;
                break;

            case 3:
                printf("Hacim V (m3): ");
                scanf("%lf", &V);
                V = (V < 0) ? -V : V;

                printf("\n========== DENEY TUTANAGI ==========\n");
                printf("Muhendis : %s\n", ad);
                printf("Sicil No : %s\n", sicil);
                printf("Deney 3  : Kutle Olcumu (V = %.4f m3)\n", V);
                printf("------------------------------------\n");
                deney3(malzemeler, rho, &V);
                sayac++;
                break;

            case 4:
                printf("Hacim V (m3): ");
                scanf("%lf", &V);
                V = (V < 0) ? -V : V;

                printf("\n========== DENEY TUTANAGI ==========\n");
                printf("Muhendis : %s\n", ad);
                printf("Sicil No : %s\n", sicil);
                printf("Deney 4  : Isi Sigasi (V = %.4f m3)\n", V);
                printf("------------------------------------\n");
                deney4(malzemeler, rho, c, &V);
                sayac++;
                break;

            case 5:
                printf("Ilk boy L0 (m): ");
                scanf("%lf", &L0);
                L0 = (L0 < 0) ? -L0 : L0;
                printf("Sicaklik degisimi dT (C): ");
                scanf("%lf", &dT);

                printf("\n========== DENEY TUTANAGI ==========\n");
                printf("Muhendis : %s\n", ad);
                printf("Sicil No : %s\n", sicil);
                printf("Deney 5  : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", L0, dT);
                printf("------------------------------------\n");
                deney5(malzemeler, alpha, &L0, &dT);
                sayac++;
                break;

            case 6:
                printf("Ilk hacim V0 (m3): ");
                scanf("%lf", &V0);
                V0 = (V0 < 0) ? -V0 : V0;
                printf("Sicaklik degisimi dT (C): ");
                scanf("%lf", &dT);

                printf("\n========== DENEY TUTANAGI ==========\n");
                printf("Muhendis : %s\n", ad);
                printf("Sicil No : %s\n", sicil);
                printf("Deney 6  : Hacimce Genlesme (V0 = %.4f m3, dT = %.2f C)\n", V0, dT);
                printf("------------------------------------\n");
                deney6(malzemeler, alpha, &V0, &dT);
                sayac++;
                break;

            case 7:
                printf("Alan A (m2): ");
                scanf("%lf", &A);
                A = (A < 0) ? -A : A;
                do {
                    printf("Kalinlik d (m): ");
                    scanf("%lf", &d);
                    d = (d < 0) ? -d : d;
                    if (d == 0) {
                        printf("Kalinlik 0 olamaz tekrar girin\n");
                    }
                } while (d == 0);
                printf("T1 (C): ");
                scanf("%lf", &T1);
                printf("T2 (C): ");
                scanf("%lf", &T2);

                printf("\n========== DENEY TUTANAGI ==========\n");
                printf("Muhendis : %s\n", ad);
                printf("Sicil No : %s\n", sicil);
                printf("Deney 7  : Isi Iletimi (A = %.2f m2, d = %.4f m, T1 = %.2f C, T2 = %.2f C)\n", A, d, T1, T2);
                printf("------------------------------------\n");
                deney7(malzemeler, k, &A, &d, &T1, &T2);
                sayac++;
                break;

            case 8:
                printf("Kutle m (kg): ");
                scanf("%lf", &m);
                m = (m < 0) ? -m : m;
                do {
                    printf("Sicaklik artisi dT (C): ");
                    scanf("%lf", &dT);
                    if (dT < 0) {
                        printf("Isitici sogutma yapamaz dT negatif olamaz tekrar girin\n");
                    }
                } while (dT < 0);
                do {
                    printf("Guc P (W): ");
                    scanf("%lf", &P);
                    P = (P < 0) ? -P : P;
                    if (P == 0) {
                        printf("Guc 0 olamaz tekrar girin\n");
                    }
                } while (P == 0);

                printf("\n========== DENEY TUTANAGI ==========\n");
                printf("Muhendis : %s\n", ad);
                printf("Sicil No : %s\n", sicil);
                printf("Deney 8  : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", m, dT, P);
                printf("------------------------------------\n");
                deney8(malzemeler, c, &m, &dT, &P);
                sayac++;
                break;

            case 9:
                do {
                    printf("Malzeme kutlesi m1 (kg): ");
                    scanf("%lf", &m1);
                    m1 = (m1 < 0) ? -m1 : m1;
                    printf("Su kutlesi m2 (kg): ");
                    scanf("%lf", &m2);
                    m2 = (m2 < 0) ? -m2 : m2;
                    if (m1 == 0 && m2 == 0) {
                        printf("m1 ve m2 ayni anda 0 olamaz tekrar girin\n");
                    }
                } while (m1 == 0 && m2 == 0);
                printf("Malzeme sicakligi T1 (C): ");
                scanf("%lf", &T1);
                printf("Su sicakligi T2 (C): ");
                scanf("%lf", &T2);

                printf("\n========== DENEY TUTANAGI ==========\n");
                printf("Muhendis : %s\n", ad);
                printf("Sicil No : %s\n", sicil);
                printf("Deney 9  : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C)\n", m1, T1, m2, T2);
                printf("------------------------------------\n");
                deney9(malzemeler, c, &m1, &T1, &m2, &T2);
                sayac++;
                break;
        }
    }

    return 0;
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    int i;
    *maxIndis = 0;
    *minIndis = 0;
    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void deney1(const char **malzeme, double *c, double *m, double *dT) {
    int i, max, min;
    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi\n");
        return;
    }
    for (i = 0; i < 8; i++) {
        *(sonuc + i) = (*m) * (*(c + i)) * (*dT);
        printf("%-10s : Q = %.2f J\n", *(malzeme + i), *(sonuc + i));
    }
    enBuyukEnKucuk(sonuc, 8, &max, &min);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f J)\n", *(malzeme + max), *(sonuc + max));
    printf("En dusuk  : %s (%.2f J)\n", *(malzeme + min), *(sonuc + min));
    if (*dT < 0)
        printf("Yorum: cisim isi verdi\n");
    else if (*dT > 0)
        printf("Yorum: cisim isi aldi\n");
    else
        printf("Yorum: isi alisverisi olmadi\n");
    free(sonuc);
}

void deney2(const char **malzeme, double *c, double *Q, double *m) {
    int i, max, min;
    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi\n");
        return;
    }
    for (i = 0; i < 8; i++) {
        *(sonuc + i) = (*Q) / ((*m) * (*(c + i)));
        printf("%-10s : dT = %.2f C\n", *(malzeme + i), *(sonuc + i));
    }
    enBuyukEnKucuk(sonuc, 8, &max, &min);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f C)\n", *(malzeme + max), *(sonuc + max));
    printf("En dusuk  : %s (%.2f C)\n", *(malzeme + min), *(sonuc + min));
    if (*Q > 0)
        printf("Yorum: ozgul isisi kucuk olan daha cok isindi\n");
    else if (*Q < 0)
        printf("Yorum: cisim sogudu\n");
    else
        printf("Yorum: sicaklik degismedi\n");
    free(sonuc);
}

void deney3(const char **malzeme, double *rho, double *V) {
    int i, max, min;
    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi\n");
        return;
    }
    for (i = 0; i < 8; i++) {
        *(sonuc + i) = (*(rho + i)) * (*V);
        printf("%-10s : m = %.2f kg\n", *(malzeme + i), *(sonuc + i));
    }
    enBuyukEnKucuk(sonuc, 8, &max, &min);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f kg)\n", *(malzeme + max), *(sonuc + max));
    printf("En dusuk  : %s (%.2f kg)\n", *(malzeme + min), *(sonuc + min));
    printf("Yorum: ozkutlesi buyuk olan malzeme daha agirdir\n");
    free(sonuc);
}

void deney4(const char **malzeme, double *rho, double *c, double *V) {
    int i, max, min;
    double kutle;
    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi\n");
        return;
    }
    for (i = 0; i < 8; i++) {
        kutle = (*(rho + i)) * (*V);
        *(sonuc + i) = kutle * (*(c + i));
        printf("%-10s : C = %.2f J/K\n", *(malzeme + i), *(sonuc + i));
    }
    enBuyukEnKucuk(sonuc, 8, &max, &min);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f J/K)\n", *(malzeme + max), *(sonuc + max));
    printf("En dusuk  : %s (%.2f J/K)\n", *(malzeme + min), *(sonuc + min));
    printf("Yorum: sicakligi 1 K artirmak icin gereken isi miktaridir\n");
    free(sonuc);
}

void deney5(const char **malzeme, double *alpha, double *L0, double *dT) {
    int i, max, min;
    double dL, L;
    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi\n");
        return;
    }
    for (i = 0; i < 8; i++) {
        dL = (*L0) * (*(alpha + i)) * (*dT);
        L = (*L0) + dL;
        *(sonuc + i) = dL * 1000.0;
        printf("%-10s : dL = %.2f mm | L = %.6f m\n", *(malzeme + i), *(sonuc + i), L);
    }
    enBuyukEnKucuk(sonuc, 8, &max, &min);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f mm)\n", *(malzeme + max), *(sonuc + max));
    printf("En dusuk  : %s (%.2f mm)\n", *(malzeme + min), *(sonuc + min));
    if (*dT > 0)
        printf("Yorum: cubuklar uzadi\n");
    else if (*dT < 0)
        printf("Yorum: cubuklar kisaldi\n");
    else
        printf("Yorum: boy degismedi\n");
    free(sonuc);
}

void deney6(const char **malzeme, double *alpha, double *V0, double *dT) {
    int i, max, min;
    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi\n");
        return;
    }
    for (i = 0; i < 8; i++) {
        *(sonuc + i) = (*V0) * (3.0 * (*(alpha + i))) * (*dT) * 1000000.0;
        printf("%-10s : dV = %.2f cm3\n", *(malzeme + i), *(sonuc + i));
    }
    enBuyukEnKucuk(sonuc, 8, &max, &min);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f cm3)\n", *(malzeme + max), *(sonuc + max));
    printf("En dusuk  : %s (%.2f cm3)\n", *(malzeme + min), *(sonuc + min));
    if (*dT > 0)
        printf("Yorum: cisimler genlesti\n");
    else if (*dT < 0)
        printf("Yorum: cisimler buzuldu\n");
    else
        printf("Yorum: hacim degismedi\n");
    free(sonuc);
}

void deney7(const char **malzeme, double *k, double *A, double *d, double *T1, double *T2) {
    int i, max, min;
    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi\n");
        return;
    }
    for (i = 0; i < 8; i++) {
        *(sonuc + i) = ((*(k + i)) * (*A) * ((*T1) - (*T2))) / (*d);
        printf("%-10s : P = %.2f W\n", *(malzeme + i), *(sonuc + i));
    }
    enBuyukEnKucuk(sonuc, 8, &max, &min);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f W)\n", *(malzeme + max), *(sonuc + max));
    printf("En dusuk  : %s (%.2f W)\n", *(malzeme + min), *(sonuc + min));
    if (*T1 > *T2)
        printf("Yorum: isi 1. ortamdan 2. ortama akmaktadir\n");
    else if (*T1 < *T2)
        printf("Yorum: isi 2. ortamdan 1. ortama akmaktadir\n");
    else
        printf("Yorum: isi akisi yok\n");
    free(sonuc);
}

void deney8(const char **malzeme, double *c, double *m, double *dT, double *P) {
    int i, max, min, dk;
    double sn;
    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi\n");
        return;
    }
    for (i = 0; i < 8; i++) {
        *(sonuc + i) = ((*m) * (*(c + i)) * (*dT)) / (*P);
        dk = (int)(*(sonuc + i) / 60);
        sn = *(sonuc + i) - (dk * 60);
        printf("%-10s : t = %.2f s (%d dk : %.2f sn)\n", *(malzeme + i), *(sonuc + i), dk, sn);
    }
    enBuyukEnKucuk(sonuc, 8, &max, &min);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f s)\n", *(malzeme + max), *(sonuc + max));
    printf("En dusuk  : %s (%.2f s)\n", *(malzeme + min), *(sonuc + min));
    printf("Yorum: ozgul isisi buyuk olan daha uzun surede isinir\n");
    free(sonuc);
}

void deney9(const char **malzeme, double *c, double *m1, double *T1, double *m2, double *T2) {
    int i, max, min;
    double pay, payda;
    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi\n");
        return;
    }
    for (i = 0; i < 8; i++) {
        pay = (*m1) * (*(c + i)) * (*T1) + (*m2) * C_SU * (*T2);
        payda = (*m1) * (*(c + i)) + (*m2) * C_SU;
        *(sonuc + i) = pay / payda;
        printf("%-10s : T_son = %.2f C\n", *(malzeme + i), *(sonuc + i));
    }
    enBuyukEnKucuk(sonuc, 8, &max, &min);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f C)\n", *(malzeme + max), *(sonuc + max));
    printf("En dusuk  : %s (%.2f C)\n", *(malzeme + min), *(sonuc + min));
    if (*T1 > *T2)
        printf("Yorum: malzeme isi verdi, su isi aldi\n");
    else if (*T1 < *T2)
        printf("Yorum: su isi verdi, malzeme isi aldi\n");
    else
        printf("Yorum: isi alisverisi olmadi\n");
    free(sonuc);
}
