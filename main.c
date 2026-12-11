#include <stdio.h>
#include <stdlib.h>
void enBuyukEnKucuk(const double *sonuclar,
int n,int *maxIndis,int *minIndis,const char **malzemeler){
     int i;

     *maxIndis=0;
     *minIndis=0;

     for(i=1;i<n;i++){
        if(*(sonuclar+i)>*(sonuclar + *maxIndis)){
            *maxIndis=i;
        }
        if(*(sonuclar+i)<*(sonuclar + *minIndis)){
            *minIndis=i;

        }
    }
    printf("----------------------------------\n");
    printf("En yuksek: %s\n",*(malzemeler+*maxIndis),*(sonuclar+*maxIndis));
    printf("En dusuk: %s\n",*(malzemeler+*minIndis),*(sonuclar+*minIndis));

}
void hacimAl(double *hacim){

     printf("Hacim (V): ");
     scanf("%lf",hacim);

     *hacim= (*hacim<0) ? -(*hacim):*hacim;

}



void isiMiktari(const char **malzemeler,const double *ozgul_isi,double kutle,double deltaT){
    double *sonuclar;
    int i;
    int maxIndis,minIndis;

    kutle=(kutle<0) ? -kutle : kutle;

    sonuclar=malloc(8 * sizeof(double));

    if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return;
    }
    for(i=0;i<8;i++){
        *(sonuclar+i)=kutle*(*(ozgul_isi+i))*deltaT;

    }

    for(i=0;i<8;i++){
        printf("%-12s : Q = %.2f J\n",*(malzemeler+i),*(sonuclar+i));
    }
    if(deltaT<0){
        printf("Cisim isi verdi.\n");
    }
    else if(deltaT>0){
        printf("Cisim isi aldi\n");
    }
    else{
        printf("Isi alisverisi olmadi.\n");
    }

    enBuyukEnKucuk(sonuclar,8,&maxIndis,&minIndis,malzemeler);

    free(sonuclar);
}

void sicaklikDegisimi(const char **malzemeler,const double *ozgul_isi){

     double *sonuclar;
     double Q,kutle;
     int i;
     int maxIndis,minIndis;


     printf("Kutle (m): ");
     scanf("%lf",&kutle);
     kutle=(kutle<0) ? -kutle : kutle;
     while(kutle ==0){
        printf("Kutle 0 olamaz.Tekrar girin:");
        scanf("%lf",&kutle);
        kutle=(kutle<0) ? -kutle : kutle;

     }

     printf("Verilen isi (Q): ");
     scanf("%lf",&Q);
     printf("----------------------------------\n");

     sonuclar=malloc(8 * sizeof(double));

     if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return;

     }
     for(i=0;i<8;i++){
            *(sonuclar+i)=Q / (kutle*(*(ozgul_isi+i)));

         printf("%-12s : DeltaT =%.2lf C\n",*(malzemeler+i),*(sonuclar+i));

     }
     enBuyukEnKucuk(sonuclar,8,&maxIndis,&minIndis,malzemeler);

     free(sonuclar);


}

void kutleOlcum(const char **malzemeler, const double *ozkutle,const double *hacim){

     double *sonuclar;
     int i;
     int maxIndis,minIndis;

     printf("----------------------------------\n");

     sonuclar=malloc(8 * sizeof(double));

     if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return;}
        for(i=0;i<8;i++){
                 *(sonuclar+i)= (*(ozkutle+i))*(*hacim);
        printf("%-12s : Kutle =%.2lf kg\n",*(malzemeler+i),*(sonuclar+i));



        }

      enBuyukEnKucuk(sonuclar,8,&maxIndis,&minIndis,malzemeler);

      free(sonuclar);

}


void isiSigasi(const char **malzemeler, const double *ozkutle, const double *ozgul_isi,const double *hacim){

    double *sonuclar;
    int i;
    int maxIndis,minIndis;

     printf("----------------------------------\n");


     sonuclar=malloc(8 * sizeof(double));

     if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return;}
        for(i=0;i<8;i++){
                *(sonuclar+i) = (*(ozkutle+i))*(*hacim)*(*(ozgul_isi+i));


        printf("%-12s : Isi Sigasi =%.2lf J/K\n",*(malzemeler+i),*(sonuclar+i));
        }

      enBuyukEnKucuk(sonuclar,8,&maxIndis,&minIndis,malzemeler);

      free(sonuclar);

}

void boycaUzama(const char **malzemeler,const double *boyca_uzama_katsayisi,const double *L0,const double *deltaT){

    double *sonuclar;
    double deltaL,sonUzunluk;
    int i;
    int maxIndis,minIndis;

    sonuclar=malloc(8 * sizeof(double));

     if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return;
        }
        printf("----------------------------------\n");
        for(i=0;i<8;i++){
       deltaL = (*L0)* (*(boyca_uzama_katsayisi+i))*(*deltaT);
       *(sonuclar+i)=deltaL * 1000;
       sonUzunluk = (*L0) + deltaL;

       printf("%-12s : Uzama =%.2lf mm | Son Uzunluk : %.6f m\n",*(malzemeler+i),*(sonuclar+i),sonUzunluk);
        }

      enBuyukEnKucuk(sonuclar,8,&maxIndis,&minIndis,malzemeler);

      free(sonuclar);

}

void hacimceGenlesme(const char **malzemeler,const double *boyca_uzama_katsayisi,const double *V0,const double *deltaT){


     double *sonuclar;
     double deltaV;
     int i;
     int maxIndis,minIndis;

     sonuclar=malloc(8 * sizeof(double));

     if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return;
        }
        printf("----------------------------------\n");
        for(i=0;i<8;i++){
       deltaV = (*V0)* (3*(*(boyca_uzama_katsayisi+i)))*(*deltaT);
       *(sonuclar+i)=deltaV * 1000000;

       printf("%-12s : Hacim degisimi =%.2lf cm3\n",*(malzemeler+i),*(sonuclar+i));
        }

      enBuyukEnKucuk(sonuclar,8,&maxIndis,&minIndis,malzemeler);

      free(sonuclar);

}

void isiIletkenligi(const char **malzemeler,const double *isi_iletkenligi,const double *alan,const double *kalinlik,
                    const double *T1,const double *T2){

     double *sonuclar;
     int i;
     int maxIndis,minIndis;

     sonuclar=malloc(8 * sizeof(double));

     if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return;
        }

    printf("----------------------------------\n");
       for(i=0;i<8;i++){

        *(sonuclar+i)= (*(isi_iletkenligi+i))*(*alan) * ((*T1)-(*T2)) / (*kalinlik);


         printf("%-12s : Isi iletim hizi =%.2lf W\n",*(malzemeler+i),*(sonuclar+i));
        }

      enBuyukEnKucuk(sonuclar,8,&maxIndis,&minIndis,malzemeler);

      free(sonuclar);

}

void isiticiSuresi(const char **malzemeler,const double *ozgul_isi){

     double *sonuclar;
     double kutle,deltaT,guc;
     double dakika,saniye;
     int i;
     int maxIndis,minIndis;

     printf("Kutle (m): ");
     scanf("%lf",&kutle);
     kutle=(kutle<0) ? -kutle : kutle;

     printf("Sicaklik degisimi: ");
     scanf("%lf",&deltaT);

     while(deltaT<0){
        printf("Sicaklik degisimi negatif olamaz.Tekrar girin: ");
        scanf("%lf", &deltaT);
     }
     printf("Isiticinin gucu (W): ");
     scanf("%lf",&guc);
     guc = (guc<0) ? -guc : guc;

     while(guc==0){
        printf("Isiticinin gucu 0 olamaz.Tekrar girin.");
        scanf("%lf",&guc);
        guc = (guc<0) ? -guc : guc;

     }

     sonuclar=malloc(8 * sizeof(double));

     if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return;
        }

    printf("----------------------------------\n");

     for(i=0;i<8;i++){
        *(sonuclar+i)=(kutle*(*(ozgul_isi+i))*deltaT)/guc;
     }
        for(i=0;i<8;i++){
            dakika = (int)(*(sonuclar+i)/60);
            saniye = *(sonuclar+i)- dakika*60;

            printf("%-12s : %.2f saniye (%.0f dakika %.2f saniye)\n",*(malzemeler+i),*(sonuclar+i),dakika,saniye);
        }

      enBuyukEnKucuk(sonuclar,8,&maxIndis,&minIndis,malzemeler);

      free(sonuclar);


}

#define suyunozgulisisi 4186.0

void isilDenge(const char **malzemeler,const double *ozgul_isi,double *m1,double *m2,double *T1,double *T2){

     double *sonuclar;
     int i;
     int maxIndis,minIndis;

     printf("Malzemenin kutlesi (kg): ");
     scanf("%lf", m1);
     *m1 = (*m1 < 0) ? -(*m1) : *m1;

     printf("Malzemenin sicakligi (C): ");
     scanf("%lf", T1);

     printf("Suyun kutlesi (kg): ");
     scanf("%lf", m2);
     *m2 = (*m2 < 0) ? -(*m2) : *m2;

     printf("Suyun sicakligi (C): ");
     scanf("%lf", T2);

      while(*m1 == 0 && *m2 == 0) {
        printf("Iki kutle ayni anda sifir olamaz!\n");

        printf("Malzemenin kutlesi (kg): ");
        scanf("%lf", m1);
        *m1 = (*m1 < 0) ? -(*m1) : *m1;

        printf("Suyun kutlesi (kg): ");
        scanf("%lf", m2);
        *m2 = (*m2 < 0) ? -(*m2) : *m2;
    }

    sonuclar = malloc(8 * sizeof(double));

    if(sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    printf("----------------------------------\n");

    for(i = 0; i < 8; i++) {
        *(sonuclar+i) =((*m1) * (*(ozgul_isi+i)) * (*T1) +(*m2) * suyunozgulisisi * (*T2)) /
        ((*m1) * (*(ozgul_isi+i)) + (*m2) * suyunozgulisisi);
    }

    for(i = 0; i < 8; i++) {
        printf("%-12s : Tson = %.2f C\n",*(malzemeler+i), *(sonuclar+i));
    }

    if(*T1 > *T2) {
        printf("Malzeme isi verdi, su isi aldi.\n");
    }
    else if(*T1 < *T2) {
        printf("Malzeme isi aldi, su isi verdi.\n");
    }
    else {
        printf("Isi alisverisi olmadi.\n");
    }

    enBuyukEnKucuk(sonuclar,8,&maxIndis,&minIndis,malzemeler);

    free(sonuclar);
}


int main()
{   int sicilno,deneyno,secim;
    double hacim;
    char muhendis[50];
    const char *malzemeler[8]={"Aluminyum","Bakir","Demir","Gumus","Altin","Kursun","Titanyum","Cam"};
    double ozgul_isi[8]={900,385,450,235,129,128,523,840};
    double ozkutle[8]={2700,8960,7870,10490,19300,11340,4510,2500};
    double boyca_uzama_katsayisi[8]={23e-6,17e-6,12e-6,19e-6,14e-6,29e-6,8.6e-6,9e-6};
    double isi_iletkenligi[8]={237,401,80,429,318,35,22,1.0};




    printf("=========DENEY TUTANAGI=========\n");
    printf("Muhendis : ");
    scanf("%49[^\n]",&muhendis);
    printf("Sicil No : ");
    scanf("%d",&sicilno);
    do{
    printf("\n1.Isi Miktari Deneyi\n");
    printf("2.Sicaklik Degisimi Deneyi\n");
    printf("3.Kutle Olcum Deneyi \n4.Isi Sigasi Deneyi \n");
    printf("5.Boyca Uzama Deneyi \n6.Hacimce Genlesme Deneyi \n");
    printf("7.Isi Iletimi Deneyi \n8.Isitici Suresi Deneyi \n");
    printf("9.Isil Denge (Kalorimetre) Deneyi");

    printf("\nDeney : ");
    scanf("%d",&deneyno);

    switch(deneyno) {

    case 1:
        printf("Isi Miktari Deneyi\n\n");
        double kutle,deltaT;
        printf("Kutle (m): ");
        scanf("%lf",&kutle);
        printf("Sicaklik degisimi: ");
        scanf("%lf",&deltaT);
        printf("----------------------------------\n");
        isiMiktari(malzemeler,ozgul_isi,kutle,deltaT);

        break;

    case 2:
        printf("Sicaklik Degisimi Deneyi\n\n");
        sicaklikDegisimi(malzemeler,ozgul_isi);

        break;

    case 3:
        printf("Kutle Olcum Deneyi \n\n");
        hacimAl(&hacim);
        kutleOlcum(malzemeler,ozkutle,&hacim);

        break;

    case 4:
        printf("Isi Sigasi Deneyi\n\n");
        hacimAl(&hacim);
        isiSigasi(malzemeler,ozkutle,ozgul_isi,&hacim);

        break;

    case 5:{
        printf("Boyca Uzama Deneyi\n\n");
        double L0,deltaT;

        printf("Baslangic uzunlugu (L0): ");
        scanf("%lf",&L0);
        L0 = (L0<0) ? -L0 : L0;
        printf("Sicaklik degisimi: ");
        scanf("%lf",&deltaT);
        boycaUzama(malzemeler,boyca_uzama_katsayisi,&L0,&deltaT);

        break;
    }

    case 6:
        printf("Hacimce Genlesme Deneyi\n\n");
        double deltaT6;
        hacimAl(&hacim);
        printf("Sicaklik degisimi: ");
        scanf("%lf",&deltaT6);

        hacimceGenlesme(malzemeler,boyca_uzama_katsayisi,&hacim,&deltaT6);
        break;

    case 7:{
        printf("Isi Iletimi Deneyi\n\n");
        double alan,kalinlik, T1,T2;

        printf("Kesit alani (A): ");
        scanf("%lf", &alan);
        alan = (alan<0) ? -alan: alan;

        printf("Kalinlik (d): ");
        scanf("%lf", &kalinlik);
        kalinlik = (kalinlik<0) ? -kalinlik: kalinlik;

        while(kalinlik==0){
        printf("Kalinlik sifir olamaz.Tekrar girin: ");
        scanf("%lf", &kalinlik);
        kalinlik = (kalinlik<0) ? -kalinlik: kalinlik;

        }
        printf("Birinci sicaklik: ");
        scanf("%lf",&T1);
        printf("Ikinci sicaklik: ");
        scanf("%lf",&T2);
        isiIletkenligi(malzemeler,isi_iletkenligi,&alan,&kalinlik,&T1,&T2);

        break;
    }
    case 8:
        printf("Isitici Suresi Deneyi\n\n");
        isiticiSuresi(malzemeler,ozgul_isi);

        break;

    case 9:
        printf("Isil Denge (Kalorimetre) Deneyi\n\n");
        double m1, T1, m2, T2;
        isilDenge(malzemeler,ozgul_isi,&m1,&T1,&m2,&T2);

        break;

    case 0:
        printf("Program sonlandirildi.\n\n");
        break;

    default:
        printf("Hatali deney numarasi.Tekrar deneyin.\n\n");

        }
    }while(deneyno!=0);














   return 0;
    }

















