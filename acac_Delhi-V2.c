//***********INCLUDING HEADER FILES***************************//
#include <p18f25k22.h> 
#include <stdio.h> 
#include "Ports.h"
#include "Macro.h" 
//************************************************************//
struct {
    unsigned keyflag:1;
    unsigned key_entry_flag:1;
    unsigned Time_Out_Flag:1;
    unsigned Key1_Common_Flag:1;
    unsigned Key2_Common_Flag:1;
    unsigned Key3_Common_Flag:1;
    unsigned Key4_Common_Flag:1;
    unsigned over_f:1;   //okay
	
  }Bits;
  
  struct {
    unsigned dot_flag:1;
    unsigned add_f:1;
    unsigned span_f:1;
    unsigned DC_GENERAL_Receive_Over_Flag:1;
    unsigned PLAY_CMD_FLAG:1;         
    unsigned PLAY_BUSY_CHECK:1;
    unsigned STOP_CMD_FLAG:1;
    unsigned polf_disp:1;
	unsigned Slave_Cha_TX_First_Entry:1;         
    unsigned Slave_Cha_RX_First_Entry:1;
    unsigned DC_GENERAL_Transmit_Over_Flag:1;
  }Bits1;

struct {
    unsigned start_flag:1;
    unsigned reset_flag:1;
    unsigned Total_Weight:1;
    unsigned total_wt_disp:1;
    unsigned sum_polf :1;         
    unsigned valid_SP:1;
    unsigned INPUT_FOUR_PRESENT:1;
    unsigned Page_Lock_flag:1;	
	unsigned F1_Lock_flag:1;
	unsigned Music_Lock_flag:1;
	unsigned Zone_Select_Flag:1;
  }Bits2;

struct {
    unsigned sudden_flag:1;
    unsigned polf_previous:1;
    unsigned on_off_disp:1;
    unsigned on_time_flag:1;
    unsigned off_time_flag:1;         
    unsigned calib_flag:1;
    unsigned noise_flag:1;
    unsigned noise_pol_flag:1;
  }Bits3;

struct {
    unsigned ADC_protect_flag:1;
    unsigned Initial_Tare:1;
    unsigned Hys1_Flag:1;
    unsigned Hys2_Flag:1;
    
    unsigned main_backup_polf:1;
  }Bits4;

struct {
    unsigned auto_zero_flag:1;
    unsigned relay_sel_flag:1;
    unsigned Start_Timer:1;
    unsigned Set_Over_flag:1;
    unsigned Error_Set_flag:1;         
    unsigned Peak_Hold_Flag:1;
    unsigned Peak_PV_Flag:1;
    unsigned :1;
  }Bits5;

struct {
    unsigned INPUT_ONE_Flag:1;
    unsigned INPUT_TWO_Flag:1;
    unsigned INPUT_THREE_Flag:1;
    unsigned INPUT_FOUR_Flag:1;
    unsigned Fuzzy_tare_flag:1;         
    unsigned Peak_polf_disp:1;
    unsigned LH_SP_Flag:1;
    unsigned LOW_HIGH_SP_FLAG:1;
  }Bits6;

struct {
    unsigned OKAY_Flag:1;
    unsigned NOT_OKAY_Flag:1;
    unsigned :1;
    unsigned :1;
    unsigned Recv1_okay_flag:1;         
    unsigned Recv2_okay_flag:1;
    unsigned Back_Signal_Present:1;
    unsigned User_Tare_Flag:1;
  }Bits7;

//***************************************************
//void InterruptHandlerHigh(void);
void tmr(void);
void button (void);

#pragma code high_vector_section=0x08
void
high_vector (void)
{
  _asm GOTO button _endasm
}

#pragma code low_vector_section=0x18
void
low_vector (void)
{
  _asm GOTO tmr _endasm
}
#pragma code
//************************************************************
void initialise2(void);
void SetUp(void);

void delay(unsigned char sss);
void SIPO_delay(unsigned char lll);
void main_delay(unsigned long ttt);
void eeprom_main_delay(unsigned int eee);

void Write_EEPROM(unsigned char Addr1,unsigned char Data);
unsigned char Read_EEPROM(unsigned char Addr);
void All_default_write_read(void);
//***************************************************
//*****************************************************************************************************
unsigned   int    iii = 0;
//----------------------------------------
unsigned char PORTD_backup;
unsigned char WREG_backup;
unsigned char STATUS_backup;
unsigned char BSR_backup;
//************************************************************************************************
unsigned char value = 0;
unsigned char Heart_Beat_Count = 0;
//*******************************
//***********************************************
//************************************************************************************************
//************************************************************************************************
//######################################################################################
//######################################################################################
unsigned char Serial_Data;
/////////////////////////////////////////
unsigned int Delay_Count = 0;
//######################################################################################
unsigned char Serial_Data_UART1 = 0;
//************************************************************************************************
void main(void)
{  
  OSCCON = 0X70; // 16MHz Internal Clock	
  OSCTUNE= 0X00;
  OSCTUNEbits.PLLEN=0; //PLL ENABLE   
  main_delay(19);
  
  /*OSCCON = 0X70; // 16MHz Internal Clock	
  OSCTUNE= 0X00;
  OSCTUNEbits.PLLEN=0; //PLL ENABLE      
  main_delay(19);
	*/

   //ODCON = 0x00;
  SLRCON = 0x00;
  OSCCON2 = 0x00; 	   
  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
  LATC  = 0b10000000;
  PORTC = 0b00000000;         	
  TRISC = 0b10000000;  
  PORTC = 0b00000000;        
	
  Nop();
  GENERAL_OE = 0;
  Nop();	
  GENERAL_CLK  = 0;
  Nop();
  GENERAL_DATA = 0;
  Nop();
  GENERAL_STB = 0;
  Nop(); 		

  Nop();
  GENERAL_OE = 1;
  Nop();
  Relay_Buffer = 0x0000; 	
  Shift_Register_Display();
  Shift_Register_Display();	
  //while(1);
  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~  		
	initialise2();
	SetUp();	
    GENERAL_OE = 1;
    Nop();
    All_default_write_read();   
		   		 
			//****************************************	
			for(iii = 0; iii <= 5000; iii++)
			 {		
				Address_Read();		
				Inputs_Read();		
			 }
			//****************************************	
			MP3_Reset_command();
			MP3_Reset_command();

			for(iii = 0; iii <= 4; iii++)
			 {
				volume_control_command();	
				volume_control_command();				
				
				Stop_Slogan_Command();
			    Stop_Slogan_Command();		
		     }		
			//****************************************** 
			MESSAGE_HEX = 0; 
			//****************************************** 		
			T1CONbits.TMR1ON = 1;
			PIE1bits.TMR1IE = 1; 
			PIR1bits.TMR1IF = 0;
			//******************************************   			
			//*******************************************************
			Nop();
			RS_485_EN = 0;
			Nop();

		   	RCSTA = 0x90;   
			PIE1bits.RCIE = 1;  //FUZZY CHANGE
			PIR1bits.RCIF = 0;    		  

			Serial_Time_Out = 0;
			Bits.Time_Out_Flag = 0;
			Bits1.Slave_Cha_RX_First_Entry = 0;
			Receive_Come_Count = 0;	
			//******************************************   		
	         TMR0L = 0x50;
	         TMR0H = 0x9E;   									 
	         INTCONbits.T0IF = 0;
			 INTCONbits.T0IE = 1;
	         T0CONbits.TMR0ON = 1;	
			//******************************************
			//play_time_command(2);
			//play_time_command(2);
			//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@	
			/*while(1)
			  {
				RELAY15_ON;
				main_delay(199999);
				RELAY15_OFF;
				main_delay(199999);
			  }*/		
			Delay_Count = 0;
			//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@					
			while(1)
			  {
				Address_Read();	
				//Inputs_Read();
				//Four_Key_Sense();				
				//General_DAY_Core_Control();
				//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
				if(Bits6.INPUT_ONE_Flag || Bits6.INPUT_TWO_Flag || Bits6.INPUT_THREE_Flag || Bits6.INPUT_FOUR_Flag)
				 {
					Bits2.INPUT_FOUR_PRESENT = 1;
					Bits2.Page_Lock_flag = 0;
					Bits2.F1_Lock_flag = 0;
					Bits2.Music_Lock_flag = 0;
				 }
				else
					Bits2.INPUT_FOUR_PRESENT = 0;
				//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
				if(Bits.Time_Out_Flag)
				  {
					if(!Bits2.INPUT_FOUR_PRESENT)
					  {
						Relay_Buffer = 0x0000; 	
					  }
					else
				      {
						RELAY1_ON;RELAY2_ON;RELAY3_ON;RELAY4_ON;RELAY5_ON;RELAY6_ON;RELAY7_ON;RELAY8_ON;RELAY9_ON;RELAY10_ON;
						RELAY13_ON;
						RELAY11_OFF;RELAY12_OFF;RELAY14_OFF;RELAY15_OFF;
					  }			
				  }
				else
			      {
					  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~	
					  //IP PRESENT
					  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
					  if(Bits2.INPUT_FOUR_PRESENT && !Bits2.Page_Lock_flag && !Bits2.F1_Lock_flag && !Bits2.Music_Lock_flag)
						 {
							RELAY1_ON;RELAY2_ON;RELAY3_ON;RELAY4_ON;RELAY5_ON;RELAY6_ON;RELAY7_ON;RELAY8_ON;RELAY9_ON;RELAY10_ON;
							RELAY13_ON;
							RELAY11_OFF;RELAY12_OFF;RELAY14_OFF;RELAY15_OFF;

							Delay_Count = 0;
						 }
					  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
					  //PAGE LOCKED
					  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
					 else if(Bits2.Page_Lock_flag || Bits2.F1_Lock_flag || Bits2.Music_Lock_flag)
					     {
							RELAY13_OFF;

							Delay_Count = 0;
						 }
					  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
					  //NORMAL STATE
					  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
					 else 
					     {
							RELAY13_OFF;

						    if(++Delay_Count >= 8000)
							 {
								Delay_Count = 8000;
								Relay_Buffer = 0x0000; 	
							 }
						 }
					  //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~					  
				  }
				//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
				//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
				/*if(Bits6.INPUT_ONE_Flag)
					RELAY1_ON;
				else
					RELAY1_OFF;

				if(Bits6.INPUT_TWO_Flag)
					RELAY2_ON;
				else
					RELAY2_OFF;

				if(Bits6.INPUT_THREE_Flag)
					RELAY3_ON;
				else
					RELAY3_OFF;

				if(Bits6.INPUT_FOUR_Flag)
					RELAY4_ON;
				else
					RELAY4_OFF;	
				*/
				//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
				/*if(Bits7.Recv1_okay_flag)
				  {
					 RCSTAbits.CREN = 0; 	

					 Nop();
					 RS_485_EN = 1;
					 Nop();	 
					 main_delay(20);					
		
					 TXREG ='B';					//TRANSMIT 1
					 while(!TXSTAbits.TRMT);  
		
					 Bits7.Recv1_okay_flag = 0;	

					 Nop();
					 RS_485_EN = 0;
					 Nop();	 
					 main_delay(20);
					 RCSTAbits.CREN = 1; 	
				  }
				//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
				if(Bits7.Recv2_okay_flag)
				  {


				  }*/
				//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>	
				Main_Transmit_Routine();		
				//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>				
		 	}
		//************************************************************************************************************************************************************************
}
//*********************************************************************************************
void SetUp(void)
    {
	   // OPTION = 0b00000001;  	//1:2         
        CM2CON1 = 0x00;
		CM1CON0 = 0x00; 
		CM2CON0 = 0x00;  
        
		VREFCON0 = 0x00;
		VREFCON1 = 0x00;
		VREFCON2 = 0x00;

		HLVDCON = 0x00;
		SLRCON = 0x00;
		SRCON0 = 0x00;
		SSP1CON1 = 0x00;

		CTMUCONH = 0x00; //make sure CTMU is disabled
		CTMUCONL = 0x00;

	   	RCON = 0;
    	INTCON = 0; 
        INTCON2 = 0;    
        INTCON3 = 0; 

		PIR1 = 0;
        PIR2 = 0;
		PIR3 = 0;
        PIR4 = 0;
		PIR5 = 0;
        
        PIE1 = 0;
        PIE2 = 0;
		PIE3 = 0;
        PIE4 = 0;
		PIE5 = 0;
      
        IPR1 = 0;
        IPR2 = 0;
		IPR3 = 0;
        IPR4 = 0;
		IPR5 = 0;

		LATA  = 0b00011111;        
    	TRISA = 0b00011111;
		PORTA = 0b00011111;     

        ANSELA = 0b00000000;
		ANSELB = 0x00;
		ANSELC = 0x00;	

        ADCON0 = 0x00;   //Channel 1 selected 
        ADCON1 = 0x00;   //AN0 As Anlaog
		ADCON2 = 0x9C; //Right Justified , Fosc/4 	

	   	LATB  = 0b10101111; 
    	TRISB = 0b10101111;
    	PORTB = 0b10101111;		
		INTCON2bits.RBPU = 0;		

        LATC  = 0b10000000;
    	PORTC = 0b00000000;         	
        TRISC = 0b10000000;  

    	RCON = 0;
    	INTCON = 0; 
        INTCON2 = 0;    
        INTCON3 = 0; 
		//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
		PMD0 = 0xFF;
		PMD1 = 0xFF;
		PMD2 = 0xFF;	

		PMD0bits.UART1MD = 0;
		PMD0bits.UART2MD = 0;
		//PMD0bits.TMR0MD = 0;
		PMD0bits.TMR1MD = 0;
		PMD0bits.TMR2MD = 0;
		PMD0bits.TMR3MD = 0;
		PMD0bits.TMR4MD = 0;		
		PMD2bits.ADCMD = 1;			
		
		PMD2bits.CTMUMD = 1;

		PMD1bits.CCP1MD = 1;
		PMD1bits.CCP2MD = 1;
		PMD1bits.CCP5MD = 1;
		//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
		/* Enable interrupt priority */
  		RCONbits.IPEN = 1;
		//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
    	//BATTERY PWM INITIALISATION
		CCPR2L = 0;
		CCPR2H = 0;
		CCP2CON = 0;    

		T2CON = 0b00000000;    //1.25KHz  
        T2CONbits.TMR2ON = 0;   
    
    	PR2 = 0xFF;			
		//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
		//PWM INITIALISATION
    	CCPR1L = 0;
		CCPR1H = 0;	    	        
    	CCP1CON = 0;      	
		
		ECCP1AS = 0x00;		
        PSTR1CON=0X00;	

		T4CON = 0b00000000;    //1.25KHz 
		T4CONbits.TMR4ON = 0; 
		PR4 = 0xFF;		
	    CCP1CON = 0b00000000; 	   		  
        //>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
		//*************************     	    
		PIE1bits.TMR2IE = 0;    
        PIR1bits.TMR2IF = 0;
        IPR1bits.TMR2IP = 0;   		      
   		//**************************
        TMR0L = 0x50;
        TMR0H = 0x9E;
        T0CON = 0x00;
    	INTCONbits.T0IF = 0;
    	INTCONbits.T0IE = 0;
        T0CONbits.TMR0ON = 0;
		INTCON2bits.TMR0IP = 1;
        //--------------------------  		
        //--------------- 
        TMR1L = 0x05;
        TMR1H = 0x00;
        T1CON = 0b00000000;  //prescaler 1
        T1CONbits.TMR1ON = 0;
        PIE1bits.TMR1IE = 0;    
        PIR1bits.TMR1IF = 0;
        IPR1bits.TMR1IP = 0;   
        //---------------
        //INTERRUPT 1 FOR COUNTING PULSES
        //RISING EDGE
        INTCON3bits.INT1IE = 0;
		INTCON3bits.INT1IF = 0;
		INTCON2bits.INTEDG1 = 0;  //FALLING EDGE
        //---------------
		//INTERRUPT 0 FOR BUSY SENSING  
        //FALLING EDGE
        INTCONbits.INT0IE = 0;
		INTCONbits.INT0IF = 0;
		INTCON2bits.INTEDG0 = 0;
        //--------------- 
	    //INTCONbits.GIE = 1;
        //INTCONbits.PEIE = 1;  
		/* Enable interrupts */
		//-------------------------- 
		//UART 0 INITIALISATION  (ETHERNET)
		//-------------------------- 
		SPBRGH1 = 0;
		SPBRG1 = 25;// Baud Rate 64=9600 clk=40 MHZ	
	  
		TXSTA1 = 0x22;		
		TXREG1 = 0;
		RCREG1 = 0;	 	
		RCSTA1 = 0x80;

		PIE1bits.RC1IE = 0;
		PIR1bits.RC1IF = 0;  
		IPR1bits.RC1IP = 1;         
        
        PIE1bits.TX1IE = 0;
		PIR1bits.TX1IF = 0;      
		IPR1bits.TX1IP  = 0;

		BAUDCON1 = 0x00;		
		//--------------------------
		//UART 1 INITIALISATION  (RS485)
		//-------------------------- 
		SPBRGH2 = 0;
		//SPBRG2 = 103;// Baud Rate 64=9600 clk=40 MHZ	
		SPBRG2 = 25;// Baud Rate 64=9600 clk=40 MHZ	
		
		TXSTA2 = 0x22;					
		RCSTA2 = 0x80;

		PIE3bits.RC2IE = 0;
		PIR3bits.RC2IF = 0;  
		IPR3bits.RC2IP = 1;      
		 
		IPR3bits.TX2IP  = 0;
		PIE3bits.TX2IE = 0;
		PIR3bits.TX2IF = 0;     

		BAUDCON2 = 0x00;			
		//--------------------------
		INTCONbits.GIEH = 1;
		INTCONbits.GIEL = 1;	  
    }
//**********************************************************************************************
// High priority interrupt vector

/*#pragma code InterruptVectorHigh = 0x08
void InterruptVectorHigh (void)
{
  _asm
    goto InterruptHandlerHigh //jump to interrupt routine
  _endasm
}*/

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
//#pragma code
//#pragma interrupt InterruptHandlerHigh

//void InterruptHandlerHigh (void)
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
#pragma interruptlow tmr
void
tmr (void)
{
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%  
    if(PIR1bits.TMR1IF) 
	   {   		 
			//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
				if(Prev_Relay_Buffer != Relay_Buffer)
				  {	
					Prev_Relay_Buffer = Relay_Buffer;
					Shift_Register_Display();
				  }			
			//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
				//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
				if(++Serial_Time_Out >= 500)
				  {
					Serial_Time_Out = 0;
					Bits.Time_Out_Flag = 1;

					Bits2.Page_Lock_flag = 0;
					Bits2.F1_Lock_flag = 0;
					Bits2.Music_Lock_flag = 0;
					Bits2.Zone_Select_Flag = 0;	
	
					Bits1.Slave_Cha_RX_First_Entry = 0;
					Receive_Come_Count = 0;	

					Nop();
					SIGNAL_LED = 0;	
					Nop();										
				  }
				//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
				if(Receive_Come_Count >= 1)
				  {
					 if(++Count_Time_Out >= 40)
				       {
						  Count_Time_Out = 0;
						  Bits1.Slave_Cha_RX_First_Entry = 0;
						  Receive_Come_Count = 0;		
				       }
				  }
			    else
				  Count_Time_Out = 0;
				//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
				 //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
				if(++Heart_Beat_Count >= 80)
				  {
					Heart_Beat_Count = 0;
					HEART_LED = !HEART_LED;
				  }			  
			  //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
			  //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
				TMR1L  = 0x00;
				TMR1H  = 0x00;  //AF GOOD
		        PIR1bits.TMR1IF = 0;	 	   			
       }	
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 		
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
}
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
#pragma interrupt button
void
button (void)
{ 
			WREG_backup = WREG;
			STATUS_backup = STATUS;
			BSR_backup = BSR;	  

		//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 	
	    if(INTCONbits.T0IF) 
	       {       
				 T0CONbits.TMR0ON = 0; 
				//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>		
					
			    //>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
				//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&			
				//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
				 T0CONbits.TMR0ON = 1; 
				       
		 		 TMR0L = 0x50;
	             TMR0H = 0x9E;		         	 
	             INTCONbits.T0IF = 0;                 
           }	
		//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
		//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
		if(INTCONbits.INT0IF)  //BUSY
	      {     		    
	          INTCONbits.INT0IF = 0;
	      }
	   //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
		if(INTCON3bits.INT1IF)  //CLOCK
		 {		
			INTCON3bits.INT1IF = 0;
		 }
	   //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
		if(PIR1bits.RCIF)
		  {    
			Serial_Data = RCREG;

			//if(Serial_Data == '*')	
			//Receive_Check_Final();

			/*if(Serial_Data == 'W')
			   {
				 Bits7.Recv1_okay_flag = 1;
				 RCSTAbits.CREN = 0;
			   }*/

			Receive_Check_Final();					

		
			PIR1bits.RCIF = 0;
		  }	
		//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
	    //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
	  //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%     
	  //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%  	
	   //UART 1 - RS485 - RECEIVE
	   //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
		if(PIR3bits.RC2IF)
		  {    
			Serial_Data_UART1 = RCREG2;			
			
			 /*if(Serial_Data_UART1 == 'Z')
			   {
				 Bits7.Recv2_okay_flag = 1;
				 RCSTA2bits.CREN = 0;
			   }*/
	
			PIR3bits.RC2IF = 0;
		  }			
	  //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
	  //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
	  //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% 
     	WREG = WREG_backup;
		STATUS = STATUS_backup;
		BSR = BSR_backup;
  }
//********************************************************************************************************
void delay(unsigned char sss)
{
   do
      sss--;
   while(sss!=0);
}
//----------------------------------------------------------------------------------------------------------------------------
void SIPO_delay(unsigned char lll)
{
   do
      lll--;
   while(lll!=0);
}
//----------------------------------------------------------------------------------------------------------------------------
void main_delay(unsigned long ttt)
{
   do
    {
      ttt--;	   
    }
   while(ttt!=0);
}
//----------------------------------------------------------------------------------------------------------------------------
void eeprom_main_delay(unsigned int eee)
{
   do   
      eee--;	 
   while(eee!=0);
}
//----------------------------------------------------------------------------------------------------------------------------
void initialise2(void)
{
	unsigned char i;

	//***************************************************
	    Bits.keyflag = 0;
	    Bits.key_entry_flag = 0;
	    Bits.Time_Out_Flag = 0;
	    Bits.Key1_Common_Flag = 0;
    	Bits.Key2_Common_Flag = 0;
    	Bits.Key3_Common_Flag = 0;
    	Bits.Key4_Common_Flag = 0;
	    Bits.over_f = 0;    
	 
	    Bits1.dot_flag = 0;  
	    Bits1.add_f = 0;  
	    Bits1.span_f = 0;  
	    Bits1.DC_GENERAL_Receive_Over_Flag = 0;  
	    Bits1.PLAY_CMD_FLAG = 0;         
		Bits1.PLAY_BUSY_CHECK = 0;
		Bits1.STOP_CMD_FLAG = 0;
		Bits1.polf_disp = 0;
		Bits1.Slave_Cha_TX_First_Entry = 0;
		Bits1.Slave_Cha_RX_First_Entry = 0;
		Bits1.DC_GENERAL_Transmit_Over_Flag = 0;

		Bits2.start_flag = 0;
		Bits2.reset_flag = 0;
		Bits2.Total_Weight = 0;
		Bits2.total_wt_disp = 0;
		Bits2.sum_polf = 0;
		Bits2.valid_SP = 0;
		Bits2.INPUT_FOUR_PRESENT = 0;
		Bits2.Page_Lock_flag = 0;
		Bits2.F1_Lock_flag = 0;
		Bits2.Music_Lock_flag = 0;
		Bits2.Zone_Select_Flag = 0;

		Bits3.sudden_flag = 0;
		Bits3.polf_previous = 0;
		Bits3.on_off_disp = 0;
		Bits3.on_time_flag = 0;
        Bits3.off_time_flag = 0;  
		Bits3.calib_flag = 0;
        Bits3.noise_flag = 0;
		Bits3.noise_pol_flag = 0;
                
        Bits4.ADC_protect_flag = 0;
		Bits4.Initial_Tare = 0;
		Bits4.Hys1_Flag = 0;
		Bits4.Hys2_Flag = 0;
		
		Bits4.main_backup_polf = 0;

		Bits5.auto_zero_flag = 0;
		Bits5.relay_sel_flag = 0;
		Bits5.Start_Timer = 0;
		Bits5.Error_Set_flag = 0;
		Bits5.Peak_Hold_Flag = 0;
		Bits5.Peak_PV_Flag = 0;
		Bits5.Set_Over_flag = 0;

		Bits6.INPUT_ONE_Flag = 0;
	    Bits6.INPUT_TWO_Flag = 0;
		Bits6.INPUT_THREE_Flag = 0;
		Bits6.INPUT_FOUR_Flag = 0;	
		Bits6.Fuzzy_tare_flag = 0;	
		Bits6.Peak_polf_disp = 0;
		Bits6.LH_SP_Flag = 0;
		Bits6.LOW_HIGH_SP_FLAG = 0;

		Bits7.OKAY_Flag = 0;
   	    Bits7.NOT_OKAY_Flag = 0;
		Bits7.Back_Signal_Present = 0;
		Bits7.User_Tare_Flag = 0;
		Bits7.Recv1_okay_flag = 0;
		Bits7.Recv2_okay_flag = 0;
       //***************************************************
		for(iii = 0; iii<=16; iii++)
			RXD_Relay_Buffer[iii] = 0;
	}
//********************************************************************************************************
//****************************************************************************************
void Write_EEPROM(unsigned char Addr1,unsigned char Data)
{
    //EEADRH = 0x00;
    EEADR = Addr1;
    EEDATA = Data;
	EECON1bits.EEPGD=0;
    EECON1bits.CFGS =0;
	EECON1bits.WREN=1;		// enable writes
	//INTCONbits.GIE=0;		// disable interrupts
	INTCONbits.GIEH = 0;
	INTCONbits.GIEL = 0;

	EECON2=0x55;// required sequence for EEPROM update
	EECON2=0xAA;
	EECON1bits.WR=1;
	//INTCONbits.GIE=1;	// re-enable interrupts

	INTCONbits.GIEH = 1;
	INTCONbits.GIEL = 1;

	while(EECON1bits.WR);	    
	PIR2bits.EEIF=0;
	EECON1bits.WREN=0;
}	
//**************************************************************************
unsigned char Read_EEPROM(unsigned char Addr)  //EEPROM Read For 18fxx20
{
    unsigned char eeprom_data;
   /// EEADRH = 0x00;
    EEADR  = Addr;
	EECON1bits.EEPGD  = 0;
    EECON1bits.CFGS   =0;
	EECON1bits.RD     =1;
	eeprom_data=EEDATA;
    return(eeprom_data);
}
//***************************************************************************************************************
void All_default_write_read(void)
{
  unsigned int denominator_sub_int1 = 0;	
  unsigned int denominator_sub_int2 = 0;		

  value = Read_EEPROM(0x00);

  if(value == 0xFF )
  {    
	main_delay(99999);
    Write_EEPROM(0x00,0x00);             // FIRST LOCATION
    main_delay(100);
    //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&    
  } 		       	
					
						 //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
						 //SPAN VALUE EEPROM READ
						 value = Read_EEPROM(0x05);
							if(value == 1)
                              Bits1.span_f = 1;   
							else
                              Bits1.span_f = 0;             					 
						 
}
//******************************************************************************************************************
