#define MAX_LEN  16

#define CommandReg     0x01 
#define CommIrqReg     0x04
#define FIFOLevelReg   0x0A
#define FIFODataReg    0x09

//mf522 command word
#define PCD_RESETPHASE  0x0F //reset
#define PCD_TRANSCEIVE  0x0C //transmit and receive data
#define PCD_AUTHENT        0x0E //authentication key
#define PCD_IDLE        0x00  //no action or cacncel current command  

//mifare_one card command word
#define PICC_REQIDL     0x26 //find the all antenna area does not enter hibernation
#define PICC_ANTICOLL   0x93  //anti collision

//command and status
#define BitFramingReg      0x0D
#define CommIEnReg         0x02
#define ControlReg      0x0C
#define BitFramingReg   0x0D
#define ErrorReg        0x06

//command
#define TxAutoReg          0x15
#define ModeReg            0x11
#define TxControlReg       0x14

//cfg
#define TModeReg           0x2A 
#define TPrescalerReg      0x2B
#define TReloadRegH        0x2C
#define TReloadRegL        0x2D

//error code
#define MI_OK              0
#define MI_NOTAGERR        1
#define MI_ERR             2
