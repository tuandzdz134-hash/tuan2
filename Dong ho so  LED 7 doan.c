#include <16F877A.h> //truy xuat vao file dinh nghia PIC 16F877A
#FUSES HS,NOWDT,NOLVP,NOPROTECT,PUT   
#use delay(clock=12000000) //tan  anh xu dung 12M

#include "ds1307.c" // dinh kem thu vien ds1307
 
#define tang PIN_A0 // tang 
#define giam PIN_A1 // giam 
#define mode PIN_A2 // chinh gio 


const char ma7doan[11]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0xbf}; //khai bao ma 7 doan tich cuc muc thap ( ki tu 8 bit )
//                       0    1    2    3    4    5    6    7    8    9    - 
const char ma_quet[8]={0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f};

byte gio,phut,giay;
byte chinh=0; // chinh thoi gian
byte ct=0; // tao chop tat
int1 bct=0; // bit tao chop tat
int1 np=1; // bit luu co phim nhan (chua co phim nhan)
void quet_led_time(); // khai bao chuong trinh quet led
void quet_phim(); // khai bao chuong trinh quet phim nhan
//======================================== 

void main()
{
   ds1307_init(); // khoi tao giao dong cho RTC DS1307
    ds1307_set_time(12,34,30);
       SETUP_ADC_PORTS(NO_ANALOGS);
   while(true) // vong quet vo han cua chuong trinh
   {
      if (chinh==0) // khi bien chinh = 0
      {
         ds1307_get_time(gio,phut,giay); // doc gio phut giay tu RTC
      }
      int8 i; // khai bao bien tao vong lap i
      for (i=0;i<50;i++) // vong lap 50 lan (thoi gian khoang 300ms)
      {
         quet_led_time(); // quet led hien thi thoi gian (het 6ms)
         quet_phim(); // quet phim nhan chinh thoi gian
      }
   }
}
//======================================== 
void quet_led_time() // quet led hien thi thoi gian
{
   int8 tam; // khai bao bien tam
   if (chinh!=0) // khi bien chinh khac 0 
   {
      ct++; // tang gia gia tri dem tao chop tat
      if (ct==50) // ghi gia tri dem tao chop tat = 50
      {
         ct=10; // nap lai gia tri dem tao chop tat = 10
         bct=!bct; // dao bit tao chop tat khi chinh
      }
   }
   else // nguoc lai khi bien chinh = 0
   {
      ct=0; // nap gia tri dem tao chop tat = 0
      bct=0; // nap bit chop tat = 0 ( cho phep hien thi lien tuc
   }
      tam = gio/10; // chia gio cho 10 lay phan nguyen hang chuc cua gio
      OUTPUT_B(ma7doan[tam]); // xuat hang chuc gio dang ma 7 doan ra portb
      if(!(bct&&(chinh==1))) // khi dao nguoc gia tri bien chinh = 1 va bit chop tat = 1 thi
         OUTPUT_D(ma_quet[0]); // xuat ma quet led hang chuc gio
      delay_ms(1); // tao thoi gian tre ms 
      OUTPUT_D(0xff); // xoa ma quet led
      
      tam = gio%10; // chia lay du gio cho 10 de lay gia tri hang don vi
      OUTPUT_B(ma7doan[tam]);
      if(!(bct&&(chinh==1)))
         OUTPUT_D(ma_quet[1]);
      delay_ms(1); // tao thoi gian tre ms 
      OUTPUT_D(0xff);
      
      tam = phut/10;
      OUTPUT_B(ma7doan[tam]);
      if(!(bct&&(chinh==2)))
         OUTPUT_D(ma_quet[2]);
      delay_ms(1); // tao thoi gian tre ms 
      OUTPUT_D(0xff);
      
      tam = phut%10;
      OUTPUT_B(ma7doan[tam]);
      if(!(bct&&(chinh==2)))
         OUTPUT_D(ma_quet[3]);
      delay_ms(1); // tao thoi gian tre ms 
      OUTPUT_D(0xff);
      
      tam = giay/10;
      OUTPUT_B(ma7doan[tam]);
      if(!(bct&&(chinh==3)))
         OUTPUT_D(ma_quet[4]);
      delay_ms(1); // tao thoi gian tre ms 
      OUTPUT_D(0xff);
      
      tam = giay%10;
      OUTPUT_B(ma7doan[tam]);
      if(!(bct&&(chinh==3)))
         OUTPUT_D(ma_quet[5]);
      delay_ms(1); // tao thoi gian tre ms 
      OUTPUT_D(0xff);
}
//======================================== 
void quet_phim() // quet phim nhan chinh thoi gian
{
   if (np) // thuc hien quet nut nhan khi bit nho phim nhan =1
   {
      if (!input(tang)) // nhan nut tang
      {
         ct=0; // tao chop tat =0
         bct=0; // bit chop tat =0 (cho phep hien thi led)
         np=0; // bit nho co phim nhan = 0, bao da co phim nhan
         switch (chinh) // lua chon tang giam gia tri dua vao bien chinh
         {
            case 1:
            {
               gio++;
               if (gio>=24)
                  gio=0;
               break;
            }
            case 2:
            {
               phut++;
               if (phut>=60)
                  phut=0;
               break;
            }
            case 3:
            {
               giay++;
               if (giay>=60)
                  giay=0;
               break;
            }
         }
      }
//----------------------------------------
      if (!input(giam)) // khi nhan nút giam
      {
         ct=0; // tao chop tat =0
         bct=0; // bit chop tat =0
         np=0; // bit nho co phim nhan = 0, bao da co phim nhan
         switch (chinh) // lua chon tang giam gia tri dua vao bien chinh
         {
            case 1: // khi bien chinh = 1
            {
               gio--; // giam gio
               if (gio==255) // khi gio nho hon 0 tuc = 255 doi voi so 8 bit
                  gio=23; // nap gio lai = 23
               break;
            }
            case 2:
            {
               phut--;
               if (phut==255)
                  phut=59;
               break;
            }
            case 3:
            {
               giay--;
               if (giay==255)
                  giay=59;
               break;
            }
         }
      }
//---------------------------------------- 
      if (!input(mode))
      {
         ct=0;
         bct=0;
         chinh++; // tang bien chinh
         np=0; // bao co phim da nhan
         if (chinh==4) // khi bien chinh = 4
         {
            chinh=0; // nap lai bien chinh = 0
            ds1307_dat_gpg(gio,phut,giay); // nap thoi gian sau khi chinh vao RTC
         }
      }
   }
   else // nguoc lai khi bit nho phim nhan =0 thuc hien quet phim nha
   {
      if(input(mode)&&input(tang)&&input(giam)) // khi tat ca cac phim deu nha
      np=1; // bao khong co phim nhan 
   }
}
//======================================== 
