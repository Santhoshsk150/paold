//****************************************************************
//****************************************************************
#define RELAY1_ON          Relay_Buffer |= 0x0001 
#define RELAY1_OFF         Relay_Buffer &= 0xFFFE

#define RELAY2_ON          Relay_Buffer |= 0x0002 
#define RELAY2_OFF         Relay_Buffer &= 0xFFFD

#define RELAY3_ON          Relay_Buffer |= 0x0004 
#define RELAY3_OFF         Relay_Buffer &= 0xFFFB

#define RELAY4_ON          Relay_Buffer |= 0x0008 
#define RELAY4_OFF         Relay_Buffer &= 0xFFF7

#define RELAY5_ON          Relay_Buffer |= 0x0010 
#define RELAY5_OFF         Relay_Buffer &= 0xFFEF

#define RELAY6_ON          Relay_Buffer |= 0x0020 
#define RELAY6_OFF         Relay_Buffer &= 0xFFDF

#define RELAY7_ON          Relay_Buffer |= 0x0040 
#define RELAY7_OFF         Relay_Buffer &= 0xFFBF

#define RELAY8_ON          Relay_Buffer |= 0x0080 
#define RELAY8_OFF         Relay_Buffer &= 0xFF7F
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
#define RELAY9_ON          Relay_Buffer |= 0x0100 
#define RELAY9_OFF         Relay_Buffer &= 0xFEFF

#define RELAY10_ON         Relay_Buffer |= 0x0200 
#define RELAY10_OFF        Relay_Buffer &= 0xFDFF

#define RELAY11_ON         Relay_Buffer |= 0x0400 
#define RELAY11_OFF        Relay_Buffer &= 0xFBFF

#define RELAY12_ON         Relay_Buffer |= 0x0800 
#define RELAY12_OFF        Relay_Buffer &= 0xF7FF

#define RELAY13_ON         Relay_Buffer |= 0x1000 
#define RELAY13_OFF        Relay_Buffer &= 0xEFFF

#define RELAY14_ON         Relay_Buffer |= 0x2000 
#define RELAY14_OFF        Relay_Buffer &= 0xDFFF

#define RELAY15_ON         Relay_Buffer |= 0x4000 
#define RELAY15_OFF        Relay_Buffer &= 0xBFFF
//****************************************************************
#define PROXI_COUNT		  	 2
#define ADDRESS_SENSE_DELAY  1000
#define INPUTS_SENSE_DELAY   1000
//****************************************************************
//extern void InterruptHandlerHigh(void);
extern void tmr(void);
extern void button (void);

/*#pragma code high_vector_section=0x8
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
*/
//************************************************************
extern void initialise2(void);
extern void SetUp(void);

extern void delay(unsigned char sss);
extern void main_delay(unsigned long ttt);
extern void eeprom_main_delay(unsigned int eee);

extern void Write_EEPROM(unsigned char Addr1,unsigned char Data);
extern unsigned char Read_EEPROM(unsigned char Addr);
extern void All_default_write_read(void);
//***************************************************
//***************************************************
//*****************************************************************************************************
extern void Shift_Register_Display(void);
extern unsigned int Relay_Buffer;
extern unsigned int Prev_Relay_Buffer;
//***************************************************************************************************************s
extern unsigned   int    iii;
//---------------------------------------
extern unsigned char PORTD_backup;
extern unsigned char WREG_backup;
extern unsigned char STATUS_backup;
extern unsigned char BSR_backup;
//----------------------------------------
//************************************************************************************************
//**********************************************
extern struct {
    unsigned keyflag:1;
    unsigned key_entry_flag:1;
    unsigned Time_Out_Flag:1;
    unsigned Key1_Common_Flag:1;
    unsigned Key2_Common_Flag:1;
    unsigned Key3_Common_Flag:1;
    unsigned Key4_Common_Flag:1;
    unsigned over_f:1;   //okay
	
  }Bits;
  
extern struct {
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

extern struct {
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

extern struct {
    unsigned sudden_flag:1;
    unsigned polf_previous:1;
    unsigned on_off_disp:1;
    unsigned on_time_flag:1;
    unsigned off_time_flag:1;         
    unsigned calib_flag:1;
    unsigned noise_flag:1;
    unsigned noise_pol_flag:1;
  }Bits3;

extern struct {
    unsigned ADC_protect_flag:1;
    unsigned Initial_Tare:1;
    unsigned Hys1_Flag:1;
    unsigned Hys2_Flag:1;
    unsigned main_backup_polf:1;
  }Bits4;

extern struct {
    unsigned auto_zero_flag:1;
    unsigned relay_sel_flag:1;
    unsigned Start_Timer:1;
    unsigned Set_Over_flag:1;
    unsigned Error_Set_flag:1;         
    unsigned Peak_Hold_Flag:1;
    unsigned Peak_PV_Flag:1;
    unsigned :1;
  }Bits5;

extern struct {
    unsigned INPUT_ONE_Flag:1;
    unsigned INPUT_TWO_Flag:1;
    unsigned INPUT_THREE_Flag:1;
    unsigned INPUT_FOUR_Flag:1;
    unsigned Fuzzy_tare_flag:1;         
    unsigned Peak_polf_disp:1;
    unsigned LH_SP_Flag:1;
    unsigned LOW_HIGH_SP_FLAG:1;
  }Bits6;

extern struct {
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
//######################################################################################
//######################################################################################
extern unsigned char Serial_Data;
//************************************************************************************************
//********************************************************************************************************************************************************************************
//UART 2
extern unsigned int Serial_Delay;
extern unsigned char Serial_Data_UART1;
//************************************************************************************************
extern void Address_Read(void);

extern unsigned char Address_Set_Buffer;
extern unsigned char Final_Address_Set_Buffer;
	 	
extern unsigned int Address1_Count1;			
extern unsigned int Address1_Count2;

extern unsigned int Address2_Count1;			
extern unsigned int Address2_Count2;	

extern unsigned int Address3_Count1;			
extern unsigned int Address3_Count2;	

extern unsigned int Address4_Count1;			
extern unsigned int Address4_Count2;	
//************************************************************//
extern void Inputs_Read(void);

extern unsigned int Input1_Count1;			
extern unsigned int Input1_Count2;

extern unsigned int Input2_Count1;			
extern unsigned int Input2_Count2;	

extern unsigned int Input3_Count1;			
extern unsigned int Input3_Count2;	

extern unsigned int Input4_Count1;			
extern unsigned int Input4_Count2;	
//************************************************************//
extern void Stop_Slogan_Command(void);
extern void volume_control_command(void);
extern void play_time_command(unsigned char Dongle);
extern void MP3_Reset_command(void);
extern void Universal_Stop_Command(void);

extern void General_DAY_Core_Control(void);
extern unsigned int BUSY_debounce;
extern unsigned char MESSAGE_HEX;	
extern unsigned char Status_Hex;

extern void Four_Key_Sense(void);
extern void Four_Key_Sense_V2(void);

extern unsigned char EXT1_presense1;
extern unsigned char EXT1_presense2;
extern unsigned char EXT1_presense3;
extern unsigned char EXT1_presense4;
extern unsigned char EXT1_presense5;

extern unsigned char EXT1_presense6;

extern unsigned char EXT1_presense1A;
extern unsigned char EXT1_presense2A;
extern unsigned char EXT1_presense3A;
extern unsigned char EXT1_presense4A;
extern unsigned char EXT1_presense5A;
//*****************************************************************************************
//RECEIVE
extern void Receive_Check_Final(void);
extern void Receive_Command_INT(void);
extern void CRC_Calculation_SLAVE(void);
extern void CRC_Calculation_SLAVE_V2(void);
extern void Relay_Individual_Toggle(void);

extern unsigned char Serial_Data;
extern unsigned char Receive_Come_Count;	
extern unsigned char CRC_RX_buffer[10];
extern unsigned char RX_dataLength;
extern unsigned int RX_CheckSum;
extern unsigned char RX_lowCRC;
extern unsigned char RX_highCRC;

extern unsigned char REGISTER_TAP_HEX;

extern unsigned char RELAY_HEX;
extern unsigned char Prev_RELAY_HEX;
extern unsigned char RXD_Relay_Buffer[18];
extern unsigned int Serial_Time_Out;
extern unsigned char Count_Time_Out;
extern unsigned int j,i;
extern unsigned char kkk;
//************************************************************************************************
extern void Main_Transmit_Routine(void);
extern void Transmit_Write_Buffer_Routine(void);
extern void Transmit_IP_Buffer_Routine(void);

extern unsigned char CRC_TX_buffer[16];
extern unsigned char k,l;  
extern unsigned int TX_CheckSum;
extern unsigned char TX_dataLength;
extern unsigned char TX_lowCRC;
extern unsigned char TX_highCRC;
//***********************************************************************
extern unsigned int Delay_Count;
