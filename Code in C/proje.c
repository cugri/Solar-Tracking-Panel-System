#include <proje.h>
#fuses HS,NOWDT,NOPROTECT,NOBROWNOUT,NOLVP,NOPUT,NOWRT,NODEBUG,NOCPD 

#use delay(clock=20000000)   

int i;   // for döngüsünde kullanýlacak deðiþken
long int cv = 1450;  // Kullandýðýmýz servonun pwm geniþliði 500-2400 arasýnda olduðu için ve
                     // %50 deðerinde baþlatmak istediðimiz için 1450 deðerinde baþlattýk.
void main (){
   setup_timer_1(T1_DISABLED);      // Timer 1 devre dýþý býrakýldý
   setup_timer_2(T2_DISABLED,0,1);     // Timer 2 devre dýþý býrakýldý
   setup_adc_ports(ALL_ANALOG);     // ADC portlarý analog olarak ayarlandý
   setup_adc(adc_clock_div_16);     // ADC'nin ayarlanmasý
   unsigned long int ldr1, ldr2, fark1, fark2 = 0;    // Sensörden alýnan veriler için deðiþkenler tanýmlandý
   const long int ref = 30;      // Küçük deðiþimlerde motorun hareket etmemesi için tolerans deðeri
   set_tris_d(0x00);    // D pinleri çýkýþ olarak ayarlandý.
   
   for(i=0;i<60;i++){
      output_high(pin_d1);
      delay_us(cv);           // D1 pinine cv deðerinin süresi kadar sinyal gönderildi
      output_low(pin_d1);     
      delay_us(20000 - cv );     // D1 pini 20000 MHz ile cv deðerinin farký kadar kapalý tutuldu.
   }  

   while (TRUE){
      set_adc_channel(0);     // Ýlk ADC pini seçildi
      delay_us(500);          // 500 nano saniye kadarlýk delay komutu
      ldr1 = read_adc();      // Ýlk LDR'den deðer analog olarak okundu
      delay_us(500);          // 500 nano saniye kadarlýk delay komutu
      set_adc_channel(1);     // Ýkinci ADC pini seçildi
      delay_us(500);          // 500 nano saniye kadarlýk delay komutu
      ldr2 = read_adc();      // Ýkinci LDR'den deðer analog olarak okundu
      fark1 = ldr1 - ldr2;    // Ýki LDR arasýndaki fark iþlemi yapýldý ve deðiþkene atandý.
      fark2 = ldr2 - ldr1;    // Ýki LDR arasýndaki fark iþlemi yapýldý ve deðiþkene atandý.
      
      if((fark1 <= ref || fark2 <= ref)){    // Eðer fark deðeri belirlediðimiz tolerans deðerinden küçükse
          continue;     // Eðer üstteki if þartý saðlanýyorsa motor döndürme komutlarý atlanýr
      } 
      
      else{
         if (ldr1 > ldr2){     // Eðer soldaki sensörde daha büyük bir deðer var ise
            cv = cv - 10;     // Servo pozisyonu azalarak sola doðru dönme olayý gerçekleþir         
            if (cv < 500){     // Sýnýr deðerinden daha küçük bir deðer hesaplanýrsa
                  cv = 500;      // Deðer sýnýr deðerine eþitlenir
            }   
            for(i=0;i<5;i++){
               output_high(pin_d1);    
               delay_us(cv);           // D1 pinine cv deðerinin süresi kadar sinyal gönderildi
               output_low(pin_d1);
               delay_us(20000-cv);     // D1 pini 20000 MHz ile cv deðerinin farký kadar kapalý tutuldu.
            }  
         }
         
         if (ldr2 > ldr1){    // Eðer saðdaki sensörde daha büyük bir deðer var ise
            cv = cv + 10;     // Servo pozisyonu artarak saða doðru dönme olayý gerçekleþir
            if (cv > 2400){   // Sýnýr deðerinden daha büyük bir deðer hesaplanýrsa
               cv = 2400;     // Deðer sýnýr deðerine eþitlenir
            }  
            for(i=0;i<5;i++){
               output_high(pin_d1);    
               delay_us(cv);           // D1 pinine cv deðerinin süresi kadar sinyal gönderildi
               output_low(pin_d1);
               delay_us(20000-(cv));   // D1 pini 20000 MHz ile cv deðerinin farký kadar kapalý tutuldu.
            } 
         }
      }        
      delay_ms(10);     // 10 mslik delay komutu
   }
}
