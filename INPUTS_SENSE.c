//***********INCLUDING HEADER FILES***************************//
#include <p18f25k22.h> 
#include <stdio.h> 
#include "Ports.h"
#include "Macro.h" 
//************************************************************//
void Inputs_Read(void);

unsigned int Input1_Count1 = 0;			
unsigned int Input1_Count2 = 0;

unsigned int Input2_Count1 = 0;			
unsigned int Input2_Count2 = 0;	

unsigned int Input3_Count1 = 0;			
unsigned int Input3_Count2 = 0;	

unsigned int Input4_Count1 = 0;			
unsigned int Input4_Count2 = 0;	
//************************************************************//
void Inputs_Read(void)
{    
  //---------------------------------------------------------------------------
  //Input - 0
  //---------------------------------------------------------------------------
  if(!INPUT0)
	{
	   if(++Input1_Count1 >= INPUTS_SENSE_DELAY)
		 {
			Input1_Count1 = INPUTS_SENSE_DELAY;			
			Input1_Count2 = 0; 	
				
			Bits6.INPUT_ONE_Flag = 1;		
		 }
	}
  else if(INPUT0)
	{
	   if(++Input1_Count2 >= INPUTS_SENSE_DELAY)
		 {
			Input1_Count2 = INPUTS_SENSE_DELAY;			
			Input1_Count1 = 0; 				
					
			Bits6.INPUT_ONE_Flag = 0;
		 }
	}
  //---------------------------------------------------------------------------
  //Input - 1
  //---------------------------------------------------------------------------
  if(!INPUT1)
	{
	   if(++Input2_Count1 >= INPUTS_SENSE_DELAY)
		 {
			Input2_Count1 = INPUTS_SENSE_DELAY;			
			Input2_Count2 = 0; 	
			
			Bits6.INPUT_TWO_Flag = 1;				
		 }
	}
  else if(INPUT1)
	{
	   if(++Input2_Count2 >= INPUTS_SENSE_DELAY)
		 {
			Input2_Count2 = INPUTS_SENSE_DELAY;			
			Input2_Count1 = 0; 	

			Bits6.INPUT_TWO_Flag = 0;								
		 }
	}
  //---------------------------------------------------------------------------
  //Input - 2
  //---------------------------------------------------------------------------
  if(!INPUT2)
	{
	   if(++Input3_Count1 >= INPUTS_SENSE_DELAY)
		 {
			Input3_Count1 = INPUTS_SENSE_DELAY;			
			Input3_Count2 = 0; 
		
			Bits6.INPUT_THREE_Flag = 1;
		 }
	}
  else if(INPUT2)
	{
	   if(++Input3_Count2 >= INPUTS_SENSE_DELAY)
		 {
			Input3_Count2 = INPUTS_SENSE_DELAY;			
			Input3_Count1 = 0; 			
			
			Bits6.INPUT_THREE_Flag = 0;
		 }
	}
  //---------------------------------------------------------------------------
  //Input - 3
  //---------------------------------------------------------------------------
  if(!INPUT3)
	{
	   if(++Input4_Count1 >= INPUTS_SENSE_DELAY)
		 {
			Input4_Count1 = INPUTS_SENSE_DELAY;			
			Input4_Count2 = 0; 
			
			Bits6.INPUT_FOUR_Flag = 1;
		 }
	}
  else if(INPUT3)
	{
	   if(++Input4_Count2 >= INPUTS_SENSE_DELAY)
		 {
			Input4_Count2 = INPUTS_SENSE_DELAY;			
			Input4_Count1 = 0; 	
		
			Bits6.INPUT_FOUR_Flag = 0;
		 }
	}
  //---------------------------------------------------------------------------    
}
//----------------------------------------------------------------------------------------------------------------------------
