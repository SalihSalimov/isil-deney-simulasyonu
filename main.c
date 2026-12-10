//BLM0111 Algoritmalar ve Programlama - Proje Ödevi
//Konumuz: MALZEME LABORATUVARI ISIL DENEY SİMÜLASYONU

//Program ne yapar?
//1) Mühendisin adını, soyadını ve sicil numarasını alır.
//2) 9 deneylik bir menü gösterir ve bir seçim ister.
//3) Seçilen deney için gereken değerleri kullanıcıdan alır.
//4) Hesabı 8 malzemenin her biri için yapar ve "deney tutanağı" olarak yazdırır.
//5) En yüksek ve en düşük sonucu veren malzemeyi yazar.
//6) Menüde 0 girilince kaç deney yapıldığını yazıp kapanır.

//Ödevin zorunlu kuralları ve kodda uygulandığı yerler:
//- struct yok: malzeme bilgileri main içindeki 5 paralel dizide tutulur.
//- Köşeli parantez sadece dizi TANIMLARINDA var. Elemanlara hep *(dizi+i) ile erişilir.
//- Her deney ayrı fonksiyondur; diziler ve girilen değerler pointer olarak gönderilir.
//- Her deneyde sonuç dizisi malloc ile ayrılır, NULL kontrolü yapılır, sonunda free edilir.
//- Negatif olamayacak değerler ternary operatör (?:) ile pozitife çevrilir (pozitif_oku).
//- Sıfıra bölme oluşturacak değerler do-while ile yeniden istenir (main içinde).

#include <stdio.h>
#include <stdlib.h> //malloc, free, atof
#include <string.h> //strlen

//Laboratuvardaki malzeme sayısı. Döngülerde ve malloc'ta kullanılır.
const int MALZEME_SAYISI=8;

//Suyun özgül ısısı (J/kg.K). Deney 9'da kullanılır.
const double C_SU=4186;

//============================================================
//BÖLÜM 1: GİRİŞ (KLAVYEDEN OKUMA) FONKSİYONLARI
//============================================================

//Ekrana mesajı yazar ve kullanıcıdan bir sayı okur.
//Sayı önce metin olarak okunur, sonra atof() ile double'a çevrilir.
//Böylece yanlışlıkla harf girilse bile program takılmaz (harf 0 kabul edilir).
//Okunan sayı, pointer ile gönderilen değişkenin içine yazılır.
void sayi_oku(const char *mesaj,double *sayi){
    char metin[50];

    printf("%s",mesaj);
    scanf("%s",metin);
    *sayi=atof(metin);
}

//Negatif olamayacak değerler için kullanılır (kütle, uzunluk, alan, hacim, kalınlık, güç).
//Negatif bir sayı girilirse TERNARY operatör ile pozitife çevrilir.
//Ödev kuralı: bu iş için if, abs ve fabs kullanmak yasak.
void pozitif_oku(const char *mesaj,double *sayi){
    sayi_oku(mesaj,sayi);

    //Sayı negatifse bilgi notu yazılır, değilse boş metin yazılır.
    printf("%s", (*sayi<0) ? "  NOT: Negatif deger girildi, pozitife cevrildi.\n" : "");

    //Sayı negatifse işareti değiştirilir, değilse aynen bırakılır.
    *sayi=(*sayi<0) ? -(*sayi) : *sayi;
}

//Menü seçimini okur ve geçerli bir seçim (0-9) gelene kadar tekrar sorar.
//Seçim metin olarak okunur. Geçerli olması için:
//  - tek karakter olmalı (böylece 12 veya -3 kabul edilmez),
//  - o karakter '0' ile '9' arasında olmalı.
//Karakterden sayıya geçiş: '7'-'0' = 7
int secim_oku(){
    char metin[50];
    int gecerli;

    do{
        printf("Seciminiz (0-9): ");
        scanf("%s",metin);

        gecerli=(strlen(metin)==1 && *metin>='0' && *metin<='9');
        if(!gecerli)
            printf("  UYARI: Menude boyle bir secim yok. 0 ile 9 arasinda bir sayi giriniz.\n");
    }while(!gecerli);

    return *metin-'0';
}

//============================================================
//BÖLÜM 2: YAZDIRMA FONKSİYONLARI
//============================================================

//Deney menüsünü ekrana yazar.
void menu_yaz(){
    printf("\n============ DENEY MENUSU ============\n");
    printf(" 1. Isi Miktari Deneyi\n");
    printf(" 2. Sicaklik Degisimi Deneyi\n");
    printf(" 3. Kutle Olcum Deneyi\n");
    printf(" 4. Isi Sigasi Deneyi\n");
    printf(" 5. Boyca Uzama Deneyi\n");
    printf(" 6. Hacimce Genlesme Deneyi\n");
    printf(" 7. Isi Iletimi Deneyi\n");
    printf(" 8. Isitici Suresi Deneyi\n");
    printf(" 9. Isil Denge (Kalorimetre) Deneyi\n");
    printf(" 0. Cikis\n");
    printf("======================================\n");
}

//Deney tutanağının üst kısmını (başlık, mühendis, sicil no) yazar.
void tutanak_basligi(const char *ad,const char *soyad,const char *sicil_no){
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s %s\n",ad,soyad);
    printf("Sicil No : %s\n",sicil_no);
}

//Tutanakta bölümleri ayıran çizgiyi yazar.
void cizgi_ciz(){
    printf("------------------------------------\n");
}

//Malzeme adını yazar ve sonuna boşluk ekleyerek 10 karaktere tamamlar.
//Böylece sonuçlar alt alta hizalı görünür.
//Örnek: "Cam" 3 harf -> arkasına 7 boşluk, "Aluminyum" 9 harf -> arkasına 1 boşluk.
void malzeme_adi_yaz(const char *malzeme_adi){
    printf("%s",malzeme_adi);
    for(int i=strlen(malzeme_adi);i<10;i++)
        printf(" ");
}

//============================================================
//BÖLÜM 3: SONUÇLARI KARŞILAŞTIRMA
//============================================================

//Sonuç dizisindeki en büyük ve en küçük değerin İNDİSİNİ bulur.
//İndisler, pointer ile gönderilen maxIndis ve minIndis değişkenlerine yazılır.
//Karşılaştırma işaretli yapılır (örnek: -1280, -9000'den büyüktür).
//Sadece > ve < kullanıldığı için eşitlik durumunda küçük indisli malzeme kalır.
void enBuyukEnKucuk(const double *sonuclar,int n,int *maxIndis,int *minIndis){
    *maxIndis=0;
    *minIndis=0;

    for(int i=1;i<n;i++){
        if(*(sonuclar+i) > *(sonuclar+*maxIndis))
            *maxIndis=i;
        if(*(sonuclar+i) < *(sonuclar+*minIndis))
            *minIndis=i;
    }
}

//En yüksek ve en düşük sonucu veren malzemeyi bulur ve tutanağa yazar.
void en_yuksek_en_dusuk_yaz(const char **malzemeler,const double *sonuclar,const char *birim){
    int en_buyuk_indis,en_kucuk_indis;

    enBuyukEnKucuk(sonuclar,MALZEME_SAYISI,&en_buyuk_indis,&en_kucuk_indis);

    cizgi_ciz();
    printf("En yuksek : %s (%.2f %s)\n",*(malzemeler+en_buyuk_indis),*(sonuclar+en_buyuk_indis),birim);
    printf("En dusuk  : %s (%.2f %s)\n",*(malzemeler+en_kucuk_indis),*(sonuclar+en_kucuk_indis),birim);
}

//Çoğu deneyde aynı olan sonuç tablosunu yazar.
//Her satır şöyle görünür: "Bakir     : Q = 3850.00 J"
//Sonra en yüksek ve en düşük malzemeyi de yazar.
void sonuclari_yaz(const char **malzemeler,const double *sonuclar,const char *sembol,const char *birim){
    cizgi_ciz();
    for(int i=0;i<MALZEME_SAYISI;i++){
        malzeme_adi_yaz(*(malzemeler+i));
        printf(": %s = %.2f %s\n",sembol,*(sonuclar+i),birim);
    }
    en_yuksek_en_dusuk_yaz(malzemeler,sonuclar,birim);
}

//============================================================
//BÖLÜM 4: DENEY FONKSİYONLARI
//============================================================
//Dokuz deneyin hepsi aynı 5 adımı izler:
//  1) Sonuç dizisi için malloc ile bellek ayır, NULL ise uyar ve çık.
//  2) 8 malzeme için formülü hesapla, sonucu diziye yaz.
//  3) Tutanağı (deney adı, girdiler, sonuçlar, en yüksek/en düşük) yazdır.
//  4) Sonucu fiziksel olarak yorumla.
//  5) Belleği free ile geri ver.
//Deney yapıldıysa 1, bellek ayrılamadıysa 0 döndürürler.
//Bu değer main'de yapılan deney sayısına eklenir.

//DENEY 1 - ISI MİKTARI
//Formül: Q = m * c * dT
//Girdiler: kütle (kg), sıcaklık farkı (C). Çıktı: ısı (J)
//Özel kural: dT negatifse Q negatif çıkar ve "cisim ısı verdi" yazılır.
int deney1(const char **malzemeler,const double *ozgul_isi,const double *kutle,const double *sicaklik_farki){
    double *sonuclar=(double *)malloc(sizeof(double)*MALZEME_SAYISI);
    if(sonuclar==NULL){
        printf("  UYARI: Yetersiz bellek alani, deney yapilamadi!\n");
        return 0;
    }

    for(int i=0;i<MALZEME_SAYISI;i++)
        *(sonuclar+i)=(*kutle) * (*(ozgul_isi+i)) * (*sicaklik_farki);

    printf("Deney 1  : Isi Miktari (m = %.2f kg, dT = %.2f C)\n",*kutle,*sicaklik_farki);
    sonuclari_yaz(malzemeler,sonuclar,"Q","J");

    if(*sicaklik_farki<0)
        printf("Yorum    : Q negatif, cisim isi verdi (sogudu).\n");
    else if(*sicaklik_farki>0)
        printf("Yorum    : Q pozitif, cisim isi aldi (isindi).\n");
    else
        printf("Yorum    : Sicaklik degismedi, isi alisverisi yok.\n");
    printf("           Ozgul isisi buyuk olan malzeme ayni sicaklik\n");
    printf("           degisimi icin daha cok isi ister.\n");

    free(sonuclar);
    return 1;
}

//DENEY 2 - SICAKLIK DEĞİŞİMİ
//Formül: dT = Q / (m * c)
//Girdiler: ısı (J), kütle (kg). Çıktı: sıcaklık değişimi (C)
//Özel kural: kütle 0 olamaz (main'de yeniden istenir). Q negatif olabilir.
int deney2(const char **malzemeler,const double *ozgul_isi,const double *isi,const double *kutle){
    double *sonuclar=(double *)malloc(sizeof(double)*MALZEME_SAYISI);
    if(sonuclar==NULL){
        printf("  UYARI: Yetersiz bellek alani, deney yapilamadi!\n");
        return 0;
    }

    for(int i=0;i<MALZEME_SAYISI;i++)
        *(sonuclar+i)=(*isi) / ((*kutle) * (*(ozgul_isi+i)));

    printf("Deney 2  : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n",*isi,*kutle);
    sonuclari_yaz(malzemeler,sonuclar,"dT","C");

    if(*isi<0)
        printf("Yorum    : Q negatif, cisimden isi alindi; sicaklik dustu.\n");
    else
        printf("Yorum    : Ozgul isisi kucuk olan malzeme ayni isiyla daha cok isinir.\n");

    free(sonuclar);
    return 1;
}

//DENEY 3 - KÜTLE ÖLÇÜMÜ
//Formül: m = ro * V
//Girdi: hacim (m3). Çıktı: kütle (kg)
int deney3(const char **malzemeler,const double *ozkutle,const double *hacim){
    double *sonuclar=(double *)malloc(sizeof(double)*MALZEME_SAYISI);
    if(sonuclar==NULL){
        printf("  UYARI: Yetersiz bellek alani, deney yapilamadi!\n");
        return 0;
    }

    for(int i=0;i<MALZEME_SAYISI;i++)
        *(sonuclar+i)=(*(ozkutle+i)) * (*hacim);

    printf("Deney 3  : Kutle Olcumu (V = %.6f m3)\n",*hacim);
    sonuclari_yaz(malzemeler,sonuclar,"m","kg");
    printf("Yorum    : Ayni hacimde ozkutlesi buyuk olan malzeme daha agirdir.\n");

    free(sonuclar);
    return 1;
}

//DENEY 4 - ISI SIĞASI
//Formül: C = ro * V * c
//Girdi: hacim (m3). Çıktı: ısı sığası (J/K)
//Önce kütle bulunur (ro * V), sonra özgül ısı ile çarpılır.
//Bu deneyde iki malzeme dizisi (özkütle ve özgül ısı) birlikte kullanılır.
int deney4(const char **malzemeler,const double *ozgul_isi,const double *ozkutle,const double *hacim){
    double kutle;
    double *sonuclar=(double *)malloc(sizeof(double)*MALZEME_SAYISI);
    if(sonuclar==NULL){
        printf("  UYARI: Yetersiz bellek alani, deney yapilamadi!\n");
        return 0;
    }

    for(int i=0;i<MALZEME_SAYISI;i++){
        kutle=(*(ozkutle+i)) * (*hacim);
        *(sonuclar+i)=kutle * (*(ozgul_isi+i));
    }

    printf("Deney 4  : Isi Sigasi (V = %.6f m3)\n",*hacim);
    sonuclari_yaz(malzemeler,sonuclar,"C","J/K");
    printf("Yorum    : Isi sigasi, cismin sicakligini 1 K artirmak icin\n");
    printf("           gereken isidir. Hem ozkutleye hem ozgul isiya baglidir.\n");

    free(sonuclar);
    return 1;
}

//DENEY 5 - BOYCA UZAMA
//Formül: dL = L0 * alfa * dT  ve  L = L0 + dL
//Girdiler: ilk boy (m), sıcaklık farkı (C). Çıktı: uzama dL (mm), son boy L (m)
//Sonuç dizisine dL (mm) yazılır. L, 6 ondalık basamakla yazdırılır.
int deney5(const char **malzemeler,const double *uzama_katsayisi,const double *ilk_boy,const double *sicaklik_farki){
    double son_boy;
    double *sonuclar=(double *)malloc(sizeof(double)*MALZEME_SAYISI);
    if(sonuclar==NULL){
        printf("  UYARI: Yetersiz bellek alani, deney yapilamadi!\n");
        return 0;
    }

    //1 m = 1000 mm olduğu için sonuç 1000 ile çarpılır.
    for(int i=0;i<MALZEME_SAYISI;i++)
        *(sonuclar+i)=(*ilk_boy) * (*(uzama_katsayisi+i)) * (*sicaklik_farki) * 1000;

    printf("Deney 5  : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n",*ilk_boy,*sicaklik_farki);
    cizgi_ciz();
    for(int i=0;i<MALZEME_SAYISI;i++){
        //Dizideki uzama mm cinsinden; son boyu metre bulmak için 1000'e bölünür.
        son_boy=(*ilk_boy) + (*(sonuclar+i))/1000;

        malzeme_adi_yaz(*(malzemeler+i));
        printf(": dL = %.2f mm , L = %.6f m\n",*(sonuclar+i),son_boy);
    }
    en_yuksek_en_dusuk_yaz(malzemeler,sonuclar,"mm");

    if(*sicaklik_farki<0)
        printf("Yorum    : dT negatif, cubuk sogudu ve boyu kisaldi.\n");
    else
        printf("Yorum    : Uzama katsayisi buyuk olan malzeme daha cok uzar.\n");

    free(sonuclar);
    return 1;
}

//DENEY 6 - HACİMCE GENLEŞME
//Formül: dV = V0 * (3 * alfa) * dT
//Girdiler: ilk hacim (m3), sıcaklık farkı (C). Çıktı: hacim değişimi (cm3)
//Katı malzemelerde hacimce genleşme katsayısı yaklaşık 3*alfa alınır.
int deney6(const char **malzemeler,const double *uzama_katsayisi,const double *ilk_hacim,const double *sicaklik_farki){
    double *sonuclar=(double *)malloc(sizeof(double)*MALZEME_SAYISI);
    if(sonuclar==NULL){
        printf("  UYARI: Yetersiz bellek alani, deney yapilamadi!\n");
        return 0;
    }

    //1 m3 = 1000000 cm3 olduğu için sonuç 1000000 ile çarpılır.
    for(int i=0;i<MALZEME_SAYISI;i++)
        *(sonuclar+i)=(*ilk_hacim) * (3 * (*(uzama_katsayisi+i))) * (*sicaklik_farki) * 1000000;

    printf("Deney 6  : Hacimce Genlesme (V0 = %.6f m3, dT = %.2f C)\n",*ilk_hacim,*sicaklik_farki);
    sonuclari_yaz(malzemeler,sonuclar,"dV","cm3");

    if(*sicaklik_farki<0)
        printf("Yorum    : dT negatif, cisim sogudu ve hacmi kuculdu.\n");
    else
        printf("Yorum    : Uzama katsayisi buyuk olan malzemenin hacmi daha cok artar.\n");

    free(sonuclar);
    return 1;
}

//DENEY 7 - ISI İLETİMİ (Fourier yasası)
//Formül: P = k * A * (T1 - T2) / d
//Girdiler: alan (m2), kalınlık (m), sıcak taraf T1 (C), soğuk taraf T2 (C). Çıktı: güç (W)
//Özel kural: kalınlık 0 olamaz (main'de yeniden istenir).
int deney7(const char **malzemeler,const double *isi_iletkenligi,const double *alan,const double *kalinlik,
           const double *sicaklik_1,const double *sicaklik_2){
    double *sonuclar=(double *)malloc(sizeof(double)*MALZEME_SAYISI);
    if(sonuclar==NULL){
        printf("  UYARI: Yetersiz bellek alani, deney yapilamadi!\n");
        return 0;
    }

    for(int i=0;i<MALZEME_SAYISI;i++)
        *(sonuclar+i)=(*(isi_iletkenligi+i)) * (*alan) * (*sicaklik_1 - *sicaklik_2) / (*kalinlik);

    printf("Deney 7  : Isi Iletimi (A = %.2f m2, d = %.4f m,\n",*alan,*kalinlik);
    printf("           T1 = %.2f C, T2 = %.2f C)\n",*sicaklik_1,*sicaklik_2);
    sonuclari_yaz(malzemeler,sonuclar,"P","W");

    if(*sicaklik_1 < *sicaklik_2)
        printf("Yorum    : T1 < T2 oldugu icin P negatif, isi ters yonde akiyor.\n");
    else
        printf("Yorum    : Isi iletkenligi buyuk olan malzeme isiyi daha hizli iletir.\n");

    free(sonuclar);
    return 1;
}

//DENEY 8 - ISITICI SÜRESİ
//Formül: t = m * c * dT / P
//Girdiler: kütle (kg), sıcaklık artışı (C), ısıtıcı gücü (W). Çıktı: süre (s ve dakika:saniye)
//Özel kural: P 0 olamaz, dT negatif olamaz (main'de yeniden istenir).
int deney8(const char **malzemeler,const double *ozgul_isi,const double *kutle,const double *sicaklik_farki,
           const double *guc){
    int dakika;
    double saniye;
    double *sonuclar=(double *)malloc(sizeof(double)*MALZEME_SAYISI);
    if(sonuclar==NULL){
        printf("  UYARI: Yetersiz bellek alani, deney yapilamadi!\n");
        return 0;
    }

    for(int i=0;i<MALZEME_SAYISI;i++)
        *(sonuclar+i)=(*kutle) * (*(ozgul_isi+i)) * (*sicaklik_farki) / (*guc);

    printf("Deney 8  : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n",*kutle,*sicaklik_farki,*guc);
    cizgi_ciz();
    for(int i=0;i<MALZEME_SAYISI;i++){
        //Toplam saniye 60'a bölünüp tam kısmı alınır: dakika.
        //Geriye kalan kısım: saniye. Örnek: 135 s -> 2 dk : 15.00 sn
        dakika=(int)(*(sonuclar+i)/60);
        saniye=*(sonuclar+i) - dakika*60;

        malzeme_adi_yaz(*(malzemeler+i));
        printf(": t = %.2f s (%d dk : %.2f sn)\n",*(sonuclar+i),dakika,saniye);
    }
    en_yuksek_en_dusuk_yaz(malzemeler,sonuclar,"s");
    printf("Yorum    : Ozgul isisi buyuk olan malzemeyi isitmak daha uzun surer.\n");

    free(sonuclar);
    return 1;
}

//DENEY 9 - ISIL DENGE (KALORİMETRE)
//Formül: Tson = (m1*c*T1 + m2*c_su*T2) / (m1*c + m2*c_su)
//Girdiler: malzemenin kütlesi m1 ve sıcaklığı T1, suyun kütlesi m2 ve sıcaklığı T2.
//Çıktı: denge sıcaklığı (C)
//Özel kural: m1 ve m2 birlikte 0 olamaz (main'de yeniden istenir).
int deney9(const char **malzemeler,const double *ozgul_isi,const double *kutle_1,const double *sicaklik_1,
           const double *kutle_2,const double *sicaklik_2){
    double pay,payda;
    double *sonuclar=(double *)malloc(sizeof(double)*MALZEME_SAYISI);
    if(sonuclar==NULL){
        printf("  UYARI: Yetersiz bellek alani, deney yapilamadi!\n");
        return 0;
    }

    for(int i=0;i<MALZEME_SAYISI;i++){
        pay=(*kutle_1) * (*(ozgul_isi+i)) * (*sicaklik_1) + (*kutle_2) * C_SU * (*sicaklik_2);
        payda=(*kutle_1) * (*(ozgul_isi+i)) + (*kutle_2) * C_SU;
        *(sonuclar+i)=pay/payda;
    }

    printf("Deney 9  : Isil Denge (m1 = %.2f kg, T1 = %.2f C,\n",*kutle_1,*sicaklik_1);
    printf("           m2 = %.2f kg, T2 = %.2f C)\n",*kutle_2,*sicaklik_2);
    sonuclari_yaz(malzemeler,sonuclar,"Tson","C");

    if(*sicaklik_1 > *sicaklik_2)
        printf("Yorum    : Malzeme isi verdi, su isi aldi.\n");
    else if(*sicaklik_1 < *sicaklik_2)
        printf("Yorum    : Su isi verdi, malzeme isi aldi.\n");
    else
        printf("Yorum    : Isi alisverisi olmadi.\n");

    free(sonuclar);
    return 1;
}

//============================================================
//BÖLÜM 5: ANA PROGRAM
//============================================================

int main(){
    //MALZEME VERİLERİ (paralel diziler)
    //Beş dizide de aynı indis aynı malzemeyi gösterir: 0 = Alüminyum ... 7 = Cam
    const char *malzemeler[8]={"Aluminyum","Bakir","Demir","Gumus","Altin","Kursun","Titanyum","Cam"};
    double ozgul_isi[8]={900,385,450,235,129,128,523,840}; //J/kg.K
    double ozkutle[8]={2700,8960,7870,10490,19300,11340,4510,2500}; //kg/m3
    double uzama_katsayisi[8]={0.000023,0.000017,0.000012,0.000019,
                               0.000014,0.000029,0.0000086,0.000009}; //1/K
    double isi_iletkenligi[8]={237,401,80,429,318,35,22,1}; //W/m.K

    //MÜHENDİS BİLGİLERİ
    char ad[50],soyad[50],sicil_no[50];

    //MENÜ DEĞİŞKENLERİ
    int secim;
    int deney_sayisi=0; //bu oturumda yapılan deney sayısı

    //KULLANICIDAN ALINAN DEĞERLER
    double kutle,isi,hacim,ilk_boy,ilk_hacim,alan,kalinlik,guc;
    double sicaklik_farki,sicaklik_1,sicaklik_2;
    double kutle_1,kutle_2;

    //1. ADIM: Mühendis bilgileri alınır.
    printf("=== MALZEME LABORATUVARI ISIL DENEY SIMULASYONU ===\n\n");
    printf("Muhendisin adi        : ");
    scanf("%s",ad);
    printf("Muhendisin soyadi     : ");
    scanf("%s",soyad);
    printf("Laboratuvar sicil no  : ");
    scanf("%s",sicil_no);

    //2. ADIM: Kullanıcı 0 girene kadar menü tekrar tekrar gösterilir.
    do{
        menu_yaz();
        secim=secim_oku();

        //3. ADIM: Seçilen deneyin değerleri okunur ve deney fonksiyonu çağrılır.
        //Değerler fonksiyona & ile (adresleri) gönderilir.
        //Deney fonksiyonu 1 döndürürse deney sayısı 1 artar.
        switch(secim){
            case 1: //Isı miktarı: m, dT
                pozitif_oku("Cismin kutlesi m (kg)       : ",&kutle);
                sayi_oku("Sicaklik degisimi dT (C)    : ",&sicaklik_farki);

                tutanak_basligi(ad,soyad,sicil_no);
                deney_sayisi+=deney1(malzemeler,ozgul_isi,&kutle,&sicaklik_farki);
                break;

            case 2: //Sıcaklık değişimi: Q, m
                sayi_oku("Cisme verilen isi Q (J)     : ",&isi);

                //Kütle 0 ise sıfıra bölme olur; 0 olmayan bir değer gelene kadar sorulur.
                do{
                    pozitif_oku("Cismin kutlesi m (kg)       : ",&kutle);
                    if(kutle==0)
                        printf("  UYARI: Kutle sifir olamaz (sifira bolme). Yeniden giriniz.\n");
                }while(kutle==0);

                tutanak_basligi(ad,soyad,sicil_no);
                deney_sayisi+=deney2(malzemeler,ozgul_isi,&isi,&kutle);
                break;

            case 3: //Kütle ölçümü: V
                pozitif_oku("Numunenin hacmi V (m3)      : ",&hacim);

                tutanak_basligi(ad,soyad,sicil_no);
                deney_sayisi+=deney3(malzemeler,ozkutle,&hacim);
                break;

            case 4: //Isı sığası: V
                pozitif_oku("Numunenin hacmi V (m3)      : ",&hacim);

                tutanak_basligi(ad,soyad,sicil_no);
                deney_sayisi+=deney4(malzemeler,ozgul_isi,ozkutle,&hacim);
                break;

            case 5: //Boyca uzama: L0, dT
                pozitif_oku("Cubugun ilk boyu L0 (m)     : ",&ilk_boy);
                sayi_oku("Sicaklik degisimi dT (C)    : ",&sicaklik_farki);

                tutanak_basligi(ad,soyad,sicil_no);
                deney_sayisi+=deney5(malzemeler,uzama_katsayisi,&ilk_boy,&sicaklik_farki);
                break;

            case 6: //Hacimce genleşme: V0, dT
                pozitif_oku("Cismin ilk hacmi V0 (m3)    : ",&ilk_hacim);
                sayi_oku("Sicaklik degisimi dT (C)    : ",&sicaklik_farki);

                tutanak_basligi(ad,soyad,sicil_no);
                deney_sayisi+=deney6(malzemeler,uzama_katsayisi,&ilk_hacim,&sicaklik_farki);
                break;

            case 7: //Isı iletimi: A, d, T1, T2
                pozitif_oku("Levhanin alani A (m2)       : ",&alan);

                //Kalınlık 0 ise sıfıra bölme olur; yeniden istenir.
                do{
                    pozitif_oku("Levhanin kalinligi d (m)    : ",&kalinlik);
                    if(kalinlik==0)
                        printf("  UYARI: Kalinlik sifir olamaz (sifira bolme). Yeniden giriniz.\n");
                }while(kalinlik==0);

                sayi_oku("Sicak taraf T1 (C)          : ",&sicaklik_1);
                sayi_oku("Soguk taraf T2 (C)          : ",&sicaklik_2);

                tutanak_basligi(ad,soyad,sicil_no);
                deney_sayisi+=deney7(malzemeler,isi_iletkenligi,&alan,&kalinlik,&sicaklik_1,&sicaklik_2);
                break;

            case 8: //Isıtıcı süresi: m, dT, P
                pozitif_oku("Cismin kutlesi m (kg)       : ",&kutle);

                //Isıtıcı soğutma yapamaz; dT negatifse yeniden istenir.
                do{
                    sayi_oku("Sicaklik artisi dT (C)      : ",&sicaklik_farki);
                    if(sicaklik_farki<0)
                        printf("  UYARI: Isitici sogutma yapamaz, dT negatif olamaz. Yeniden giriniz.\n");
                }while(sicaklik_farki<0);

                //Güç 0 ise sıfıra bölme olur; yeniden istenir.
                do{
                    pozitif_oku("Isiticinin gucu P (W)       : ",&guc);
                    if(guc==0)
                        printf("  UYARI: Guc sifir olamaz (sifira bolme). Yeniden giriniz.\n");
                }while(guc==0);

                tutanak_basligi(ad,soyad,sicil_no);
                deney_sayisi+=deney8(malzemeler,ozgul_isi,&kutle,&sicaklik_farki,&guc);
                break;

            case 9: //Isıl denge: m1, T1, m2, T2
                //İki kütle birlikte 0 ise payda 0 olur; ikisi de yeniden istenir.
                do{
                    pozitif_oku("Malzemenin kutlesi m1 (kg)  : ",&kutle_1);
                    pozitif_oku("Suyun kutlesi m2 (kg)       : ",&kutle_2);
                    if(kutle_1==0 && kutle_2==0)
                        printf("  UYARI: m1 ve m2 birlikte sifir olamaz (sifira bolme). Yeniden giriniz.\n");
                }while(kutle_1==0 && kutle_2==0);

                sayi_oku("Malzemenin sicakligi T1 (C) : ",&sicaklik_1);
                sayi_oku("Suyun sicakligi T2 (C)      : ",&sicaklik_2);

                tutanak_basligi(ad,soyad,sicil_no);
                deney_sayisi+=deney9(malzemeler,ozgul_isi,&kutle_1,&sicaklik_1,&kutle_2,&sicaklik_2);
                break;

            case 0: //Çıkış: oturum özeti yazılır.
                printf("\n========== OTURUM OZETI ==========\n");
                printf("Muhendis : %s %s\n",ad,soyad);
                printf("Sicil No : %s\n",sicil_no);
                printf("Bu oturumda yapilan deney sayisi : %d\n",deney_sayisi);
                printf("Laboratuvar kapatildi. Iyi gunler!\n");
                break;
        }
    }while(secim!=0);

    return 0;
}
