/*
 * ====================================================================
 *  ALGORİTMALAR VE PROGRAMLAMA - PROJE ÖDEVİ (2026-2027 Güz)
 *  Isıl Deney Laboratuvarı Simülasyonu
 *  Öğrenci: Bartu Çağlayan - 25360859089 (bireysel çalışma)
 * ====================================================================
 *  Ödevin Bölüm 3 kuralları bu dosyada şöyle uygulanır:
 *   - struct kullanılmaz; malzeme bilgileri aynı indisli paralel dizilerde tutulur.
 *   - Dizi elemanlarına yalnızca pointer aritmetiği ile erişilir: *(dizi + i)
 *     (köşeli parantez yalnızca dizi TANIMLARINDA kullanılır).
 *   - Her deney 8 elemanlı sonuç dizisini malloc ile ayırır, NULL kontrolü yapar,
 *     yazdırma bittikten sonra free ile serbest bırakır.
 *   - Negatif olamayan büyüklükler ternary operatör (?:) ile mutlak değere
 *     çevrilir (bu iş için if / abs / fabs kullanılmaz).
 *  Yapay zekâ: Bu kod Anthropic Claude ile yazılmıştır (ayrıntı: README, rapor 1.3).
 *  Derleme:  gcc -Wall -Wextra -std=c99 -o deney_simulasyonu deney_simulasyonu.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>      /* yalnızca isfinite() için; fabs KULLANILMAZ */

#ifdef _WIN32
#include <windows.h>   /* konsolu UTF-8'e almak için (Türkçe karakterler, Δ, °) */
#endif

/* ------------------------------ Sabitler ------------------------------ */
#define MALZEME_SAYISI   8
#define DENEY_SAYISI     9
#define C_SU             4186.0  /* suyun özgül ısısı (J/kg·K) */
#define METIN_BOYUTU     64      /* ad, sicil no ve giriş satırı tamponlarının boyutu */
#define ETIKET_GENISLIGI 10      /* "Alüminyum", "En yüksek" gibi etiketlerin sütun genişliği */
#define CIZGI_UZUNLUGU   52
#define SAYI_METNI       32      /* bir girdi değerini metne çevirirken kullanılan tampon */

/* ------------------------- Fonksiyon prototipleri ------------------------- */

/* Klavyeden giriş */
void   satirOku(char *tampon, int boyut);
void   okuMetin(const char *mesaj, char *hedef, int boyut);
double okuSayi(const char *mesaj);
int    okuTamSayi(const char *mesaj);
double mutlakDeger(double x);
double okuPozitif(const char *mesaj);
double okuSifirdanBuyuk(const char *mesaj, const char *uyari);
double okuNegatifOlmayan(const char *mesaj, const char *uyari);

/* Ekran çıktısı */
int    ekranGenisligi(const char *metin);
void   etiketYaz(const char *etiket);
void   girinti(void);
void   cizgiCek(void);
int    sayiGenisligi(const double *sayilar, int n, int basamak);
const char *sayiMetni(double x, char *tampon, int boyut);
void   tutanakBasligi(const char *muhendis, const char *sicil, int deneyNo,
                      const char *deneyAdi, const char *girdiler);
void   sonuclariYazdir(const char **ad, const double *sonuclar, int n,
                       const char *sembol, const char *birim);
void   enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);
void   enBuyukEnKucukYazdir(const char **ad, const double *sonuclar, int n,
                            const char *birim);

/* Menü ve oturum */
void   menuYazdir(const char **deneyAdlari);
int    menuSecimiAl(void);
void   devamIcinEnter(void);
void   oturumOzeti(const char *muhendis, const char **deneyAdlari,
                   const int *deneySayaci, int toplam);

/* Hesap fonksiyonları: malzeme dizileri ve kullanıcı değerleri pointer olarak gelir,
   sonuçlar malloc ile ayrılmış 'sonuclar' dizisine yazılır. */
void isiMiktariHesapla(const double *c, const double *m, const double *dT,
                       double *sonuclar, int n);
void sicaklikDegisimiHesapla(const double *c, const double *Q, const double *m,
                             double *sonuclar, int n);
void kutleHesapla(const double *rho, const double *V, double *sonuclar, int n);
void isiSigasiHesapla(const double *rho, const double *c, const double *V,
                      double *kutleler, double *sonuclar, int n);
void boycaUzamaHesapla(const double *alfa, const double *L0, const double *dT,
                       double *sonuclar, int n);
void hacimceGenlesmeHesapla(const double *alfa, const double *V0, const double *dT,
                            double *sonuclar, int n);
void isiIletimiHesapla(const double *k, const double *A, const double *d,
                       const double *T1, const double *T2, double *sonuclar, int n);
void isiticiSuresiHesapla(const double *c, const double *m, const double *dT,
                          const double *P, double *sonuclar, int n);
void isilDengeHesapla(const double *c, const double *m1, const double *T1,
                      const double *m2, const double *T2, double *sonuclar, int n);

/* Deneyler: girdileri alır, hesap fonksiyonunu çağırır, tutanağı yazdırır.
   Deney tamamlanırsa 1, yapılamazsa (ör. bellek ayrılamadı) 0 döndürür. */
int deney1_IsiMiktari(const char *muhendis, const char *sicil,
                      const char **ad, const double *c);
int deney2_SicaklikDegisimi(const char *muhendis, const char *sicil,
                            const char **ad, const double *c);
int deney3_KutleOlcum(const char *muhendis, const char *sicil,
                      const char **ad, const double *rho);
int deney4_IsiSigasi(const char *muhendis, const char *sicil,
                     const char **ad, const double *rho, const double *c);
int deney5_BoycaUzama(const char *muhendis, const char *sicil,
                      const char **ad, const double *alfa);
int deney6_HacimceGenlesme(const char *muhendis, const char *sicil,
                           const char **ad, const double *alfa);
int deney7_IsiIletimi(const char *muhendis, const char *sicil,
                      const char **ad, const double *k);
int deney8_IsiticiSuresi(const char *muhendis, const char *sicil,
                         const char **ad, const double *c);
int deney9_IsilDenge(const char *muhendis, const char *sicil,
                     const char **ad, const double *c);


/* ====================================================================
 *  ANA PROGRAM
 *  Akış: mühendis bilgisi -> menü -> deney seçimi -> değer girişi ->
 *        8 malzemede hesaplama -> tutanak + en yüksek/en düşük -> menü
 * ==================================================================== */
int main(void)
{
    /* Bölüm 2.0'daki malzeme verileri. Sıra korunur: 0 = Alüminyum ... 7 = Cam */
    const char *malzemeler[MALZEME_SAYISI] = {
        "Alüminyum", "Bakır", "Demir", "Gümüş",
        "Altın", "Kurşun", "Titanyum", "Cam"
    };
    const double ozgulIsi[MALZEME_SAYISI] =        /* c (J/kg·K) */
        { 900, 385, 450, 235, 129, 128, 523, 840 };
    const double ozkutle[MALZEME_SAYISI] =         /* ρ (kg/m³) */
        { 2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500 };
    const double uzamaKatsayisi[MALZEME_SAYISI] =  /* α (1/K) */
        { 23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6 };
    const double isiIletkenligi[MALZEME_SAYISI] =  /* k (W/m·K) */
        { 237, 401, 80, 429, 318, 35, 22, 1.0 };

    const char *deneyAdlari[DENEY_SAYISI] = {
        "Isı Miktarı", "Sıcaklık Değişimi", "Kütle Ölçüm", "Isı Sığası",
        "Boyca Uzama", "Hacimce Genleşme", "Isı İletimi", "Isıtıcı Süresi",
        "Isıl Denge (Kalorimetre)"
    };

    char muhendis[METIN_BOYUTU];
    char sicil[METIN_BOYUTU];
    int  deneySayaci[DENEY_SAYISI + 1] = { 0 };  /* *(deneySayaci + k): k. deney kaç kez yapıldı */
    int  toplamDeney = 0;
    int  secim;
    int  tamamlandi;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    printf("====================================================\n");
    printf("         ISIL DENEY LABORATUVARI SİMÜLASYONU\n");
    printf("====================================================\n");
    okuMetin("Mühendisin adı soyadı      : ", muhendis, METIN_BOYUTU);
    okuMetin("Laboratuvar sicil numarası : ", sicil, METIN_BOYUTU);
    printf("\nHoş geldiniz, %s. Laboratuvarda 8 malzeme deneye hazır.\n", muhendis);

    do {
        menuYazdir(deneyAdlari);
        secim = menuSecimiAl();
        tamamlandi = 0;

        switch (secim) {
        case 1: tamamlandi = deney1_IsiMiktari(muhendis, sicil, malzemeler, ozgulIsi);             break;
        case 2: tamamlandi = deney2_SicaklikDegisimi(muhendis, sicil, malzemeler, ozgulIsi);       break;
        case 3: tamamlandi = deney3_KutleOlcum(muhendis, sicil, malzemeler, ozkutle);              break;
        case 4: tamamlandi = deney4_IsiSigasi(muhendis, sicil, malzemeler, ozkutle, ozgulIsi);     break;
        case 5: tamamlandi = deney5_BoycaUzama(muhendis, sicil, malzemeler, uzamaKatsayisi);       break;
        case 6: tamamlandi = deney6_HacimceGenlesme(muhendis, sicil, malzemeler, uzamaKatsayisi);  break;
        case 7: tamamlandi = deney7_IsiIletimi(muhendis, sicil, malzemeler, isiIletkenligi);       break;
        case 8: tamamlandi = deney8_IsiticiSuresi(muhendis, sicil, malzemeler, ozgulIsi);          break;
        case 9: tamamlandi = deney9_IsilDenge(muhendis, sicil, malzemeler, ozgulIsi);              break;
        default: break;   /* 0: çıkış */
        }

        if (tamamlandi) {
            toplamDeney++;
            (*(deneySayaci + secim))++;
        }
        if (secim != 0)
            devamIcinEnter();
    } while (secim != 0);

    oturumOzeti(muhendis, deneyAdlari, deneySayaci, toplamDeney);
    return 0;
}


/* ====================================================================
 *  KLAVYEDEN GİRİŞ
 * ==================================================================== */

/* Bir satır okur ve sondaki '\n' karakterini siler.
   Satır tampona sığmazsa artan kısım atılır; giriş biterse (EOF) program kapanır. */
void satirOku(char *tampon, int boyut)
{
    int ch;

    if (fgets(tampon, boyut, stdin) == NULL) {
        printf("\nGiriş sona erdi, program kapatılıyor.\n");
        exit(0);
    }
    if (strchr(tampon, '\n') == NULL) {            /* satırın tamamı sığmadı */
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;                                       /* kalan karakterleri at */
    }
    *(tampon + strcspn(tampon, "\r\n")) = '\0';
}

/* Boş bırakılamayan bir metin okur (ad soyad, sicil no). Boşluk içerebilir. */
void okuMetin(const char *mesaj, char *hedef, int boyut)
{
    do {
        printf("%s", mesaj);
        satirOku(hedef, boyut);
        if (*hedef == '\0')
            printf("  ! Bu alan boş bırakılamaz.\n");
    } while (*hedef == '\0');
}

/* Bir ondalık sayı okur; harf gibi geçersiz girişlerde uyarıp yeniden ister.
   Türkçe alışkanlıkla yazılan virgül (2,5) noktaya (2.5) çevrilir. */
double okuSayi(const char *mesaj)
{
    char satir[METIN_BOYUTU];
    char *p;
    char *son;
    double deger;

    while (1) {
        printf("%s", mesaj);
        satirOku(satir, METIN_BOYUTU);

        for (p = satir; *p != '\0'; p++)
            if (*p == ',')
                *p = '.';

        deger = strtod(satir, &son);          /* son: sayının bittiği yer */
        while (isspace((unsigned char)*son))
            son++;

        /* sayı okunmuş olmalı, arkasında başka karakter kalmamalı */
        if (son != satir && *son == '\0' && isfinite(deger))
            return deger;

        printf("  ! Geçersiz giriş. Lütfen bir sayı girin (örn. 2.5).\n");
    }
}

/* Bir tam sayı okur (menü seçimi için). */
int okuTamSayi(const char *mesaj)
{
    char satir[METIN_BOYUTU];
    char *son;
    long deger;

    while (1) {
        printf("%s", mesaj);
        satirOku(satir, METIN_BOYUTU);

        deger = strtol(satir, &son, 10);
        while (isspace((unsigned char)*son))
            son++;

        if (son != satir && *son == '\0')
            return (int)deger;

        printf("  ! Geçersiz giriş. Lütfen bir tam sayı girin.\n");
    }
}

/* Mutlak değer: ödev gereği yalnızca ternary operatör ile (if / abs / fabs yasak). */
double mutlakDeger(double x)
{
    return (x < 0) ? -x : x;
}

/* Negatif olamayan büyüklükleri okur (kütle, uzunluk, alan, hacim, kalınlık, güç).
   Negatif girilirse ternary ile mutlak değeri alınır ve kullanıcıya bildirilir. */
double okuPozitif(const char *mesaj)
{
    double girilen = okuSayi(mesaj);
    double deger   = mutlakDeger(girilen);

    printf("%s", (girilen < 0) ? "  ! Bu büyüklük negatif olamaz; mutlak değeri alındı.\n" : "");
    return deger;
}

/* Paydada kullanılan büyüklükler için (Deney 2'de m, Deney 7'de d, Deney 8'de P).
   Önce mutlak değer alınır; sonuç sıfırsa sıfıra bölmeyi önlemek için yeniden istenir. */
double okuSifirdanBuyuk(const char *mesaj, const char *uyari)
{
    double deger;

    while (1) {
        deger = okuPozitif(mesaj);
        if (deger != 0.0)
            return deger;
        printf("  ! %s\n", uyari);
    }
}

/* Negatif girilmesi anlamsız olan ama mutlak değeri de ALINMAYAN değerler için
   (Deney 8'de ΔT: ısıtıcı soğutma yapamaz). Negatifse uyarıp yeniden ister. */
double okuNegatifOlmayan(const char *mesaj, const char *uyari)
{
    double deger;

    while (1) {
        deger = okuSayi(mesaj);
        if (deger >= 0.0)
            return deger;
        printf("  ! %s\n", uyari);
    }
}


/* ====================================================================
 *  EKRAN ÇIKTISI
 * ==================================================================== */

/* UTF-8 bir metnin ekranda kaç karakter yer kapladığını bulur.
   'ü', 'ş', 'Δ' gibi karakterler bellekte birden fazla bayt tutar. printf'in
   %-10s biçimi baytları saydığı için bu harfler hizayı kaydırır. Bir karakterin
   devam baytları 10xxxxxx biçimindedir; bunlar sayılmayınca gerçek uzunluk bulunur. */
int ekranGenisligi(const char *metin)
{
    int n = 0;

    while (*metin != '\0') {
        n += (((unsigned char)*metin & 0xC0) != 0x80);
        metin++;
    }
    return n;
}

/* "Etiket     : " yazar; tüm satırlarda iki nokta üst üsteler alt alta gelir. */
void etiketYaz(const char *etiket)
{
    int bosluk = ETIKET_GENISLIGI - ekranGenisligi(etiket);

    printf("%s", etiket);
    while (bosluk-- > 0)
        putchar(' ');
    printf(" : ");
}

/* Etiketsiz devam satırlarını etiket sütunu kadar içeriden başlatır. */
void girinti(void)
{
    printf("%*s", ETIKET_GENISLIGI + 3, "");
}

void cizgiCek(void)
{
    int i;

    for (i = 0; i < CIZGI_UZUNLUGU; i++)
        putchar('-');
    putchar('\n');
}

/* Sayılar 'basamak' ondalıkla yazıldığında en uzun olanın karakter sayısı.
   Sonuçları sağa yaslayıp ondalık noktalarını alt alta getirmek için kullanılır. */
int sayiGenisligi(const double *sayilar, int n, int basamak)
{
    int i, uzunluk, enUzun = 0;

    for (i = 0; i < n; i++) {
        uzunluk = snprintf(NULL, 0, "%.*f", basamak, *(sayilar + i));
        enUzun = (uzunluk > enUzun) ? uzunluk : enUzun;
    }
    return enUzun;
}

/* Bir girdi değerini tutanakta gösterilecek metne çevirir.
   Normal değerler 2 ondalıkla yazılır. 0.01'den küçük değerler (ör. V = 0.0005 m³)
   "0.00" görünüp kaybolmasın diye kısa bilimsel biçimde (%g) yazılır. */
const char *sayiMetni(double x, char *tampon, int boyut)
{
    double buyukluk = mutlakDeger(x);

    if (buyukluk != 0.0 && buyukluk < 0.01)
        snprintf(tampon, boyut, "%g", x);
    else
        snprintf(tampon, boyut, "%.2f", x);
    return tampon;
}

/* Her deney çıktısının başındaki "deney tutanağı" başlığı. */
void tutanakBasligi(const char *muhendis, const char *sicil, int deneyNo,
                    const char *deneyAdi, const char *girdiler)
{
    char etiket[16];

    printf("\n================== DENEY TUTANAĞI ==================\n");
    etiketYaz("Mühendis");
    printf("%s\n", muhendis);
    etiketYaz("Sicil No");
    printf("%s\n", sicil);
    snprintf(etiket, sizeof etiket, "Deney %d", deneyNo);
    etiketYaz(etiket);
    printf("%s Deneyi\n", deneyAdi);
    etiketYaz("Girdiler");
    printf("%s\n", girdiler);
    cizgiCek();
}

/* 8 malzemenin sonucunu "Alüminyum  : Q = 9000.00 J" biçiminde alt alta yazar. */
void sonuclariYazdir(const char **ad, const double *sonuclar, int n,
                     const char *sembol, const char *birim)
{
    int i;
    int genislik = sayiGenisligi(sonuclar, n, 2);

    for (i = 0; i < n; i++) {
        etiketYaz(*(ad + i));
        printf("%s = %*.2f %s\n", sembol, genislik, *(sonuclar + i), birim);
    }
}

/* En büyük ve en küçük sonucu veren malzemenin indisini bulur.
   - Karşılaştırma işaretli değerlerle yapılır (-1280, -9000'den büyüktür).
   - Yalnızca KESİN büyük/küçükte (> / <) güncellendiği için eşitlikte
     indisi küçük olan malzeme kalır. */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis)
{
    int i;

    *maxIndis = 0;
    *minIndis = 0;
    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis))
            *maxIndis = i;
        if (*(sonuclar + i) < *(sonuclar + *minIndis))
            *minIndis = i;
    }
}

/* Tüm deneylerin ortak "En yüksek / En düşük" satırları. */
void enBuyukEnKucukYazdir(const char **ad, const double *sonuclar, int n,
                          const char *birim)
{
    int maxIndis, minIndis;

    enBuyukEnKucuk(sonuclar, n, &maxIndis, &minIndis);
    etiketYaz("En yüksek");
    printf("%s (%.2f %s)\n", *(ad + maxIndis), *(sonuclar + maxIndis), birim);
    etiketYaz("En düşük");
    printf("%s (%.2f %s)\n", *(ad + minIndis), *(sonuclar + minIndis), birim);
}


/* ====================================================================
 *  MENÜ VE OTURUM
 * ==================================================================== */

void menuYazdir(const char **deneyAdlari)
{
    int i;

    printf("\n=================== DENEY MENÜSÜ ===================\n");
    for (i = 0; i < DENEY_SAYISI; i++)
        printf("  %d. %s Deneyi\n", i + 1, *(deneyAdlari + i));
    printf("  0. Çıkış (oturum özeti)\n");
    cizgiCek();
}

/* Menü dışı seçimde (örn. 12 veya -3) uyarıp yeniden ister. */
int menuSecimiAl(void)
{
    int secim;

    while (1) {
        secim = okuTamSayi("Seçiminiz (0-9): ");
        if (secim >= 0 && secim <= DENEY_SAYISI)
            return secim;
        printf("  ! Menüde %d numaralı seçenek yok. 0 ile %d arasında bir sayı girin.\n",
               secim, DENEY_SAYISI);
    }
}

void devamIcinEnter(void)
{
    char tampon[METIN_BOYUTU];

    printf("\nMenüye dönmek için Enter'a basın...");
    satirOku(tampon, METIN_BOYUTU);
}

/* "0" ile çıkışta yazdırılan kısa özet. */
void oturumOzeti(const char *muhendis, const char **deneyAdlari,
                 const int *deneySayaci, int toplam)
{
    int i;

    printf("\n=================== OTURUM ÖZETİ ===================\n");
    etiketYaz("Mühendis");
    printf("%s\n", muhendis);
    etiketYaz("Toplam");
    printf("%d deney yapıldı\n", toplam);
    for (i = 1; i <= DENEY_SAYISI; i++)
        if (*(deneySayaci + i) > 0)
            printf("  - %s Deneyi: %d kez\n", *(deneyAdlari + i - 1), *(deneySayaci + i));
    cizgiCek();
    printf("Laboratuvar oturumu kapatıldı. İyi çalışmalar!\n");
}


/* ====================================================================
 *  DENEY 1 - ISI MİKTARI   (diğer deneyler için şablon)
 * ==================================================================== */

/* Q = m · c · ΔT  (her malzeme için) */
void isiMiktariHesapla(const double *c, const double *m, const double *dT,
                       double *sonuclar, int n)
{
    int i;

    for (i = 0; i < n; i++)
        *(sonuclar + i) = (*m) * (*(c + i)) * (*dT);
}

int deney1_IsiMiktari(const char *muhendis, const char *sicil,
                      const char **ad, const double *c)
{
    double m, dT;
    double *sonuclar;
    char girdiler[128], s1[SAYI_METNI], s2[SAYI_METNI];

    /* 1) Girdiler */
    printf("\n--- Deney 1: Isı Miktarı ---\n");
    m  = okuPozitif("Cismin kütlesi m (kg)     : ");
    dT = okuSayi   ("Sıcaklık değişimi ΔT (°C) : ");

    /* 2) Sonuç dizisi (dinamik bellek) */
    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("  ! HATA: Sonuç dizisi için bellek ayrılamadı, deney yapılamıyor.\n");
        return 0;
    }

    /* 3) Hesaplama: diziler ve girdiler pointer olarak gönderilir */
    isiMiktariHesapla(c, &m, &dT, sonuclar, MALZEME_SAYISI);

    /* 4) Tutanak */
    snprintf(girdiler, sizeof girdiler, "m = %s kg, ΔT = %s °C",
             sayiMetni(m, s1, SAYI_METNI), sayiMetni(dT, s2, SAYI_METNI));
    tutanakBasligi(muhendis, sicil, 1, "Isı Miktarı", girdiler);
    sonuclariYazdir(ad, sonuclar, MALZEME_SAYISI, "Q", "J");
    cizgiCek();
    enBuyukEnKucukYazdir(ad, sonuclar, MALZEME_SAYISI, "J");

    /* 5) Fiziksel yorum: ΔT'nin işareti ısının yönünü belirler */
    etiketYaz("Yorum");
    if (dT > 0) {
        printf("ΔT > 0 olduğundan cisim ısı aldı (Q > 0).\n");
    } else if (dT < 0) {
        printf("ΔT < 0 olduğundan cisim ısı verdi (Q < 0).\n");
        girinti();
        printf("Q negatif olduğundan 'En yüksek' satırı en AZ ısı veren malzemedir.\n");
    } else {
        printf("ΔT = 0 olduğundan ısı alışverişi olmadı.\n");
    }
    girinti();
    printf("Özgül ısısı (c) büyük olan malzeme, aynı kütle ve ΔT için\n");
    girinti();
    printf("daha çok ısı alışverişi yapar.\n");

    /* 6) Belleği serbest bırak */
    free(sonuclar);
    sonuclar = NULL;
    return 1;
}


/* ====================================================================
 *  DENEY 2 - SICAKLIK DEĞİŞİMİ
 * ==================================================================== */

/* ΔT = Q / (m · c)   (m sıfır olamaz; okuma sırasında kontrol edilir) */
void sicaklikDegisimiHesapla(const double *c, const double *Q, const double *m,
                             double *sonuclar, int n)
{
    int i;

    for (i = 0; i < n; i++)
        *(sonuclar + i) = (*Q) / ((*m) * (*(c + i)));
}

int deney2_SicaklikDegisimi(const char *muhendis, const char *sicil,
                            const char **ad, const double *c)
{
    double Q, m;
    double *sonuclar;
    char girdiler[128], s1[SAYI_METNI], s2[SAYI_METNI];

    printf("\n--- Deney 2: Sıcaklık Değişimi ---\n");
    Q = okuSayi         ("Cisme verilen ısı Q (J)   : ");      /* negatif olabilir */
    m = okuSifirdanBuyuk("Cismin kütlesi m (kg)     : ",
                         "Kütle sıfır olamaz (ΔT = Q / (m·c) paydası sıfır olur). Tekrar girin.");

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("  ! HATA: Sonuç dizisi için bellek ayrılamadı, deney yapılamıyor.\n");
        return 0;
    }

    sicaklikDegisimiHesapla(c, &Q, &m, sonuclar, MALZEME_SAYISI);

    snprintf(girdiler, sizeof girdiler, "Q = %s J, m = %s kg",
             sayiMetni(Q, s1, SAYI_METNI), sayiMetni(m, s2, SAYI_METNI));
    tutanakBasligi(muhendis, sicil, 2, "Sıcaklık Değişimi", girdiler);
    sonuclariYazdir(ad, sonuclar, MALZEME_SAYISI, "ΔT", "°C");
    cizgiCek();
    enBuyukEnKucukYazdir(ad, sonuclar, MALZEME_SAYISI, "°C");

    etiketYaz("Yorum");
    if (Q > 0) {
        printf("Q > 0: cisim ısı aldı, sıcaklığı arttı.\n");
    } else if (Q < 0) {
        printf("Q < 0: cisim ısı verdi, sıcaklığı düştü.\n");
        girinti();
        printf("ΔT negatif olduğundan 'En yüksek' satırı en AZ soğuyan malzemedir.\n");
    } else {
        printf("Q = 0: ısı alışverişi olmadığından sıcaklık değişmedi.\n");
    }
    girinti();
    printf("ΔT özgül ısı (c) ile ters orantılıdır: aynı kütle ve ısıda c'si\n");
    girinti();
    printf("en küçük malzemenin sıcaklığı en çok, en büyüğünki en az değişir.\n");

    free(sonuclar);
    sonuclar = NULL;
    return 1;
}


/* ====================================================================
 *  DENEY 3 - KÜTLE ÖLÇÜM
 * ==================================================================== */

/* m = ρ · V */
void kutleHesapla(const double *rho, const double *V, double *sonuclar, int n)
{
    int i;

    for (i = 0; i < n; i++)
        *(sonuclar + i) = *(rho + i) * (*V);
}

int deney3_KutleOlcum(const char *muhendis, const char *sicil,
                      const char **ad, const double *rho)
{
    double V;
    double *sonuclar;
    char girdiler[128], s1[SAYI_METNI];

    printf("\n--- Deney 3: Kütle Ölçüm ---\n");
    V = okuPozitif("Numunenin hacmi V (m³)    : ");

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("  ! HATA: Sonuç dizisi için bellek ayrılamadı, deney yapılamıyor.\n");
        return 0;
    }

    kutleHesapla(rho, &V, sonuclar, MALZEME_SAYISI);

    snprintf(girdiler, sizeof girdiler, "V = %s m³", sayiMetni(V, s1, SAYI_METNI));
    tutanakBasligi(muhendis, sicil, 3, "Kütle Ölçüm", girdiler);
    sonuclariYazdir(ad, sonuclar, MALZEME_SAYISI, "m", "kg");
    cizgiCek();
    enBuyukEnKucukYazdir(ad, sonuclar, MALZEME_SAYISI, "kg");

    etiketYaz("Yorum");
    printf("Aynı hacimde kütle özkütleyle doğru orantılıdır (m = ρ·V):\n");
    girinti();
    printf("özkütlesi en büyük malzeme en ağır, en küçük olan en hafiftir.\n");

    free(sonuclar);
    sonuclar = NULL;
    return 1;
}


/* ====================================================================
 *  DENEY 4 - ISI SIĞASI
 * ==================================================================== */

/* Önce kütle (m = ρ·V), sonra ısı sığası (C = m·c).
   Bu deneyde iki malzeme dizisi (ρ ve c) birlikte kullanılır. */
void isiSigasiHesapla(const double *rho, const double *c, const double *V,
                      double *kutleler, double *sonuclar, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        *(kutleler + i) = *(rho + i) * (*V);
        *(sonuclar + i) = *(kutleler + i) * *(c + i);
    }
}

int deney4_IsiSigasi(const char *muhendis, const char *sicil,
                     const char **ad, const double *rho, const double *c)
{
    double V;
    double *kutleler;     /* ara sonuç: her malzemenin kütlesi */
    double *sonuclar;     /* asıl sonuç: ısı sığası */
    int i, genislikM, genislikC;
    char girdiler[128], s1[SAYI_METNI];

    printf("\n--- Deney 4: Isı Sığası ---\n");
    V = okuPozitif("Numunenin hacmi V (m³)    : ");

    kutleler = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (kutleler == NULL || sonuclar == NULL) {
        printf("  ! HATA: Sonuç dizileri için bellek ayrılamadı, deney yapılamıyor.\n");
        free(kutleler);   /* free(NULL) güvenlidir; ayrılmış olanı serbest bırakır */
        free(sonuclar);
        return 0;
    }

    isiSigasiHesapla(rho, c, &V, kutleler, sonuclar, MALZEME_SAYISI);

    snprintf(girdiler, sizeof girdiler, "V = %s m³", sayiMetni(V, s1, SAYI_METNI));
    tutanakBasligi(muhendis, sicil, 4, "Isı Sığası", girdiler);
    genislikM = sayiGenisligi(kutleler, MALZEME_SAYISI, 2);
    genislikC = sayiGenisligi(sonuclar, MALZEME_SAYISI, 2);
    for (i = 0; i < MALZEME_SAYISI; i++) {
        etiketYaz(*(ad + i));
        printf("m = %*.2f kg  ->  C = %*.2f J/K\n",
               genislikM, *(kutleler + i), genislikC, *(sonuclar + i));
    }
    cizgiCek();
    enBuyukEnKucukYazdir(ad, sonuclar, MALZEME_SAYISI, "J/K");

    etiketYaz("Yorum");
    printf("Isı sığası, cismin sıcaklığını 1 K artırmak için gereken ısıdır.\n");
    girinti();
    printf("C = ρ·V·c olduğundan hem özkütle hem özgül ısı etkilidir;\n");
    girinti();
    printf("C'si büyük olan malzeme aynı ısıyla daha az ısınır.\n");

    free(kutleler);
    free(sonuclar);
    kutleler = NULL;
    sonuclar = NULL;
    return 1;
}


/* ====================================================================
 *  DENEY 5 - BOYCA UZAMA
 * ==================================================================== */

/* ΔL = L0 · α · ΔT   (sonuç milimetre: metre x 1000) */
void boycaUzamaHesapla(const double *alfa, const double *L0, const double *dT,
                       double *sonuclar, int n)
{
    int i;

    for (i = 0; i < n; i++)
        *(sonuclar + i) = (*L0) * *(alfa + i) * (*dT) * 1000.0;
}

int deney5_BoycaUzama(const char *muhendis, const char *sicil,
                      const char **ad, const double *alfa)
{
    double L0, dT, L;
    double *sonuclar;
    int i, genislik;
    char girdiler[128], s1[SAYI_METNI], s2[SAYI_METNI];

    printf("\n--- Deney 5: Boyca Uzama ---\n");
    L0 = okuPozitif("Çubuğun ilk boyu L0 (m)   : ");
    dT = okuSayi   ("Sıcaklık değişimi ΔT (°C) : ");

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("  ! HATA: Sonuç dizisi için bellek ayrılamadı, deney yapılamıyor.\n");
        return 0;
    }

    boycaUzamaHesapla(alfa, &L0, &dT, sonuclar, MALZEME_SAYISI);   /* diziye ΔL (mm) */

    snprintf(girdiler, sizeof girdiler, "L0 = %s m, ΔT = %s °C",
             sayiMetni(L0, s1, SAYI_METNI), sayiMetni(dT, s2, SAYI_METNI));
    tutanakBasligi(muhendis, sicil, 5, "Boyca Uzama", girdiler);
    genislik = sayiGenisligi(sonuclar, MALZEME_SAYISI, 2);
    for (i = 0; i < MALZEME_SAYISI; i++) {
        L = L0 + *(sonuclar + i) / 1000.0;          /* mm -> m */
        etiketYaz(*(ad + i));
        printf("ΔL = %*.2f mm   L = %.6f m\n", genislik, *(sonuclar + i), L);
    }
    cizgiCek();
    enBuyukEnKucukYazdir(ad, sonuclar, MALZEME_SAYISI, "mm");

    etiketYaz("Yorum");
    if (dT > 0) {
        printf("ΔT > 0: çubuklar ısınınca uzadı.\n");
    } else if (dT < 0) {
        printf("ΔT < 0: çubuklar soğuyunca kısaldı (ΔL negatif).\n");
        girinti();
        printf("Bu durumda 'En yüksek' satırı en AZ kısalan malzemedir.\n");
    } else {
        printf("ΔT = 0: boy değişmedi.\n");
    }
    girinti();
    printf("ΔL, α ile doğru orantılıdır: α'sı büyük olan malzeme daha çok\n");
    girinti();
    printf("uzar. Uzama çok küçük olduğundan mm cinsinden verilmiştir.\n");

    free(sonuclar);
    sonuclar = NULL;
    return 1;
}


/* ====================================================================
 *  DENEY 6 - HACİMCE GENLEŞME
 * ==================================================================== */

/* ΔV = V0 · (3α) · ΔT   (sonuç cm³: m³ x 1 000 000) */
void hacimceGenlesmeHesapla(const double *alfa, const double *V0, const double *dT,
                            double *sonuclar, int n)
{
    int i;

    for (i = 0; i < n; i++)
        *(sonuclar + i) = (*V0) * (3.0 * *(alfa + i)) * (*dT) * 1000000.0;
}

int deney6_HacimceGenlesme(const char *muhendis, const char *sicil,
                           const char **ad, const double *alfa)
{
    double V0, dT;
    double *sonuclar;
    char girdiler[128], s1[SAYI_METNI], s2[SAYI_METNI];

    printf("\n--- Deney 6: Hacimce Genleşme ---\n");
    V0 = okuPozitif("Cismin ilk hacmi V0 (m³)  : ");
    dT = okuSayi   ("Sıcaklık değişimi ΔT (°C) : ");

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("  ! HATA: Sonuç dizisi için bellek ayrılamadı, deney yapılamıyor.\n");
        return 0;
    }

    hacimceGenlesmeHesapla(alfa, &V0, &dT, sonuclar, MALZEME_SAYISI);

    snprintf(girdiler, sizeof girdiler, "V0 = %s m³, ΔT = %s °C",
             sayiMetni(V0, s1, SAYI_METNI), sayiMetni(dT, s2, SAYI_METNI));
    tutanakBasligi(muhendis, sicil, 6, "Hacimce Genleşme", girdiler);
    sonuclariYazdir(ad, sonuclar, MALZEME_SAYISI, "ΔV", "cm³");
    cizgiCek();
    enBuyukEnKucukYazdir(ad, sonuclar, MALZEME_SAYISI, "cm³");

    etiketYaz("Yorum");
    if (dT > 0) {
        printf("ΔT > 0: cisimler ısınınca genleşti.\n");
    } else if (dT < 0) {
        printf("ΔT < 0: cisimler soğuyunca büzüldü (ΔV negatif).\n");
        girinti();
        printf("Bu durumda 'En yüksek' satırı en AZ büzülen malzemedir.\n");
    } else {
        printf("ΔT = 0: hacim değişmedi.\n");
    }
    girinti();
    printf("Katı ve izotrop cisimlerde hacimce genleşme katsayısı yaklaşık\n");
    girinti();
    printf("3α alınır; α'sı büyük olan malzeme en çok genleşir.\n");

    free(sonuclar);
    sonuclar = NULL;
    return 1;
}


/* ====================================================================
 *  DENEY 7 - ISI İLETİMİ
 * ==================================================================== */

/* Fourier yasası: P = k · A · (T1 - T2) / d   (d sıfır olamaz) */
void isiIletimiHesapla(const double *k, const double *A, const double *d,
                       const double *T1, const double *T2, double *sonuclar, int n)
{
    int i;

    for (i = 0; i < n; i++)
        *(sonuclar + i) = *(k + i) * (*A) * ((*T1) - (*T2)) / (*d);
}

int deney7_IsiIletimi(const char *muhendis, const char *sicil,
                      const char **ad, const double *k)
{
    double A, d, T1, T2;
    double *sonuclar;
    char girdiler[128], s1[SAYI_METNI], s2[SAYI_METNI], s3[SAYI_METNI], s4[SAYI_METNI];

    printf("\n--- Deney 7: Isı İletimi ---\n");
    A  = okuPozitif      ("Levhanın alanı A (m²)     : ");
    d  = okuSifirdanBuyuk("Levhanın kalınlığı d (m)  : ",
                          "Kalınlık sıfır olamaz (P = k·A·ΔT / d paydası sıfır olur). Tekrar girin.");
    T1 = okuSayi         ("Sıcak taraf T1 (°C)       : ");
    T2 = okuSayi         ("Soğuk taraf T2 (°C)       : ");

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("  ! HATA: Sonuç dizisi için bellek ayrılamadı, deney yapılamıyor.\n");
        return 0;
    }

    isiIletimiHesapla(k, &A, &d, &T1, &T2, sonuclar, MALZEME_SAYISI);

    snprintf(girdiler, sizeof girdiler, "A = %s m², d = %s m, T1 = %s °C, T2 = %s °C",
             sayiMetni(A, s1, SAYI_METNI), sayiMetni(d, s2, SAYI_METNI),
             sayiMetni(T1, s3, SAYI_METNI), sayiMetni(T2, s4, SAYI_METNI));
    tutanakBasligi(muhendis, sicil, 7, "Isı İletimi", girdiler);
    sonuclariYazdir(ad, sonuclar, MALZEME_SAYISI, "P", "W");
    cizgiCek();
    enBuyukEnKucukYazdir(ad, sonuclar, MALZEME_SAYISI, "W");

    etiketYaz("Yorum");
    if (T1 > T2) {
        printf("T1 > T2: ısı sıcak taraftan (T1) soğuk tarafa (T2) akar.\n");
    } else if (T1 < T2) {
        printf("T1 < T2: P negatif çıktı; ısı ters yönde, T2 tarafından\n");
        girinti();
        printf("T1 tarafına akar. 'En yüksek' satırı en AZ ısı geçirendir.\n");
    } else {
        printf("T1 = T2: sıcaklık farkı olmadığından ısı akışı olmaz.\n");
    }
    girinti();
    printf("Isı akışı k ile doğru, kalınlık d ile ters orantılıdır:\n");
    girinti();
    printf("metaller ısıyı iyi iletir, cam ise yalıtkan gibi davranır.\n");

    free(sonuclar);
    sonuclar = NULL;
    return 1;
}


/* ====================================================================
 *  DENEY 8 - ISITICI SÜRESİ
 * ==================================================================== */

/* t = m · c · ΔT / P   (saniye; P sıfır olamaz) */
void isiticiSuresiHesapla(const double *c, const double *m, const double *dT,
                          const double *P, double *sonuclar, int n)
{
    int i;

    for (i = 0; i < n; i++)
        *(sonuclar + i) = (*m) * *(c + i) * (*dT) / (*P);
}

int deney8_IsiticiSuresi(const char *muhendis, const char *sicil,
                         const char **ad, const double *c)
{
    double m, dT, P;
    double *sonuclar;
    long long santisaniye, dakika, kalan;
    int i, genislik;
    char girdiler[128], s1[SAYI_METNI], s2[SAYI_METNI], s3[SAYI_METNI];

    printf("\n--- Deney 8: Isıtıcı Süresi ---\n");
    m  = okuPozitif       ("Cismin kütlesi m (kg)     : ");
    dT = okuNegatifOlmayan("Sıcaklık artışı ΔT (°C)   : ",
                           "Isıtıcı soğutma yapamaz; ΔT negatif olamaz. Tekrar girin.");
    P  = okuSifirdanBuyuk ("Isıtıcının gücü P (W)     : ",
                           "Güç sıfır olamaz (t = m·c·ΔT / P paydası sıfır olur). Tekrar girin.");

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("  ! HATA: Sonuç dizisi için bellek ayrılamadı, deney yapılamıyor.\n");
        return 0;
    }

    isiticiSuresiHesapla(c, &m, &dT, &P, sonuclar, MALZEME_SAYISI);

    snprintf(girdiler, sizeof girdiler, "m = %s kg, ΔT = %s °C, P = %s W",
             sayiMetni(m, s1, SAYI_METNI), sayiMetni(dT, s2, SAYI_METNI),
             sayiMetni(P, s3, SAYI_METNI));
    tutanakBasligi(muhendis, sicil, 8, "Isıtıcı Süresi", girdiler);
    genislik = sayiGenisligi(sonuclar, MALZEME_SAYISI, 2);
    for (i = 0; i < MALZEME_SAYISI; i++) {
        /* Süre, saniyenin yüzde biri cinsinden tam sayıya çevrilir; böylece
           dakika / saniye ayrımı yuvarlama hatası olmadan yapılır (59.999 -> 60.00 sorunu olmaz). */
        santisaniye = (long long)(*(sonuclar + i) * 100.0 + 0.5);
        dakika = santisaniye / 6000;     /* 1 dk = 60 s = 6000 santisaniye */
        kalan  = santisaniye % 6000;
        etiketYaz(*(ad + i));
        printf("t = %*.2f s  (%lld dk : %02lld.%02lld sn)\n",
               genislik, *(sonuclar + i), dakika, kalan / 100, kalan % 100);
    }
    cizgiCek();
    enBuyukEnKucukYazdir(ad, sonuclar, MALZEME_SAYISI, "s");

    etiketYaz("Yorum");
    if (dT == 0.0) {
        printf("ΔT = 0 olduğundan ısıtmaya gerek yok, süre sıfırdır.\n");
    } else {
        printf("Süre özgül ısıyla doğru orantılıdır (t = m·c·ΔT / P): c'si\n");
        girinti();
        printf("büyük malzemeyi aynı sıcaklığa çıkarmak daha uzun sürer.\n");
    }
    girinti();
    printf("Isıtıcı kayıpsız kabul edildi; gerçekte ısı kaybı süreyi uzatır.\n");

    free(sonuclar);
    sonuclar = NULL;
    return 1;
}


/* ====================================================================
 *  DENEY 9 - ISIL DENGE (KALORİMETRE)
 * ==================================================================== */

/* T_son = (m1·c·T1 + m2·c_su·T2) / (m1·c + m2·c_su)
   m1 ve m2 birlikte sıfır olamaz; okuma sırasında kontrol edilir. */
void isilDengeHesapla(const double *c, const double *m1, const double *T1,
                      const double *m2, const double *T2, double *sonuclar, int n)
{
    int i;
    double malzemeSigasi;                 /* m1 · c   (J/K) */
    double suSigasi = (*m2) * C_SU;       /* m2 · c_su (J/K) */

    for (i = 0; i < n; i++) {
        malzemeSigasi = (*m1) * *(c + i);
        *(sonuclar + i) = (malzemeSigasi * (*T1) + suSigasi * (*T2))
                        / (malzemeSigasi + suSigasi);
    }
}

int deney9_IsilDenge(const char *muhendis, const char *sicil,
                     const char **ad, const double *c)
{
    double m1, T1, m2, T2;
    double *sonuclar;
    char girdiler[128], s1[SAYI_METNI], s2[SAYI_METNI], s3[SAYI_METNI], s4[SAYI_METNI];

    printf("\n--- Deney 9: Isıl Denge (Kalorimetre) ---\n");
    m1 = okuPozitif("Malzeme kütlesi m1 (kg)   : ");
    T1 = okuSayi   ("Malzeme sıcaklığı T1 (°C) : ");
    m2 = okuPozitif("Su kütlesi m2 (kg)        : ");
    T2 = okuSayi   ("Su sıcaklığı T2 (°C)      : ");
    while (m1 == 0.0 && m2 == 0.0) {
        printf("  ! m1 ve m2 birlikte sıfır olamaz (formülün paydası sıfır olur).\n");
        printf("    İki kütleyi yeniden girin.\n");
        m1 = okuPozitif("Malzeme kütlesi m1 (kg)   : ");
        m2 = okuPozitif("Su kütlesi m2 (kg)        : ");
    }

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("  ! HATA: Sonuç dizisi için bellek ayrılamadı, deney yapılamıyor.\n");
        return 0;
    }

    isilDengeHesapla(c, &m1, &T1, &m2, &T2, sonuclar, MALZEME_SAYISI);

    snprintf(girdiler, sizeof girdiler, "m1 = %s kg, T1 = %s °C, m2 = %s kg, T2 = %s °C",
             sayiMetni(m1, s1, SAYI_METNI), sayiMetni(T1, s2, SAYI_METNI),
             sayiMetni(m2, s3, SAYI_METNI), sayiMetni(T2, s4, SAYI_METNI));
    tutanakBasligi(muhendis, sicil, 9, "Isıl Denge (Kalorimetre)", girdiler);
    sonuclariYazdir(ad, sonuclar, MALZEME_SAYISI, "T_son", "°C");
    cizgiCek();
    enBuyukEnKucukYazdir(ad, sonuclar, MALZEME_SAYISI, "°C");

    /* Isının yönü malzemeye değil, yalnızca T1 ile T2'ye bağlıdır; bir kez yazılır. */
    etiketYaz("Yorum");
    if (m1 == 0.0 || m2 == 0.0) {
        printf("Kütlelerden biri sıfır olduğundan ısı alışverişi olmadı.\n");
    } else if (T1 > T2) {
        printf("T1 > T2: malzeme ısı verdi, su ısı aldı.\n");
    } else if (T1 < T2) {
        printf("T1 < T2: malzeme ısı aldı, su ısı verdi.\n");
    } else {
        printf("T1 = T2: ısı alışverişi olmadı.\n");
    }
    girinti();
    printf("Suyun özgül ısısı (4186 J/kg·K) tüm malzemelerden büyük olduğundan\n");
    girinti();
    printf("denge sıcaklığı suya yakın çıkar; c'si büyük olan malzeme\n");
    girinti();
    printf("dengeyi kendi sıcaklığına daha çok yaklaştırır.\n");

    free(sonuclar);
    sonuclar = NULL;
    return 1;
}
