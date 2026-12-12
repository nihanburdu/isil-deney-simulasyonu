#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define C_SU 4186.0
#define N 8

double sayiOku(const char *mesaj){
    double x;
    printf("%s", mesaj);
    while (scanf("%lf", &x) != 1) {
        while (getchar() != '\n');
        printf("Gecersiz giris! Sayi girin: ");
    }
    return x;
}

double pozitifOku(const char *mesaj){
    double x = sayiOku(mesaj);
    x = (x < 0) ? -x : x;
    return x;
}

double sifirdanFarkliOku(const char *mesaj){
    double x = pozitifOku(mesaj);
    while (x == 0) {
        printf("Bu deger sifir olamaz (sifira bolme)! Tekrar girin.\n");
        x = pozitifOku(mesaj);
    }
    return x;
}

void tutanakBasligi(const char *muh, const char *sicil){
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", muh);
    printf("Sicil No : %s\n", sicil);
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis){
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

void enYuksekEnDusukYaz(const char **ad, const double *s, const char *birim){
    int maxI, minI;
    enBuyukEnKucuk(s, N, &maxI, &minI);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n", *(ad + maxI), *(s + maxI), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(ad + minI), *(s + minI), birim);
}

void hesap1(const double *c, const double *m, const double *dT, double *s){
    int i;
    for (i = 0; i < N; i++)
        *(s + i) = (*m) * *(c + i) * (*dT);
}

void deney1(const char **ad, const double *c, const char *muh, const char *sicil){
    int i;
    double m, dT;
    double *s;

    m  = pozitifOku("Kutle m (kg): ");
    dT = sayiOku("Sicaklik degisimi dT (C): ");

    s = malloc(N * sizeof(double));
    if (s == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    hesap1(c, &m, &dT, s);

    tutanakBasligi(muh, sicil);
    printf("Deney 1 : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", m, dT);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : Q = %.2f J\n", *(ad + i), *(s + i));

    enYuksekEnDusukYaz(ad, s, "J");
    if (dT < 0)
        printf("Yorum: dT negatif oldugu icin cisim isi verdi.\n");
    else if (dT > 0)
        printf("Yorum: Cisim isi aldi. Ozgul isisi buyuk olan daha cok isi alir.\n");
    else
        printf("Yorum: Sicaklik degismedi, isi alisverisi olmadi.\n");

    free(s);
}

void hesap2(const double *c, const double *Q, const double *m, double *s){
    int i;
    for (i = 0; i < N; i++)
        *(s + i) = (*Q) / (*(c + i) * (*m));
}

void deney2(const char **ad, const double *c, const char *muh, const char *sicil){
    int i;
    double m, Q;
    double *s;

    m  = sifirdanFarkliOku("Kutle m (kg): ");
    Q = sayiOku("Verilen isi Q (J): ");

    s = malloc(N * sizeof(double));
    if (s == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    hesap2(c, &Q, &m, s);

    tutanakBasligi(muh, sicil);
    printf("Deney 2 : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", Q, m);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : dT = %.2f C\n", *(ad + i), *(s + i));

    enYuksekEnDusukYaz(ad, s, "C");
    if (Q < 0)
        printf("Yorum: Q negatif oldugu icin cisim isi verdi ve sicakligi dustu.\n");
    else if (Q > 0)
        printf("Yorum: Cisim isi aldi. Ozgul isisi kucuk olan malzemenin sicakligi daha cok artar.\n");
    else
        printf("Yorum: Isi alisverisi olmadigi icin sicaklik degismedi.\n");

    free(s);
}

void hesap3(const double *ro, const double *V, double *s){
    int i;
    for (i = 0; i < N; i++)
        *(s + i) = *(ro + i) * (*V);
}

void deney3(const char **ad, const double *ro, const char *muh, const char *sicil){
    int i;
    double V;
    double *s;

    V = pozitifOku("Hacim V (m^3): ");

    s = malloc(N * sizeof(double));
    if (s == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    hesap3(ro, &V, s);

    tutanakBasligi(muh, sicil);
    printf("Deney 3 : Kutle Olcumu (V = %.6f m^3)\n", V);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : m = %.2f kg\n", *(ad + i), *(s + i));

    enYuksekEnDusukYaz(ad, s, "kg");
    if (V == 0)
        printf("Yorum: Hacim sifir oldugu icin tum malzemelerin kutlesi 0 kg cikti.\n");
    else
        printf("Yorum: Ayni hacimde ozkutlesi buyuk olan malzeme daha agirdir.\n");
    free(s);
}

void hesap4(const double *ro, const double *c, const double *V, double *s){
    double kutle;
    int i;
    for(i=0;i<N;i++){
        kutle = *(ro+i)* (*V);
        *(s+i) = kutle * *(c+i);
    }
}

void deney4(const char **ad, const double *ro, const double *c,
            const char *muh, const char *sicil){

    int i;
    double *s;
    double V;

    V = pozitifOku("Hacim V (m^3): ");

    s = malloc(N * sizeof(double));
    if (s == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    hesap4(ro, c, &V, s);

    tutanakBasligi(muh, sicil);
    printf("Deney 4 : Isi Sigasi (V = %.6f m^3)\n", V );
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : C = %.2f J/K\n", *(ad + i), *(s + i));

    enYuksekEnDusukYaz(ad, s, "J/K");
    if (V == 0)
        printf("Yorum: Hacim sifir oldugu icin tum malzemelerin isi sigasi 0 J/K cikti.\n");
    else
        printf("Yorum: Isi sigasi buyuk olan malzemeyi 1 K isitmak icin daha cok enerji gerekir.\n");
    free(s);
}

void hesap5(const double *alfa, const double *L0, const double *dT, double *s){
    int i;
    for (i = 0; i < N; i++)
        *(s + i) = (*L0) * *(alfa + i) * (*dT) * 1000;
}

void deney5(const char **ad, const double *alfa, const char *muh, const char *sicil){
    double L0, dT;
    double *s;
    int i;

    L0  = pozitifOku("Ilk boy L0 (m): ");
    dT = sayiOku("Sicaklik degisimi dT (C): ");

    s = malloc(N * sizeof(double));
    if (s == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    hesap5(alfa, &L0, &dT, s);

    tutanakBasligi(muh, sicil);
    printf("Deney 5 : Boyca Uzama (L0 = %.6f m, dT = %.2f C)\n", L0, dT);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : dL = %.2f mm  L = %.6f m\n", *(ad + i), *(s + i), L0 + *(s + i) / 1000);

    enYuksekEnDusukYaz(ad, s, "mm");
    if (dT < 0)
        printf("Yorum: Sogudugu icin cubuk kisaldi. Alfasi buyuk olan daha cok kisalir.\n");
    else if (dT > 0)
        printf("Yorum: Isindigi icin cubuk uzadi. Alfasi buyuk olan daha cok uzar.\n");
    else
        printf("Yorum: Sicaklik degismedi, cubugun boyu degismedi.\n");

    free(s);
}

void hesap6(const double *alfa, const double *V0, const double *dT, double *s){

    int i;
    for(i=0;i<N;i++)
        *(s+i)=(*V0)*3* *(alfa+i)*(*dT)*1e6;
}

void deney6(const char **ad, const double *alfa, const char *muh, const char *sicil){
    double V0 = pozitifOku("Ilk hacim V0 (m^3): ");
    double dT = sayiOku("Sicaklik degisimi dT (C): ");
    int i;
    double *s;

    s = malloc(N * sizeof(double));
    if (s == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    hesap6(alfa, &V0, &dT, s);

    tutanakBasligi(muh, sicil);
    printf("Deney 6 : Hacimce Genlesme (V0 = %.6f m^3, dT = %.2f C)\n",V0 ,dT);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : dV = %.2f cm^3\n", *(ad + i), *(s + i));

    enYuksekEnDusukYaz(ad, s, "cm^3");
    if (dT > 0)
        printf("Yorum: Malzemeler isinip genlesti. Alfa'si buyuk olan daha cok genlesir.\n");
    else if (dT < 0)
        printf("Yorum: Malzemeler sogudu ve buzuldu (dV negatif).\n");
    else
        printf("Yorum: Sicaklik degismedi. Malzemelerin hacmi degismedi.\n");

    free(s);

}

void hesap7(const double *k, const double *A, const double *d,
            const double *T1, const double *T2, double *s){

    int i;
    for(i=0;i<N;i++)
        *(s+i)=*(k+i) * (*A) * (*T1 - *T2) / (*d);

}

void deney7(const char **ad, const double *k, const char *muh, const char *sicil){
    double A = pozitifOku("Levha alani (A) (m^2): ");
    double d = sifirdanFarkliOku("Levha kalinligi (d) (m): ");
    double T1 = sayiOku("Sicak taraf (T1) (C): ");
    double T2 = sayiOku("Soguk taraf (T2) (C): ");
    double *s;
    int i;

    s = malloc(N * sizeof(double));
    if (s == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    hesap7(k, &A, &d, &T1, &T2, s);

    tutanakBasligi(muh, sicil);
    printf("Deney 7 : Isi Iletimi (A = %.2f m^2, d = %.4f m, T1 = %.2f C, T2 = %.2f C)\n", A, d, T1, T2);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : P = %.2f W\n", *(ad + i), *(s + i));

    enYuksekEnDusukYaz(ad, s, "W");
    if (T1 > T2)
        printf("Yorum: T1 daha sicak, isi akisi T1'den T2'ye. k'si buyuk olan daha iyi iletir.\n");
    else if (T1 < T2)
        printf("Yorum: T2 daha sicak, isi akisi T2'den T1'e. (P negatif).\n");
    else
        printf("Yorum: Iki taraf ayni sicaklikta, isi akisi yok.\n");

    free(s);

}

void hesap8(const double *c, const double *m, const double *dT, const double *P, double *s){
    int i;
    for (i = 0; i < N; i++)
       *(s + i) = ((*dT) * *(c + i) * (*m))/(*P);
}

void deney8(const char **ad, const double *c, const char *muh, const char *sicil){
    int i;
    int saniye;
    double m, dT, P;
    double *s;

    m  = pozitifOku("Kutle m (kg): ");

    dT = sayiOku("Sicaklik artisi dT (C): ");
    while (dT < 0) {
        printf("Isitici sogutma yapamaz! dT negatif olamaz, lutfen eksi olmayan bir deger girin.\n");
        dT = sayiOku("Sicaklik artisi dT (C): ");
    }

    P  = sifirdanFarkliOku("Isitici gucu P (W): ");

    s = malloc(N * sizeof(double));
    if (s == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    hesap8(c, &m, &dT, &P, s);

    tutanakBasligi(muh, sicil);
    printf("Deney 8 : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", m, dT, P);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++) {
        saniye = (int) (*(s + i) + 0.5);
        printf("%-10s : t = %.2f s  (%d:%02d dk:sn)\n",
               *(ad + i), *(s + i), saniye / 60, saniye % 60);
    }

    enYuksekEnDusukYaz(ad, s, "s");
    if (*(s + 0) > 0)
        printf("Yorum: Ozgul isisi buyuk olani isitmak daha uzun surer.\n");
    else
        printf("Yorum: Kutle veya sicaklik artisi sifir oldugu icin sure sifir.\n");

    free(s);
}

void hesap9(const double *c,const double *m1, const double *T1, const double* m2, const double* T2, double* s){

    int i;
    for(i=0;i<N;i++)
        *(s+i)=((*m1)* *(c+i)*(*T1) + (*m2)*(C_SU)*(*T2)) / ((*m1)* *(c+i) + (*m2)*(C_SU));

}

void deney9(const char **ad, const double *c, const char *muh, const char *sicil){

    double m1 = pozitifOku("Malzeme kutlesi (m1) (kg): ");
    double m2 = pozitifOku("Su kutlesi (m2) (kg): ");
    double T1 = sayiOku("Malzeme sicakligi (T1) (C): ");
    double T2 = sayiOku("Su sicakligi (T2) (C): ");
    double *s;
    int i;

    while (m1 == 0 && m2 == 0) {
        printf("m1 ve m2 ayni anda sifir olamaz! Tekrar girin.\n");
        m1 = pozitifOku("Malzeme kutlesi (m1) (kg): ");
        m2 = pozitifOku("Su kutlesi (m2) (kg): ");
    }

    s = malloc(N * sizeof(double));
    if (s == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    hesap9(c, &m1, &T1, &m2, &T2, s);

    tutanakBasligi(muh, sicil);
    printf("Deney 9 : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C)\n", m1, T1, m2, T2);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : T_son = %.2f C\n", *(ad + i), *(s + i));

    enYuksekEnDusukYaz(ad, s, "C");
    if (T1 > T2)
        printf("Yorum: Malzeme isi verdi, su isi aldi.\n");
    else if (T1 < T2)
        printf("Yorum: Su isi verdi, malzeme isi aldi.\n");
    else
        printf("Yorum: Sicakliklar esit, isi alisverisi olmadi.\n");

    free(s);

}

int main(void){
    const char *malzemeler[N] = { "Aluminyum", "Bakir", "Demir", "Gumus",
                                  "Altin", "Kursun", "Titanyum", "Cam" };
    const double c[N]    = { 900, 385, 450, 235, 129, 128, 523, 840 };
    const double ro[N]   = { 2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500 };
    const double alfa[N] = { 23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6 };
    const double k[N]    = { 237, 401, 80, 429, 318, 35, 22, 1.0 };

    char muh[50], sicil[20];
    int secim, sayac = 0;

    printf("=== MALZEME LABORATUVARI ISIL DENEY SIMULASYONU ===\n");
    printf("Muhendis adi: ");
    fgets(muh, 50, stdin);
    *(muh + strlen(muh) - 1) = '\0';
    printf("Sicil no: ");
    fgets(sicil, 20, stdin);
    *(sicil + strlen(sicil) - 1) = '\0';

    do {
        printf("\n========= DENEY MENUSU =========\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis\n");
        printf("Seciminiz: ");

        if (scanf("%d", &secim) != 1) {
            while (getchar() != '\n');
            secim = -1;
        }

        switch (secim) {
        case 1: deney1(malzemeler, c, muh, sicil); break;
        case 2: deney2(malzemeler, c, muh, sicil); break;
        case 3: deney3(malzemeler, ro, muh, sicil); break;
        case 4: deney4(malzemeler, ro, c, muh, sicil); break;
        case 5: deney5(malzemeler, alfa, muh, sicil); break;
        case 6: deney6(malzemeler, alfa, muh, sicil); break;
        case 7: deney7(malzemeler, k, muh, sicil); break;
        case 8: deney8(malzemeler, c, muh, sicil); break;
        case 9: deney9(malzemeler, c, muh, sicil); break;
        case 0: break;
        default: printf("Gecersiz secim! 0-9 arasi bir sayi girin.\n");
        }

        if (secim >= 1 && secim <= 9)
            sayac++;
    } while (secim != 0);

    printf("\n========== OTURUM OZETI ==========\n");
    printf("Muhendis : %s\n", muh);
    printf("Sicil No : %s\n", sicil);
    printf("Yapilan deney sayisi: %d\n", sayac);
    return 0;
}
