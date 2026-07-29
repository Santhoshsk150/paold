/**********PORT DECLARATIONS********************************/
//#define PORTBIT(adr,bit) ((unsigned)(&adr)*8+(bit))
/**********PORTA********************************************/
#define	ADC_DGT1      PORTAbits.RA0              //CONFIGURE AS O/P  
 
#define	ADDRESS3	  PORTAbits.RA1              //CONFIGURE AS O/P   
#define	ADDRESS2      PORTAbits.RA2              //CONFIGURE AS O/P   
#define	ADDRESS1      PORTAbits.RA3              //CONFIGURE AS O/P   
#define	ADDRESS0      PORTAbits.RA4              //CONFIGURE AS O/P 
//*********PORTB********************************************************************************************
#define	INPUT0		  PORTBbits.RB0              //CONFIGURE AS I/P   
#define	INPUT1	      PORTBbits.RB1              //CONFIGURE AS I/P 
#define	INPUT2	      PORTBbits.RB2              //CONFIGURE AS O/P 
#define	INPUT3	      PORTBbits.RB3              //CONFIGURE AS O/P                                
//*********PORTC********************************************************************************************
//**********************************************************************************************************     
#define	RS_485_EN     PORTCbits.RC5              //CONFIGURE AS O/P   
#define	TXD	          PORTCbits.RC6              //CONFIGURE AS O/P   
#define	RXD     	  PORTCbits.RC7              //CONFIGURE AS I/P                                            
//**********************************************************************************************************    
#define	BUSY     	  PORTBbits.RB5              //CONFIGURE AS O/P   
#define	TXD2	      PORTBbits.RB6              //CONFIGURE AS O/P   
#define	RXD2     	  PORTBbits.RB7              //CONFIGURE AS I/P              
//*****************************************************************************************************
//NEW HARDWARE
//#define	GENERAL_OE       PORTCbits.RC1              //CONFIGURE AS O/P 

#define	GENERAL_OE       PORTCbits.RC0              //CONFIGURE AS O/P  
#define	GENERAL_CLK      PORTCbits.RC2              //CONFIGURE AS O/P   
#define	GENERAL_DATA     PORTCbits.RC3              //CONFIGURE AS O/P 
#define	GENERAL_STB		 PORTCbits.RC4              //CONFIGURE AS O/P  
//*****************************************************************************************************
#define	HEART_LED    	 PORTAbits.RA5              //CONFIGURE AS I/P  
#define	SIGNAL_LED       PORTAbits.RA7              //CONFIGURE AS I/P  