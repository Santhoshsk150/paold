//***********INCLUDING HEADER FILES***************************//
#include <p18f25k22.h> 
#include <stdio.h> 
#include "Ports.h"
#include "Macro.h" 
//************************************************************//
void Address_Read(void);

unsigned char Address_Set_Buffer = 0x00;
unsigned char Final_Address_Set_Buffer = 0;
	 	
unsigned int Address1_Count1 = 0;			
unsigned int Address1_Count2 = 0;

unsigned int Address2_Count1 = 0;			
unsigned int Address2_Count2 = 0;	

unsigned int Address3_Count1 = 0;			
unsigned int Address3_Count2 = 0;	

unsigned int Address4_Count1 = 0;			
unsigned int Address4_Count2 = 0;	
//************************************************************//
void Address_Read(void)
{    
  //---------------------------------------------------------------------------
  //ADDRESS - 0
  //---------------------------------------------------------------------------
  if(!ADDRESS0)
	{
	   if(++Address1_Count1 >= ADDRESS_SENSE_DELAY)
		 {
			Address1_Count1 = ADDRESS_SENSE_DELAY;			
			Address1_Count2 = 0; 
	
			Address_Set_Buffer &= 0xFE;				
		 }
	}
  else if(ADDRESS0)
	{
	   if(++Address1_Count2 >= ADDRESS_SENSE_DELAY)
		 {
			Address1_Count2 = ADDRESS_SENSE_DELAY;			
			Address1_Count1 = 0; 	
			
			Address_Set_Buffer |= 0x01;			
		 }
	}
  //---------------------------------------------------------------------------
  //ADDRESS - 1
  //---------------------------------------------------------------------------
  if(!ADDRESS1)
	{
	   if(++Address2_Count1 >= ADDRESS_SENSE_DELAY)
		 {
			Address2_Count1 = ADDRESS_SENSE_DELAY;			
			Address2_Count2 = 0; 
	
			Address_Set_Buffer &= 0xFD;		
		 }
	}
  else if(ADDRESS1)
	{
	   if(++Address2_Count2 >= ADDRESS_SENSE_DELAY)
		 {
			Address2_Count2 = ADDRESS_SENSE_DELAY;			
			Address2_Count1 = 0; 
			
			Address_Set_Buffer |= 0x02;			
		 }
	}
  //---------------------------------------------------------------------------
  //ADDRESS - 2
  //---------------------------------------------------------------------------
  if(!ADDRESS2)
	{
	   if(++Address3_Count1 >= ADDRESS_SENSE_DELAY)
		 {
			Address3_Count1 = ADDRESS_SENSE_DELAY;			
			Address3_Count2 = 0; 
	
			Address_Set_Buffer &= 0xFB;			
		 }
	}
  else if(ADDRESS2)
	{
	   if(++Address3_Count2 >= ADDRESS_SENSE_DELAY)
		 {
			Address3_Count2 = ADDRESS_SENSE_DELAY;			
			Address3_Count1 = 0; 	
			
			Address_Set_Buffer |= 0x04;	
		 }
	}
  //---------------------------------------------------------------------------
  //ADDRESS - 3
  //---------------------------------------------------------------------------
  if(!ADDRESS3)
	{
	   if(++Address4_Count1 >= ADDRESS_SENSE_DELAY)
		 {
			Address4_Count1 = ADDRESS_SENSE_DELAY;			
			Address4_Count2 = 0; 
	
			Address_Set_Buffer &= 0xF7;
		 }
	}
  else if(ADDRESS3)
	{
	   if(++Address4_Count2 >= ADDRESS_SENSE_DELAY)
		 {
			Address4_Count2 = ADDRESS_SENSE_DELAY;			
			Address4_Count1 = 0; 	
			
			Address_Set_Buffer |= 0x08;
		 }
	}
  //---------------------------------------------------------------------------  
  //---------------------------------------------------------------------------  
  Final_Address_Set_Buffer = Address_Set_Buffer + 2;  
  //---------------------------------------------------------------------------
  //---------------------------------------------------------------------------  
}
//----------------------------------------------------------------------------------------------------------------------------
		/*		//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
				if(Final_Address_Set_Buffer == 1)
				  RELAY1_ON;
				else
				  RELAY1_OFF;

				if(Final_Address_Set_Buffer == 2)
				  RELAY2_ON;
				else
				  RELAY2_OFF;

				if(Final_Address_Set_Buffer == 3)
				  RELAY3_ON;
				else
				  RELAY3_OFF;

				if(Final_Address_Set_Buffer == 4)
				  RELAY4_ON;
				else
				  RELAY4_OFF;
				//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
				if(Final_Address_Set_Buffer == 5)
				  RELAY5_ON;
				else
				  RELAY5_OFF;

				if(Final_Address_Set_Buffer == 6)
				  RELAY6_ON;
				else
				  RELAY6_OFF;

				if(Final_Address_Set_Buffer == 7)
				  RELAY7_ON;
				else
				  RELAY7_OFF;

				if(Final_Address_Set_Buffer == 8)
				  RELAY8_ON;
				else
				  RELAY8_OFF;
				//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
				if(Final_Address_Set_Buffer == 9)
				  RELAY9_ON;
				else
				  RELAY9_OFF;

				if(Final_Address_Set_Buffer == 10)
				  RELAY10_ON;
				else
				  RELAY10_OFF;

				if(Final_Address_Set_Buffer == 11)
				  RELAY11_ON;
				else
				  RELAY11_OFF;

				if(Final_Address_Set_Buffer == 12)
				  RELAY12_ON;
				else
				  RELAY12_OFF;
				//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
				if(Final_Address_Set_Buffer == 13)
				  RELAY13_ON;
				else
				  RELAY13_OFF;

				if(Final_Address_Set_Buffer == 14)
				  RELAY14_ON;
				else
				  RELAY14_OFF;

				if(Final_Address_Set_Buffer == 15)
				  RELAY15_ON;
				else
				  RELAY15_OFF;				
				//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~	
			*/

