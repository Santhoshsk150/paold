//***********INCLUDING HEADER FILES***************************//
#include <p18f25k22.h> 
#include <stdio.h> 
#include "Ports.h"
#include "Macro.h" 
//************************************************************//
//RECEIVE
void Receive_Check_Final(void);
void Receive_Command_INT(void);
void CRC_Calculation_SLAVE(void);
void Relay_Individual_Toggle(void);

unsigned char Receive_Come_Count = 0;	
unsigned char CRC_RX_buffer[10];
unsigned char RX_dataLength = 0;
unsigned int RX_CheckSum = 0xFFFF;
unsigned char RX_lowCRC = 0;
unsigned char RX_highCRC = 0;

unsigned char REGISTER_TAP_HEX = 0;

unsigned char RELAY_HEX = 0x00;
unsigned char Prev_RELAY_HEX = 0xFF;
unsigned char RXD_Relay_Buffer[18];
unsigned int Serial_Time_Out = 0;
unsigned char Count_Time_Out = 0;
unsigned int j,i;
unsigned char kkk = 0;
unsigned char jjj = 0;
//************************************************************************************************
//******************************************************************************************************************
//******************************************************************************************************************
//******************************************************************************************************************
//******************************************************************************************************************
//******************************************************************************************************************
void Receive_Check_Final(void)
{
	if(!Bits1.Slave_Cha_RX_First_Entry)
		 {
			//if(Serial_Data == Final_Address_Set_Buffer && !Bits1.DC_GENERAL_Receive_Over_Flag)
			if(Serial_Data == '*' && !Bits1.DC_GENERAL_Receive_Over_Flag)
			  {									
					Bits1.Slave_Cha_RX_First_Entry = 1;						
					
					Receive_Come_Count = 0;
					CRC_RX_buffer[Receive_Come_Count] = Serial_Data;					
																		
			  }
			else
			  {
				    Bits1.Slave_Cha_RX_First_Entry = 0;
					Receive_Come_Count = 0;					
			  }
		 }
		else
		 {							
			Receive_Command_INT();
		 } 		
}
//******************************************************************************************************************
void Receive_Command_INT(void)
{   
			++Receive_Come_Count;				  
		    CRC_RX_buffer[Receive_Come_Count] = Serial_Data;
			//----------------------------------------------------------------------------------
			if(CRC_RX_buffer[1] == Final_Address_Set_Buffer && CRC_RX_buffer[0] == '*')
			  {
				   if(Receive_Come_Count <= 3)
					 {
										 
					 }				
		
				  else if(Receive_Come_Count == 4 && CRC_RX_buffer[4] == '#')
					 {						 				
						CRC_Calculation_SLAVE();						
						//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
					   Receive_Come_Count = 0;	
					   Bits1.Slave_Cha_RX_First_Entry = 0;						   
					   //@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
					 }	
				 else
					 {
				   	   //@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
					   Receive_Come_Count = 0;	
					   Bits1.Slave_Cha_RX_First_Entry = 0;						   
					   //@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
					 }	
			 }
		   //----------------------------------------------------------------------------------		 
			else
			 {
		 		//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
			   Receive_Come_Count = 0;	
			   Bits1.Slave_Cha_RX_First_Entry = 0;						   
			   //@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
		     }   
			//----------------------------------------------------------------------------------
}
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
void CRC_Calculation_SLAVE(void)
{        
   //"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""	
   //"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""	
   if( CRC_RX_buffer[0] == '*' && CRC_RX_buffer[1] == Final_Address_Set_Buffer && CRC_RX_buffer[4] == '#') 
	{					
				//------------------------------------------------------------			   						   
				//------------------------------------------------------------				
				//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~	
				//MAIN MASTER - 16 RELAYS			
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				kkk = CRC_RX_buffer[2];

				if(!Bits2.Page_Lock_flag && !Bits2.F1_Lock_flag && !Bits2.Music_Lock_flag && !Bits2.INPUT_FOUR_PRESENT)
			     {
					if(kkk & 0x02)					
						RXD_Relay_Buffer[0] = 0xFF;
					else
						RXD_Relay_Buffer[0] = 0x00;
	
					if(kkk & 0x04)					
						RXD_Relay_Buffer[1] = 0xFF;
					else
						RXD_Relay_Buffer[1] = 0x00;
	
					if(kkk & 0x08)					
						RXD_Relay_Buffer[2] = 0xFF;
					else
						RXD_Relay_Buffer[2] = 0x00;
	
					if(kkk & 0x10)					
						RXD_Relay_Buffer[3] = 0xFF;
					else
						RXD_Relay_Buffer[3] = 0x00;
	
					if(kkk & 0x20)					
						RXD_Relay_Buffer[4] = 0xFF;
					else
						RXD_Relay_Buffer[4] = 0x00;
	
					if(kkk & 0x40)					
						RXD_Relay_Buffer[5] = 0xFF;
					else
						RXD_Relay_Buffer[5] = 0x00;
	
					if(kkk & 0x80)					
						RXD_Relay_Buffer[6] = 0xFF;
					else
						RXD_Relay_Buffer[6] = 0x00;
				 }
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				kkk = CRC_RX_buffer[3];

				if(!Bits2.Page_Lock_flag && !Bits2.F1_Lock_flag && !Bits2.Music_Lock_flag && !Bits2.INPUT_FOUR_PRESENT)
			     {
					if(kkk & 0x01)					
						RXD_Relay_Buffer[7] = 0xFF;
					else
						RXD_Relay_Buffer[7] = 0x00;
	
					if(kkk & 0x02)					
						RXD_Relay_Buffer[8] = 0xFF;
					else
						RXD_Relay_Buffer[8] = 0x00;
	
					if(kkk & 0x04)					
						RXD_Relay_Buffer[9] = 0xFF;
					else
						RXD_Relay_Buffer[9] = 0x00;		
				 }
				//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
				/*if(RXD_Relay_Buffer[0] == 0xFF || RXD_Relay_Buffer[1] == 0xFF || RXD_Relay_Buffer[2] == 0xFF || RXD_Relay_Buffer[3] == 0xFF || RXD_Relay_Buffer[4] == 0xFF || 
				   RXD_Relay_Buffer[5] == 0xFF || RXD_Relay_Buffer[6] == 0xFF || RXD_Relay_Buffer[7] == 0xFF || RXD_Relay_Buffer[8] == 0xFF || RXD_Relay_Buffer[9] == 0xFF)
				   Bits2.Zone_Select_Flag = 1;
				else*/
				   Bits2.Zone_Select_Flag = 1;				 
				//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
				if(!Bits2.Page_Lock_flag && !Bits2.F1_Lock_flag && !Bits2.Music_Lock_flag && !Bits2.INPUT_FOUR_PRESENT)
				 {
					if(Bits2.Zone_Select_Flag)
					   { 
							//##################################################
							if(kkk & 0x08 && !Bits2.Page_Lock_flag && !Bits2.Music_Lock_flag)		//F1
							  {
								Delay_Count = 0;
								Bits2.F1_Lock_flag = 1;
								RXD_Relay_Buffer[15] = 0xFF;
								Relay_Individual_Toggle();
							  }
							else
								RXD_Relay_Buffer[15] = 0x00;
							//##################################################
							if(kkk & 0x40 && !Bits2.F1_Lock_flag && !Bits2.Page_Lock_flag)	//MUSIC	
							  {
								Delay_Count = 0;
								Bits2.Music_Lock_flag = 1;
								RXD_Relay_Buffer[12] = 0xFF;
								Relay_Individual_Toggle();	
							 }
							else
								RXD_Relay_Buffer[12] = 0x00;	
							//##################################################
							if(kkk & 0x20 && !Bits2.F1_Lock_flag && !Bits2.Music_Lock_flag)			//PAGE
							  {
								Delay_Count = 0;
								Bits2.Page_Lock_flag = 1;
								RXD_Relay_Buffer[10] = 0xFF;
								Relay_Individual_Toggle();
							  }
							else
								RXD_Relay_Buffer[10] = 0x00;		
							//##################################################
					  }
					//##################################################
					if(kkk & 0x10)	//ALL ON
					  {
						for(i = 0; i <= 9; i++)
							RXD_Relay_Buffer[i] = 0xFF;
					
					  }				
					//##################################################				 
				}	
			 else 
				{
					kkk = CRC_RX_buffer[2];
					jjj = CRC_RX_buffer[3];

					if(kkk == 0xFF && jjj == 0x07)
					  {
						Bits2.Page_Lock_flag = 0;
						Bits2.F1_Lock_flag = 0;
						Bits2.Music_Lock_flag = 0;
						Bits2.Zone_Select_Flag = 0;	
					  }
			 	}   

			  kkk = CRC_RX_buffer[3];
			   if(!Bits2.INPUT_FOUR_PRESENT)
				 {
				   //if(kkk & 0x08)	//ALL OFF
				   if(kkk & 0x80)	//ALL OFF 	
					  {
						for(i = 0; i <= 10; i++)
							RXD_Relay_Buffer[i] = 0x00;
	
						RXD_Relay_Buffer[10] = 0x00;
						RXD_Relay_Buffer[12] = 0x00;
						RXD_Relay_Buffer[15] = 0x00;
	
						Bits2.Page_Lock_flag = 0;
						Bits2.F1_Lock_flag = 0;
						Bits2.Music_Lock_flag = 0;
						Bits2.Zone_Select_Flag = 0;	

						Relay_Individual_Toggle();
					  }
				 }

				//if(!Bits2.Page_Lock_flag && !Bits2.F1_Lock_flag && !Bits2.Music_Lock_flag && !Bits2.INPUT_FOUR_PRESENT)	
					//Relay_Individual_Toggle();

				if( (Bits2.Page_Lock_flag || Bits2.F1_Lock_flag || Bits2.Music_Lock_flag) && !Bits2.INPUT_FOUR_PRESENT)	
					Relay_Individual_Toggle();

				if(CRC_RX_buffer[2] == 0xFF && CRC_RX_buffer[3] == 0x07) 
			     {
					Bits6.INPUT_ONE_Flag = 1;					
				 }
				else
					Bits6.INPUT_ONE_Flag = 0;				
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				Nop();
				SIGNAL_LED = 1;	
				Nop();				 
				//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~	
				Serial_Time_Out = 0;	
				Bits.Time_Out_Flag = 0;
				//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~				
				Bits1.DC_GENERAL_Receive_Over_Flag = 1;  //RECEPTION IS OKAY		
				//------------------------------------------------------------					
	} 
   else
	{
		Bits1.DC_GENERAL_Receive_Over_Flag = 0;  //RECEPTION NOT OKAY	
	}			
}
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
//************************************************************//************************************************************//
void Relay_Individual_Toggle(void)
{
	if(RXD_Relay_Buffer[0] == 0xFF)
		RELAY1_ON;
	else if(RXD_Relay_Buffer[0] == 0x00)
		RELAY1_OFF;

	if(RXD_Relay_Buffer[1] == 0xFF)
		RELAY2_ON;
	else if(RXD_Relay_Buffer[1] == 0x00)
		RELAY2_OFF;

	if(RXD_Relay_Buffer[2] == 0xFF)
		RELAY3_ON;
	else if(RXD_Relay_Buffer[2] == 0x00)
		RELAY3_OFF;

	if(RXD_Relay_Buffer[3] == 0xFF)
		RELAY4_ON;
	else if(RXD_Relay_Buffer[3] == 0x00)
		RELAY4_OFF;

	if(RXD_Relay_Buffer[4] == 0xFF)
		RELAY5_ON;
	else if(RXD_Relay_Buffer[4] == 0x00)
		RELAY5_OFF;

	if(RXD_Relay_Buffer[5] == 0xFF)
		RELAY6_ON;
	else if(RXD_Relay_Buffer[5] == 0x00)
		RELAY6_OFF;

	if(RXD_Relay_Buffer[6] == 0xFF)
		RELAY7_ON;
	else if(RXD_Relay_Buffer[6] == 0x00)
		RELAY7_OFF;

	if(RXD_Relay_Buffer[7] == 0xFF)
		RELAY8_ON;
	else if(RXD_Relay_Buffer[7] == 0x00)
		RELAY8_OFF;

	if(RXD_Relay_Buffer[8] == 0xFF)
		RELAY9_ON;
	else if(RXD_Relay_Buffer[8] == 0x00)
		RELAY9_OFF;

	if(RXD_Relay_Buffer[9] == 0xFF)
		RELAY10_ON;
	else if(RXD_Relay_Buffer[9] == 0x00)
		RELAY10_OFF;

	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	if(RXD_Relay_Buffer[10] == 0xFF)
		RELAY11_ON;
	else if(RXD_Relay_Buffer[10] == 0x00)
		RELAY11_OFF;
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	if(RXD_Relay_Buffer[12] == 0xFF)
		RELAY14_ON;
	else if(RXD_Relay_Buffer[12] == 0x00)
		RELAY14_OFF;
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	if(RXD_Relay_Buffer[15] == 0xFF)
		RELAY15_ON;
	else if(RXD_Relay_Buffer[15] == 0x00)
		RELAY15_OFF;
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
}
//************************************************************//************************************************************//
//***************************************************************************************************************
//***************************************************************************************************************
//***************************************************************************************************************
//***********************************************************************************************************************  
//*****************************************************************************************************
//*****************************************************************************************************
