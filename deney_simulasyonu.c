#include <stdio.h>
#include <stdlib.h>

#define C_SU 4186.0

void tamponTemizle(void) {
    int ch = getchar();
    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }
}

void satirSonuSil(char *s) {
    while (*s != '\0' && *s != '\n' && *s != '\r') {
        s++;
    }
    if (*s == '\0') {
        tamponTemizle();
    } else {
        *s = '\0';
    }
}

void girisBittiyseCik(int okunan) {
    if (okunan == EOF) {
        printf("\nGiris sonlandi, program kapatiliyor.\n");
        exit(0);
    }
}

double mutlakDeger(double x) {
    return (x < 0.0) ? -x : x;
}

double sayiOku(char *mesaj) {
    double x = 0.0;
    char son = ' ';
    int okunan;
    while (1) {
        printf("%s", mesaj);
        okunan = scanf("%lf%c", &x, &son);
        girisBittiyseCik(okunan);
        if (okunan == 2 && son == '\n') {
            return x;
        }
        printf("Uyari: Gecersiz giris! Sayi giriniz (ondalik icin nokta: 2.5).\n");
        tamponTemizle();
    }
}

double pozitifOku(char *mesaj) {
    double ham = sayiOku(mesaj);
    printf("%s", (ham < 0.0) ? "Uyari: Negatif deger girildi, mutlak degeri alindi.\n" : "");
    return mutlakDeger(ham);
}

double sifirOlmayanOku(char *mesaj, char *buyukluk) {
    double x = pozitifOku(mesaj);
    while (x == 0.0) {
        printf("Uyari: %s sifir olamaz! Tekrar giriniz.\n", buyukluk);
        x = pozitifOku(mesaj);
    }
    return x;
}

double *sonucDizisiAyir(void) {
    double *p = (double *)malloc(8 * sizeof(double));
    if (p == NULL) {
        printf("Hata: Bellek ayrilamadi.\n");
    }
    return p;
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

void tutanakBaslik(char *ad, char *sicil) {
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", ad);
    printf("Sicil No : %s\n", sicil);
}

void sonucYazdir(const char **malz, double *sonuclar, char *birim) {
    int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("------------------------------------\n");
    printf("En yuksek : %-10s (%.2f %s)\n", *(malz + maxI), *(sonuclar + maxI), birim);
    printf("En dusuk  : %-10s (%.2f %s)\n", *(malz + minI), *(sonuclar + minI), birim);
}

void yorumYaz(double deger, char *pozitifse, char *negatifse, char *sifirsa) {
    if (deger > 0.0) printf("Yorum     : %s\n", pozitifse);
    else if (deger < 0.0) printf("Yorum     : %s\n", negatifse);
    else printf("Yorum     : %s\n", sifirsa);
}

void menuYazdir(void) {
    const char *deneyAdlari[9] = {"Isi Miktari", "Sicaklik Degisimi", "Kutle Olcum", "Isi Sigasi", "Boyca Uzama",
                                  "Hacimce Genlesme", "Isi Iletimi", "Isitici Suresi", "Isil Denge (Kalorimetre)"};
    int i;
    printf("\n=========== DENEY MENUSU ===========\n");
    for (i = 0; i < 9; i++) {
        printf("%d. %s Deneyi\n", i + 1, *(deneyAdlari + i));
    }
    printf("0. Cikis\n");
    printf("====================================\n");
}

void deney1_Isi_Miktari(char *ad, char *sicil, const char **malz, double *c, double *m, double *dT) {
    int i;
    double *sonuclar = sonucDizisiAyir();
    if (sonuclar == NULL) return;
    tutanakBaslik(ad, sicil);
    printf("Deney 1  : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", *m, *dT);
    printf("------------------------------------\n");
    for (i = 0; i < 8; i++) {
        *(sonuclar + i) = (*m) * (*(c + i)) * (*dT);
        printf("%-10s : Q = %10.2f J\n", *(malz + i), *(sonuclar + i));
    }
    sonucYazdir(malz, sonuclar, "J");
    yorumYaz(*dT, "dT pozitif oldugu icin cisim isi aldi.", "dT negatif oldugu icin cisim isi verdi.",
             "Sicaklik degisimi sifir, isi alisverisi olmadi.");
    free(sonuclar);
    sonuclar = NULL;
}

void deney2_Sicaklik_Degisimi(char *ad, char *sicil, const char **malz, double *c, double *Q, double *m) {
    int i;
    double *sonuclar = sonucDizisiAyir();
    if (sonuclar == NULL) return;
    tutanakBaslik(ad, sicil);
    printf("Deney 2  : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", *Q, *m);
    printf("------------------------------------\n");
    for (i = 0; i < 8; i++) {
        *(sonuclar + i) = (*Q) / ((*m) * (*(c + i)));
        printf("%-10s : dT = %8.2f C\n", *(malz + i), *(sonuclar + i));
    }
    sonucYazdir(malz, sonuclar, "C");
    yorumYaz(*Q, "Ozgul isisi dusuk malzemeler daha cok isindi.",
             "Isi cekildigi icin ozgul isisi dusuk malzemeler daha cok sogudu.",
             "Isi sifir oldugu icin sicaklik degismedi.");
    free(sonuclar);
    sonuclar = NULL;
}

void deney3_Kutle_Olcum(char *ad, char *sicil, const char **malz, double *rho, double *V) {
    int i;
    double *sonuclar = sonucDizisiAyir();
    if (sonuclar == NULL) return;
    tutanakBaslik(ad, sicil);
    printf("Deney 3  : Kutle Olcumu (V = %.4f m^3)\n", *V);
    printf("------------------------------------\n");
    for (i = 0; i < 8; i++) {
        *(sonuclar + i) = (*(rho + i)) * (*V);
        printf("%-10s : m = %10.2f kg\n", *(malz + i), *(sonuclar + i));
    }
    sonucYazdir(malz, sonuclar, "kg");
    printf("Yorum     : Ayni hacimde ozkutlesi buyuk malzeme daha agirdir.\n");
    free(sonuclar);
    sonuclar = NULL;
}

void deney4_Isi_Sigasi(char *ad, char *sicil, const char **malz, double *rho, double *c, double *V) {
    int i;
    double kutle;
    double *sonuclar = sonucDizisiAyir();
    if (sonuclar == NULL) return;
    tutanakBaslik(ad, sicil);
    printf("Deney 4  : Isi Sigasi (V = %.4f m^3)\n", *V);
    printf("------------------------------------\n");
    for (i = 0; i < 8; i++) {
        kutle = (*(rho + i)) * (*V);
        *(sonuclar + i) = kutle * (*(c + i));
        printf("%-10s : C = %11.2f J/K  (m = %.2f kg)\n", *(malz + i), *(sonuclar + i), kutle);
    }
    sonucYazdir(malz, sonuclar, "J/K");
    printf("Yorum     : Isi sigasi buyuk malzemenin sicakligini 1 K artirmak daha zordur.\n");
    free(sonuclar);
    sonuclar = NULL;
}

void deney5_Boyca_Uzama(char *ad, char *sicil, const char **malz, double *alfa, double *L0, double *dT) {
    int i;
    double dL;
    double *sonuclar = sonucDizisiAyir();
    if (sonuclar == NULL) return;
    tutanakBaslik(ad, sicil);
    printf("Deney 5  : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", *L0, *dT);
    printf("------------------------------------\n");
    for (i = 0; i < 8; i++) {
        dL = (*L0) * (*(alfa + i)) * (*dT);
        *(sonuclar + i) = dL * 1000.0;
        printf("%-10s : dL = %8.2f mm | L = %.6f m\n", *(malz + i), *(sonuclar + i), (*L0) + dL);
    }
    sonucYazdir(malz, sonuclar, "mm");
    yorumYaz(*dT, "Uzama katsayisi buyuk malzeme daha cok uzadi.",
             "Sicaklik dustugu icin cubuklarda kisalma (buzulme) oldu.",
             "Sicaklik degismedigi icin boy sabit kaldi.");
    free(sonuclar);
    sonuclar = NULL;
}

void deney6_Hacimce_Genlesme(char *ad, char *sicil, const char **malz, double *alfa, double *V0, double *dT) {
    int i;
    double *sonuclar = sonucDizisiAyir();
    if (sonuclar == NULL) return;
    tutanakBaslik(ad, sicil);
    printf("Deney 6  : Hacimce Genlesme (V0 = %.4f m^3, dT = %.2f C)\n", *V0, *dT);
    printf("------------------------------------\n");
    for (i = 0; i < 8; i++) {
        *(sonuclar + i) = (*V0) * (3.0 * (*(alfa + i))) * (*dT) * 1000000.0;
        printf("%-10s : dV = %10.2f cm^3\n", *(malz + i), *(sonuclar + i));
    }
    sonucYazdir(malz, sonuclar, "cm^3");
    yorumYaz(*dT, "Hacim artisi 3*alfa katsayisiyla orantilidir.", "Soguma nedeniyle hacimce buzulme goruldu.",
             "Sicaklik degisimi sifir, hacim degismedi.");
    free(sonuclar);
    sonuclar = NULL;
}

void deney7_Isi_Iletimi(char *ad, char *sicil, const char **malz, double *k, double *A, double *d, double *T1, double *T2) {
    int i;
    double *sonuclar = sonucDizisiAyir();
    if (sonuclar == NULL) return;
    tutanakBaslik(ad, sicil);
    printf("Deney 7  : Isi Iletimi (A = %.2f m^2, d = %.3f m, T1 = %.2f C, T2 = %.2f C)\n", *A, *d, *T1, *T2);
    printf("------------------------------------\n");
    for (i = 0; i < 8; i++) {
        *(sonuclar + i) = (*(k + i)) * (*A) * ((*T1) - (*T2)) / (*d);
        printf("%-10s : P = %11.2f W\n", *(malz + i), *(sonuclar + i));
    }
    sonucYazdir(malz, sonuclar, "W");
    yorumYaz(*T1 - *T2, "Isi T1'den T2'ye aktarildi; metaller camdan cok daha hizli iletti.",
             "T2 > T1 oldugu icin isi ters yonde akti.", "Sicaklik farki sifir oldugundan isi iletimi olmadi.");
    free(sonuclar);
    sonuclar = NULL;
}

void deney8_Isitici_Suresi(char *ad, char *sicil, const char **malz, double *c, double *m, double *dT, double *P) {
    int i, dk;
    double t, sn;
    double *sonuclar = sonucDizisiAyir();
    if (sonuclar == NULL) return;
    tutanakBaslik(ad, sicil);
    printf("Deney 8  : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", *m, *dT, *P);
    printf("------------------------------------\n");
    for (i = 0; i < 8; i++) {
        t = ((*m) * (*(c + i)) * (*dT)) / (*P);
        dk = (int)(t / 60.0);
        sn = t - dk * 60.0;
        *(sonuclar + i) = t;
        printf("%-10s : t = %9.2f s  (%d dk : %05.2f sn)\n", *(malz + i), *(sonuclar + i), dk, sn);
    }
    sonucYazdir(malz, sonuclar, "s");
    printf("Yorum     : Ozgul isisi yuksek malzemelerin isinmasi daha uzun surdu.\n");
    free(sonuclar);
    sonuclar = NULL;
}

void deney9_Isil_Denge(char *ad, char *sicil, const char **malz, double *c, double *m1, double *T1, double *m2, double *T2) {
    int i;
    double pay, payda;
    double *sonuclar = sonucDizisiAyir();
    if (sonuclar == NULL) return;
    tutanakBaslik(ad, sicil);
    printf("Deney 9  : Isil Denge (Kalorimetre) (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C)\n", *m1, *T1, *m2, *T2);
    printf("------------------------------------\n");
    for (i = 0; i < 8; i++) {
        pay = (*m1) * (*(c + i)) * (*T1) + (*m2) * C_SU * (*T2);
        payda = (*m1) * (*(c + i)) + (*m2) * C_SU;
        *(sonuclar + i) = pay / payda;
        printf("%-10s : T_son = %7.2f C\n", *(malz + i), *(sonuclar + i));
    }
    sonucYazdir(malz, sonuclar, "C");
    yorumYaz(*T1 - *T2, "Malzeme isi verdi, su isi aldi.", "Su isi verdi, malzeme isi aldi.", "Isi alisverisi olmadi.");
    free(sonuclar);
    sonuclar = NULL;
}

int main(void) {
    const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"};
    double ozgulIsi[8] = {900, 385, 450, 235, 129, 128, 523, 840};
    double ozkutle[8] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    double uzamaKatsayisi[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double isiIletkenligi[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};

    char muhendisAdi[80] = "";
    char KimlikNo[40] = "";
    int secim = 0, okunan, deneySayisi = 0;
    char son = ' ';
    double m, dT, Q, V, L0, A, d, T1, T2, P, m1, m2;

    printf("=== MALZEME LABORATUVARI ISIL DENEY SIMULASYONU ===\n");
    printf("Muhendis Ad Soyad : ");
    if (fgets(muhendisAdi, sizeof(muhendisAdi), stdin) != NULL) {
        satirSonuSil(muhendisAdi);
    }
    printf("Sicil Numarasi    : ");
    if (fgets(KimlikNo, sizeof(KimlikNo), stdin) != NULL) {
        satirSonuSil(KimlikNo);
    }

    while (1) {
        menuYazdir();
        printf("Seciminiz (0-9): ");
        okunan = scanf("%d%c", &secim, &son);
        girisBittiyseCik(okunan);
        if (okunan != 2 || son != '\n') {
            printf("Uyari: Gecersiz giris! 0-9 arasi tam sayi giriniz.\n");
            tamponTemizle();
            continue;
        }
        if (secim < 0 || secim > 9) {
            printf("Uyari: Menu disi secim (%d)! Lutfen 0-9 arasi seciniz.\n", secim);
            continue;
        }
        if (secim == 0) {
            printf("\n=========== OTURUM OZETI ===========\n");
            printf("Muhendis            : %s (%s)\n", muhendisAdi, KimlikNo);
            printf("Yapilan Deney Sayisi: %d\n", deneySayisi);
            printf("Program sonlandirildi.\n");
            printf("====================================\n");
            break;
        }

        switch (secim) {
            case 1:
                m = pozitifOku("Kutle m (kg): ");
                dT = sayiOku("Sicaklik degisimi dT (C): ");
                deney1_Isi_Miktari(muhendisAdi, KimlikNo, malzemeler, ozgulIsi, &m, &dT);
                break;
            case 2:
                Q = sayiOku("Verilen isi Q (J): ");
                m = sifirOlmayanOku("Kutle m (kg): ", "Kutle");
                deney2_Sicaklik_Degisimi(muhendisAdi, KimlikNo, malzemeler, ozgulIsi, &Q, &m);
                break;
            case 3:
                V = pozitifOku("Hacim V (m^3): ");
                deney3_Kutle_Olcum(muhendisAdi, KimlikNo, malzemeler, ozkutle, &V);
                break;
            case 4:
                V = pozitifOku("Hacim V (m^3): ");
                deney4_Isi_Sigasi(muhendisAdi, KimlikNo, malzemeler, ozkutle, ozgulIsi, &V);
                break;
            case 5:
                L0 = pozitifOku("Ilk boy L0 (m): ");
                dT = sayiOku("Sicaklik degisimi dT (C): ");
                deney5_Boyca_Uzama(muhendisAdi, KimlikNo, malzemeler, uzamaKatsayisi, &L0, &dT);
                break;
            case 6:
                V = pozitifOku("Ilk hacim V0 (m^3): ");
                dT = sayiOku("Sicaklik degisimi dT (C): ");
                deney6_Hacimce_Genlesme(muhendisAdi, KimlikNo, malzemeler, uzamaKatsayisi, &V, &dT);
                break;
            case 7:
                A = pozitifOku("Levha alani A (m^2): ");
                d = sifirOlmayanOku("Kalinlik d (m): ", "Kalinlik");
                T1 = sayiOku("Sicak taraf T1 (C): ");
                T2 = sayiOku("Soguk taraf T2 (C): ");
                deney7_Isi_Iletimi(muhendisAdi, KimlikNo, malzemeler, isiIletkenligi, &A, &d, &T1, &T2);
                break;
            case 8:
                m = pozitifOku("Kutle m (kg): ");
                dT = sayiOku("Sicaklik artisi dT (C): ");
                while (dT < 0.0) {
                    printf("Uyari: Isitici sogutma yapamaz (dT >= 0 olmali)! Tekrar giriniz.\n");
                    dT = sayiOku("Sicaklik artisi dT (C): ");
                }
                P = sifirOlmayanOku("Isitici gucu P (W): ", "Guc");
                deney8_Isitici_Suresi(muhendisAdi, KimlikNo, malzemeler, ozgulIsi, &m, &dT, &P);
                break;
            case 9:
                m1 = pozitifOku("Malzeme kutlesi m1 (kg): ");
                T1 = sayiOku("Malzeme sicakligi T1 (C): ");
                m2 = pozitifOku("Su kutlesi m2 (kg): ");
                T2 = sayiOku("Su sicakligi T2 (C): ");
                while (m1 == 0.0 && m2 == 0.0) {
                    printf("Uyari: m1 ve m2 ayni anda sifir olamaz! Ikisini de tekrar giriniz.\n");
                    m1 = pozitifOku("Malzeme kutlesi m1 (kg): ");
                    m2 = pozitifOku("Su kutlesi m2 (kg): ");
                }
                deney9_Isil_Denge(muhendisAdi, KimlikNo, malzemeler, ozgulIsi, &m1, &T1, &m2, &T2);
                break;
        }
        deneySayisi++;
    }

    return 0;
}
