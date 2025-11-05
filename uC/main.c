#include <18F25k80.h> 
#fuses INTRC_IO, NOPROTECT, PUT, BROWNOUT, NOWDT,NOMCLR
#use delay(clock=8000000) 
//#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7, ERRORS) 

#define st_unarmed     0
#define st_armed       1
#define st_alarm       2
#define st_postalarm  3

#define  _NRSTPD PIN_C1 //reset
#define  _chipSelectPin PIN_C2//SS / oznaczony na module jako sda

//spi modes 
#define SPI_MODE_0  (SPI_L_TO_H | SPI_XMIT_L_TO_H) 
#define SPI_MODE_1  (SPI_L_TO_H) 
#define SPI_MODE_2  (SPI_H_TO_L) 
#define SPI_MODE_3  (SPI_H_TO_L | SPI_XMIT_L_TO_H) 
 
#define LEDR PIN_A2
#define LEDG PIN_A3
#define BEEPER PIN_C0

#include "rf_ardu.c" //obsluga modulu rf
#include "crc8bit.c" //obliczanie crc8bit 
   
///--------CAN DEFINES----------
#include <can-18F4580.c>  // Use correct driver 
#define CAN_ALARM_ID  20 
#define CAN_KEY_ID    21
#define CAN_BROADCAST_ID    1 

///---------ZMIENNE----------------
   //stan alarmu
    unsigned char state = st_unarmed;
    
    //zmienne dla magistrali CAN
    struct rx_stat rxstat; 
    int32 rx_id; 
    int32 tx_id; 
    int8 rx_len;                
    unsigned int8 buffer[8];
    unsigned int8 buffer2[8];
    
    //zmienne dla crc
    int8 crc; 
    int8 length; 

///---------FUNKCJE----------------

void beep(){
   output_high(BEEPER); 
   delay_ms(30); 
   output_low(BEEPER);
}

void beep_ok(){
   output_high(BEEPER); 
   delay_ms(100); 
   output_low(BEEPER);
}

void beep_no(){
   output_high(BEEPER); 
   delay_ms(900); 
   output_low(BEEPER);   
}

void led_g(int t){
   output_high(LEDG); 
   delay_ms(t); 
   output_low(LEDG);  
   delay_ms(t); 
}

void led_r(int t){
   output_high(LEDR); 
   delay_ms(t); 
   output_low(LEDR);  
   delay_ms(t); 
}


void led_rg(int t){
   output_high(LEDG); 
   output_high(LEDR); 
   delay_ms(t); 
   output_low(LEDG);  
   output_low(LEDR);  
   delay_ms(t); 
}

void clearbuffer(){
      buffer[0]=0;
      buffer[1]=0;
      buffer[2]=0;
      buffer[3]=0;
      buffer[4]=0;
      buffer[5]=0;
      buffer[6]=0;
      buffer[7]=0;
      buffer[8]=0;
}

//zapytanie centrali o aktualny stan systemu        
void askcentralstate(){
    clearbuffer();
    buffer[0] = 's';
    buffer[1] = 0;
    can_putd(CAN_ALARM_ID, buffer, sizeof(buffer), 1, 1, 0);
}

//rozgloszenie istnienia urzadzenia w sieci
void caniamlive(){
        delay_ms(10*CAN_KEY_ID);
        clearbuffer();
        buffer[0] = 'L';
        buffer[1] = CAN_KEY_ID;
        can_putd(CAN_BROADCAST_ID, buffer, sizeof(buffer), 1, 1, 0);
}


//////////////main program starts here//////////////////////////
void main() {

    setup_spi(SPI_MASTER|SPI_MODE_3);   

    //odczekanie po podlaczeniu zasilania
    delay_ms(900);

    can_init();  //inicjacja can

    unsigned char zap=0;     
    init(); //inicjacja modulu rfid

    //przedstawienie sie
    caniamlive();

    //odczekanie czasu w celu uniknieciu kolizji danych
    delay_ms(50*CAN_KEY_ID);
    //zapytanie centrali o aktualny stan systemu        
    askcentralstate();
    
    while(true){
        delay_ms(100);

        if(state == st_armed)    led_r(200);
        if(state == st_unarmed)  led_g(200);
        if(state == st_alarm) { led_rg(200); beep_ok(); }
        if(state == st_postalarm)  led_rg(200);
        
        //otrzymanie komunikatu z can    
        if(can_getd(rx_id, buffer, rx_len, rxstat)) 
        {
              //--------komunikaty broadcastowe------------
              if(rx_id ==1) 
              {
                 
                 //pytanie o zgloszenie urzadzenia
                 if (buffer[0] == 'P'){
                            caniamlive();
                 }

                 //jesli informacja dotyczy stanu alarmu
                 if (buffer[0] == 'a'){
                         
                                //informacja ze centrala uzbrojona
                               if (buffer[1] == st_armed){
                                              state = st_armed;
                                              beep_ok();
                                              beep_ok();
                                              beep_ok();
                                }
                               //informacja ze centrala rozbrojona
                               if (buffer[1] == st_unarmed){
                                             state = st_unarmed;
                                             beep_ok();
                               }
                               //informacja ze alarm
                               if (buffer[1] == st_alarm){
                                             state = st_alarm;
                                             //beep_ok();
                               }
                                 //informacja ze stan po alarmie
                               if (buffer[1] == st_postalarm){
                                             state = st_postalarm;
                                             //beep_ok();
                               }
                   }
              }
              //--------komunikaty dla tego urzadzenia------------
              if(rx_id == CAN_KEY_ID) 
              {   
                  //zrob beep 
                  if (buffer[0] == 'b'){
                         beep_ok();
                  }
              }

        }       
        
        //wykrycie karty przez rfid        
        if (isCard()) {
             beep();
            led_g(70);
            // If so then get its serial number
            if (readCardSerial()==1){
                led_g(70);
                
               clearbuffer();

                //zrobienie crc z seriala karty
                buffer[0] = 'c';
                buffer[1] = Calc_Crc8(serNum, 4, 0);

                //wyslanie crc z seriala do centrali
                can_putd(CAN_ALARM_ID, buffer, sizeof(buffer), 1, 1, 0);
              }      
        }
        
        
    }

}
