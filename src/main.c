#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define c_su 4186.0
#define N 8

/* ---------- Yardimci fonksiyonlar ---------- */

/* Negatifse ternary ile mutlak degere cevirir (if ve fabs kullanilmaz) */
void mutlakYap(double *x) {
    *x = (*x < 0) ? -(*x) : *x;
}

/* Satirin geri kalanini tampondan temizler */
void tamponTemizle(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

/* Gecerli bir sayi girilene kadar sorar; degeri pointer ile geri verir */
void okuDouble(const char *mesaj, double *deger) {
    while (1) {
        printf("%s", mesaj);
        int r = scanf("%lf", deger);
        if (r == EOF) {
            printf("\nGiris sonlandi. Program kapatiliyor.\n");
            exit(1);
        }
        if (r == 1) {
            tamponTemizle();
            return;
        }
        printf("Hatali giris! Lutfen sayi giriniz.\n");
        tamponTemizle();
    }
}

/* Gecerli bir tamsayi girilene kadar sorar */
void okuTamsayi(const char *mesaj, long long *deger) {
    while (1) {
        printf("%s", mesaj);
        int r = scanf("%lld", deger);
        if (r == EOF) {
            printf("\nGiris sonlandi. Program kapatiliyor.\n");
            exit(1);
        }
        if (r == 1) {
            tamponTemizle();
            return;
        }
        printf("Hatali giris! Lutfen sayi giriniz.\n");
        tamponTemizle();
    }
}

/* En buyuk ve en kucuk sonucun indisini bulur.
   Esitlikte indisi kucuk olan kalir (kesin > ve < karsilastirmasi). */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void enBuyukEnKucukYazdir(const double *sonuclar, int n, const char * const *malzemeler, const char *birim) {
    int maxI, minI;
    enBuyukEnKucuk(sonuclar, n, &maxI, &minI);

    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n", *(malzemeler + maxI), *(sonuclar + maxI), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(malzemeler + minI), *(sonuclar + minI), birim);
}

void tutanakBaslikYazdir(const char *ad_soyad, const long long *sicil_no, const char *deney_adi) {
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", ad_soyad);
    printf("Sicil No : %lld\n", *sicil_no);
    printf("Deney    : %s\n", deney_adi);
}

/* Her malzeme icin "Ad : etiket = deger birim" satirini yazdirir */
void sonuclariYazdir(const char * const *malzemeler, const double *sonuclar, const char *etiket, const char *birim) {
    for (int i = 0; i < N; i++) {
        printf("%-12s : %s = %12.2f %s\n", *(malzemeler + i), etiket, *(sonuclar + i), birim);
    }
}

/* ---------- Hesaplama fonksiyonlari (girdiler pointer ile gelir) ---------- */

void hesapIsiMiktari(const double *m, const double *dT, const double *c, double *s) {
    for (int i = 0; i < N; i++) *(s + i) = (*m) * (*(c + i)) * (*dT);
}

void hesapSicaklikDegisimi(const double *Q, const double *m, const double *c, double *s) {
    for (int i = 0; i < N; i++) *(s + i) = (*Q) / ((*m) * (*(c + i)));
}

void hesapKutle(const double *V, const double *rho, double *s) {
    for (int i = 0; i < N; i++) *(s + i) = (*(rho + i)) * (*V);
}

void hesapIsiSigasi(const double *V, const double *rho, const double *c, double *s) {
    for (int i = 0; i < N; i++) *(s + i) = (*(rho + i)) * (*V) * (*(c + i));
}

/* Sonuc dizisine dL (mm) yazilir */
void hesapBoycaUzama(const double *L0, const double *dT, const double *alfa, double *s) {
    for (int i = 0; i < N; i++) *(s + i) = (*L0) * (*(alfa + i)) * (*dT) * 1000.0;
}

/* Sonuc dizisine dV (cm^3) yazilir */
void hesapHacimGenlesme(const double *V0, const double *dT, const double *alfa, double *s) {
    for (int i = 0; i < N; i++) *(s + i) = (*V0) * (3.0 * (*(alfa + i))) * (*dT) * 1000000.0;
}

void hesapIsiIletimi(const double *A, const double *d, const double *T1, const double *T2, const double *k, double *s) {
    for (int i = 0; i < N; i++) *(s + i) = (*(k + i)) * (*A) * ((*T1) - (*T2)) / (*d);
}

void hesapIsiticiSuresi(const double *m, const double *dT, const double *P, const double *c, double *s) {
    for (int i = 0; i < N; i++) *(s + i) = (*m) * (*(c + i)) * (*dT) / (*P);
}

void hesapIsilDenge(const double *m1, const double *T1, const double *m2, const double *T2, const double *c, double *s) {
    for (int i = 0; i < N; i++) {
        double pay = (*m1) * (*(c + i)) * (*T1) + (*m2) * c_su * (*T2);
        double payda = (*m1) * (*(c + i)) + (*m2) * c_su;
        *(s + i) = pay / payda;
    }
}

/* ---------- Deney fonksiyonlari ---------- */

void d1_isi_miktari(const char * const *malzemeler, const double *ozgul_isi, const char *ad_soyad, const long long *sicil_no) {
    double m, dT;
    printf("\n--- 1. Isi Miktari Deneyi ---\n");
    okuDouble("Kutle giriniz (kg): ", &m);
    okuDouble("Sicaklik degisimini giriniz (C): ", &dT);
    mutlakYap(&m);

    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) { printf("Bellek ayirma hatasi!\n"); return; }

    hesapIsiMiktari(&m, &dT, ozgul_isi, sonuclar);

    tutanakBaslikYazdir(ad_soyad, sicil_no, "Isi Miktari");
    printf("Girdiler : m = %g kg, dT = %g C\n", m, dT);
    printf("------------------------------------\n");
    sonuclariYazdir(malzemeler, sonuclar, "Q", "J");
    if (dT < 0) printf("Yorum    : dT negatif, cisim isi verdi.\n");
    else if (dT > 0) printf("Yorum    : dT pozitif, cisim isi aldi.\n");
    else printf("Yorum    : Sicaklik degismedi, isi alisverisi yok.\n");
    enBuyukEnKucukYazdir(sonuclar, N, malzemeler, "J");
    free(sonuclar);
}

void d2_sicaklik_degisimi(const char * const *malzemeler, const double *ozgul_isi, const char *ad_soyad, const long long *sicil_no) {
    double Q, m;
    printf("\n--- 2. Sicaklik Degisimi Deneyi ---\n");
    okuDouble("Verilen/alinan isiyi giriniz (Q, J): ", &Q);
    do {
        okuDouble("Kutle giriniz (kg): ", &m);
        mutlakYap(&m);
        if (m == 0.0) printf("Uyari: Kutle sifir olamaz! Lutfen tekrar giriniz.\n");
    } while (m == 0.0);

    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) { printf("Bellek ayirma hatasi!\n"); return; }

    hesapSicaklikDegisimi(&Q, &m, ozgul_isi, sonuclar);

    tutanakBaslikYazdir(ad_soyad, sicil_no, "Sicaklik Degisimi");
    printf("Girdiler : Q = %g J, m = %g kg\n", Q, m);
    printf("------------------------------------\n");
    sonuclariYazdir(malzemeler, sonuclar, "dT", "C");
    if (Q < 0) printf("Yorum    : Q negatif, cisim isi verdi, sicakligi dustu.\n");
    else if (Q > 0) printf("Yorum    : Q pozitif, cisim isi aldi, sicakligi artti.\n");
    else printf("Yorum    : Isi verilmedi, sicaklik degismedi.\n");
    enBuyukEnKucukYazdir(sonuclar, N, malzemeler, "C");
    free(sonuclar);
}

void d3_kutle_olcum(const char * const *malzemeler, const double *oz_kutle, const char *ad_soyad, const long long *sicil_no) {
    double V;
    printf("\n--- 3. Kutle Olcum Deneyi ---\n");
    okuDouble("Numune hacmini giriniz (m^3): ", &V);
    mutlakYap(&V);

    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) { printf("Bellek ayirma hatasi!\n"); return; }

    hesapKutle(&V, oz_kutle, sonuclar);

    tutanakBaslikYazdir(ad_soyad, sicil_no, "Kutle Olcum");
    printf("Girdiler : V = %g m^3\n", V);
    printf("------------------------------------\n");
    sonuclariYazdir(malzemeler, sonuclar, "m", "kg");
    printf("Yorum    : Ayni hacimde ozkutlesi buyuk olan malzeme daha agirdir.\n");
    enBuyukEnKucukYazdir(sonuclar, N, malzemeler, "kg");
    free(sonuclar);
}

void d4_isi_sigasi(const char * const *malzemeler, const double *oz_kutle, const double *ozgul_isi, const char *ad_soyad, const long long *sicil_no) {
    double V;
    printf("\n--- 4. Isi Sigasi Deneyi ---\n");
    okuDouble("Numune hacmini giriniz (m^3): ", &V);
    mutlakYap(&V);

    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) { printf("Bellek ayirma hatasi!\n"); return; }

    hesapIsiSigasi(&V, oz_kutle, ozgul_isi, sonuclar);

    tutanakBaslikYazdir(ad_soyad, sicil_no, "Isi Sigasi");
    printf("Girdiler : V = %g m^3\n", V);
    printf("------------------------------------\n");
    sonuclariYazdir(malzemeler, sonuclar, "C", "J/K");
    printf("Yorum    : Numunenin sicakligini 1 K artirmak icin gereken isidir.\n");
    enBuyukEnKucukYazdir(sonuclar, N, malzemeler, "J/K");
    free(sonuclar);
}

void d5_boyca_uzama(const char * const *malzemeler, const double *alfa, const char *ad_soyad, const long long *sicil_no) {
    double L0, dT;
    printf("\n--- 5. Boyca Uzama Deneyi ---\n");
    okuDouble("Cubugun ilk boyunu giriniz (L0, m): ", &L0);
    okuDouble("Sicaklik degisimini giriniz (C): ", &dT);
    mutlakYap(&L0);

    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) { printf("Bellek ayirma hatasi!\n"); return; }

    hesapBoycaUzama(&L0, &dT, alfa, sonuclar);

    tutanakBaslikYazdir(ad_soyad, sicil_no, "Boyca Uzama");
    printf("Girdiler : L0 = %g m, dT = %g C\n", L0, dT);
    printf("------------------------------------\n");
    for (int i = 0; i < N; i++) {
        double dL_mm = *(sonuclar + i);
        double L_son = L0 + dL_mm / 1000.0;
        printf("%-12s : dL = %10.2f mm | L = %.6f m\n", *(malzemeler + i), dL_mm, L_son);
    }
    if (dT < 0) printf("Yorum    : Sicaklik dustu, cubuklar kisaldi.\n");
    else if (dT > 0) printf("Yorum    : Sicaklik artti, cubuklar uzadi.\n");
    else printf("Yorum    : Sicaklik degismedi, boy degismedi.\n");
    enBuyukEnKucukYazdir(sonuclar, N, malzemeler, "mm");
    free(sonuclar);
}

void d6_hacimce_genlesme(const char * const *malzemeler, const double *alfa, const char *ad_soyad, const long long *sicil_no) {
    double V0, dT;
    printf("\n--- 6. Hacimce Genlesme Deneyi ---\n");
    okuDouble("Ilk hacmi giriniz (V0, m^3): ", &V0);
    okuDouble("Sicaklik degisimini giriniz (C): ", &dT);
    mutlakYap(&V0);

    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) { printf("Bellek ayirma hatasi!\n"); return; }

    hesapHacimGenlesme(&V0, &dT, alfa, sonuclar);

    tutanakBaslikYazdir(ad_soyad, sicil_no, "Hacimce Genlesme");
    printf("Girdiler : V0 = %g m^3, dT = %g C\n", V0, dT);
    printf("------------------------------------\n");
    sonuclariYazdir(malzemeler, sonuclar, "dV", "cm^3");
    printf("Yorum    : Katilarda hacimce genlesme katsayisi yaklasik 3*alfa alinmistir.\n");
    enBuyukEnKucukYazdir(sonuclar, N, malzemeler, "cm^3");
    free(sonuclar);
}

void d7_isi_iletimi(const char * const *malzemeler, const double *isi_iletkenligi, const char *ad_soyad, const long long *sicil_no) {
    double A, d, T1, T2;
    printf("\n--- 7. Isi Iletimi Deneyi ---\n");
    okuDouble("Levha alanini giriniz (A, m^2): ", &A);
    mutlakYap(&A);
    do {
        okuDouble("Levha kalinligini giriniz (d, m): ", &d);
        mutlakYap(&d);
        if (d == 0.0) printf("Uyari: Kalinlik sifir olamaz! Lutfen tekrar giriniz.\n");
    } while (d == 0.0);
    okuDouble("Sicak taraf sicakligini giriniz (T1, C): ", &T1);
    okuDouble("Soguk taraf sicakligini giriniz (T2, C): ", &T2);

    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) { printf("Bellek ayirma hatasi!\n"); return; }

    hesapIsiIletimi(&A, &d, &T1, &T2, isi_iletkenligi, sonuclar);

    tutanakBaslikYazdir(ad_soyad, sicil_no, "Isi Iletimi");
    printf("Girdiler : A = %g m^2, d = %g m, T1 = %g C, T2 = %g C\n", A, d, T1, T2);
    printf("------------------------------------\n");
    sonuclariYazdir(malzemeler, sonuclar, "P", "W");
    if (T1 < T2) printf("Yorum    : T1 < T2 oldugu icin isi akisi soguk taraftan sicak tarafa dogru (P negatif).\n");
    else printf("Yorum    : Isi, Fourier yasasina gore sicak taraftan soguk tarafa dogru akar.\n");
    enBuyukEnKucukYazdir(sonuclar, N, malzemeler, "W");
    free(sonuclar);
}

void d8_isitici_suresi(const char * const *malzemeler, const double *ozgul_isi, const char *ad_soyad, const long long *sicil_no) {
    double m, dT, P;
    printf("\n--- 8. Isitici Suresi Deneyi ---\n");
    okuDouble("Kutle giriniz (kg): ", &m);
    mutlakYap(&m);
    do {
        okuDouble("Istenen sicaklik artisini giriniz (dT, C): ", &dT);
        if (dT < 0.0) printf("Uyari: Isitici sogutma yapamaz, dT negatif olamaz! Tekrar giriniz.\n");
    } while (dT < 0.0);
    do {
        okuDouble("Isitici gucunu giriniz (P, W): ", &P);
        mutlakYap(&P);
        if (P == 0.0) printf("Uyari: Isitici gucu sifir olamaz! Lutfen tekrar giriniz.\n");
    } while (P == 0.0);

    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) { printf("Bellek ayirma hatasi!\n"); return; }

    hesapIsiticiSuresi(&m, &dT, &P, ozgul_isi, sonuclar);

    tutanakBaslikYazdir(ad_soyad, sicil_no, "Isitici Suresi");
    printf("Girdiler : m = %g kg, dT = %g C, P = %g W\n", m, dT, P);
    printf("------------------------------------\n");
    for (int i = 0; i < N; i++) {
        double t = *(sonuclar + i);
        /* Yuzde bir saniyeye yuvarlayip dk:sn'yi buradan uretiriz (60.00 sn gorunmesin) */
        long long yuzde_sn = (long long)(t * 100.0 + 0.5);
        long long dakika = yuzde_sn / 6000;
        double kalan_sn = (yuzde_sn % 6000) / 100.0;
        printf("%-12s : t = %12.2f s (%lld dk : %05.2f sn)\n", *(malzemeler + i), t, dakika, kalan_sn);
    }
    printf("Yorum    : Kayipsiz isiticinin cismi hedef sicakliga getirme suresidir.\n");
    enBuyukEnKucukYazdir(sonuclar, N, malzemeler, "s");
    free(sonuclar);
}

void d9_isil_denge(const char * const *malzemeler, const double *ozgul_isi, const char *ad_soyad, const long long *sicil_no) {
    double m1, T1, m2, T2;
    printf("\n--- 9. Isil Denge (Kalorimetre) Deneyi ---\n");
    do {
        okuDouble("Malzeme kutlesini giriniz (m1, kg): ", &m1);
        mutlakYap(&m1);
        okuDouble("Su kutlesini giriniz (m2, kg): ", &m2);
        mutlakYap(&m2);
        if (m1 == 0.0 && m2 == 0.0) printf("Uyari: m1 ve m2 ayni anda sifir olamaz! Iki degeri yeniden giriniz.\n");
    } while (m1 == 0.0 && m2 == 0.0);
    okuDouble("Malzeme ilk sicakligini giriniz (T1, C): ", &T1);
    okuDouble("Su ilk sicakligini giriniz (T2, C): ", &T2);

    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) { printf("Bellek ayirma hatasi!\n"); return; }

    hesapIsilDenge(&m1, &T1, &m2, &T2, ozgul_isi, sonuclar);

    tutanakBaslikYazdir(ad_soyad, sicil_no, "Isil Denge (Kalorimetre)");
    printf("Girdiler : m1 = %g kg, T1 = %g C, m2 = %g kg, T2 = %g C\n", m1, T1, m2, T2);
    printf("------------------------------------\n");
    sonuclariYazdir(malzemeler, sonuclar, "T_son", "C");
    if (T1 > T2) printf("Yorum    : Malzeme isi verdi, su isi aldi.\n");
    else if (T1 < T2) printf("Yorum    : Su isi verdi, malzeme isi aldi.\n");
    else printf("Yorum    : Isi alisverisi olmadi.\n");
    enBuyukEnKucukYazdir(sonuclar, N, malzemeler, "C");
    free(sonuclar);
}

/* ---------- main ---------- */

int main(void) {
    long long secim = -1;
    int deney_sayaci = 0;

    const char *malzemeler[8] = {
        "Aluminyum", "Bakir", "Demir", "Gumus",
        "Altin", "Kursun", "Titanyum", "Cam"
    };
    const double ozgul_isi[8] = {900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0};
    const double oz_kutle[8] = {2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0};
    const double uzama_katsayisi[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    const double isi_iletkenligi[8] = {237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0};

    long long sicil_no;
    char ad_soyad[100];
    printf("Muhendis Ad Soyad: ");
    if (fgets(ad_soyad, sizeof(ad_soyad), stdin) == NULL) return 1;
    *(ad_soyad + strcspn(ad_soyad, "\n")) = '\0';
    okuTamsayi("Laboratuvar Sicil No: ", &sicil_no);

    do {
        printf("\n------------------------------------------------\n"
               "Yapmak istediginiz deneyi seciniz (Cikis icin: 0)\n"
               "1. Isi Miktari Deneyi\n"
               "2. Sicaklik Degisimi Deneyi\n"
               "3. Kutle Olcum Deneyi\n"
               "4. Isi Sigasi Deneyi\n"
               "5. Boyca Uzama Deneyi\n"
               "6. Hacimce Genlesme Deneyi\n"
               "7. Isi Iletimi Deneyi\n"
               "8. Isitici Suresi Deneyi\n"
               "9. Isil Denge (Kalorimetre) Deneyi\n");
        okuTamsayi("Secim: ", &secim);

        if (secim < 0 || secim > 9) {
            printf("Lutfen 0-9 arasinda gecerli bir secim yapiniz!\n");
        } else if (secim >= 1) {
            deney_sayaci++;
            switch (secim) {
                case 1: d1_isi_miktari(malzemeler, ozgul_isi, ad_soyad, &sicil_no); break;
                case 2: d2_sicaklik_degisimi(malzemeler, ozgul_isi, ad_soyad, &sicil_no); break;
                case 3: d3_kutle_olcum(malzemeler, oz_kutle, ad_soyad, &sicil_no); break;
                case 4: d4_isi_sigasi(malzemeler, oz_kutle, ozgul_isi, ad_soyad, &sicil_no); break;
                case 5: d5_boyca_uzama(malzemeler, uzama_katsayisi, ad_soyad, &sicil_no); break;
                case 6: d6_hacimce_genlesme(malzemeler, uzama_katsayisi, ad_soyad, &sicil_no); break;
                case 7: d7_isi_iletimi(malzemeler, isi_iletkenligi, ad_soyad, &sicil_no); break;
                case 8: d8_isitici_suresi(malzemeler, ozgul_isi, ad_soyad, &sicil_no); break;
                case 9: d9_isil_denge(malzemeler, ozgul_isi, ad_soyad, &sicil_no); break;
            }
        }
    } while (secim != 0);

    printf("\nOturum sonlandirildi. Bu oturumda toplam %d deney yapildi.\n", deney_sayaci);
    return 0;
}
