// This is the crc8 function for use on the PIC16 and PIC18 etc. microprocessors 
// Setup Index Register locations (FSR and INDF) 
#if defined(__PCM__)                     // For example (and tested on) PIC16F74, PIC16F887 
   #byte FSR = GETENV("SFR:FSR") 
   #byte INDF = GETENV("SFR:INDF") 
#elif defined(__PCH__)                  // For example (and tested on) PIC18F458 
   #word FSR = GETENV("SFR:FSR0L") 
   #byte POSTINC0 = GETENV("SFR:POSTINC0") 
#else 
   #Error You need to setup the above for your PIC chip 
#endif 

//function return crc 8 bit of data example: Calc_Crc8(serNum, 4, 0);
unsigned int8 Calc_Crc8(unsigned int8 *p_data, unsigned int8 datalength, unsigned int8 crc) 
{ 
   FSR = p_data;                    // Load the indirection register 

   #ASM 
      loop: 
         #if defined(__PCM__) 
            movf  INDF, W           // load W with next databyte 
            incf  FSR               // do a 8-bit increment - increment indirection register to point to next databyte - for the next time 
         #elif defined(__PCH__) 
            movf  POSTINC0, W       // load w with next databyte and increment indirection register to point to next databyte - for the next time 
         #else 
            #Error You need to setup the above for your PIC Chip 
         #endif 
         xorwf  crc, F              // xor with accumulated crc (accumulated crc is no longer valid now) 
         movlw  0                   // W will accumulate the new crc 
         btfsc crc, 0 
         xorlw 0x5e                 // could also be iorlw 
         btfsc crc, 1 
         xorlw 0xbc 
         btfsc crc, 2 
         xorlw 0x61 
         btfsc crc, 3 
         xorlw 0xc2 
         btfsc crc, 4 
         xorlw 0x9d 
         btfsc crc, 5 
         xorlw 0x23 
         btfsc crc, 6 
         xorlw 0x46 
         btfsc crc, 7 
         xorlw 0x8c 
         movwf crc                  // store accumulated crc 
         decfsz datalength, F 
      goto loop                     // next databyte 
      movwf crc                     // done, crc is in W - now store it in result (crc) 
   #ENDASM 

   return crc; 
} 
