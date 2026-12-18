#include "Display_EPD_W21_spi.h"
#include "Display_EPD_W21.h"
#include "Arduino.h"

void delay_xms(unsigned int xms)
{
  delay(xms);
}
int Read_temp(void)
{

   unsigned char temp1;	
    EPD_W21_WriteCMD(0x40);
    lcd_chkstatus();          //waiting for the electronic paper IC to release the idle signal
    temp1=EPD_W21_ReadDATA();  //temp1£ºD11 D10 D9 D8 D7 D6 D5 D4                         
	return temp1;
}
void Write_LUT_All(void)
{
	int tempvalue;
	int temp;
	temp = Read_temp();
  Serial.print(temp);
	if(temp <= 5)
	{
		tempvalue=232;  // -24
	}
	else if(temp <=10) 
	{
		tempvalue=235;   // -21
	}
	else if(temp <=20)
	{
		tempvalue=238;   // -18
	}
	else if(temp <=30)
	{
		 tempvalue=241;   // -15
	}
	else if(temp <=127)
	{
		tempvalue=244;    // -12
	}
	else
	{
		tempvalue=232;
	}
	
	EPD_W21_WriteCMD(0xE0); 
	EPD_W21_WriteDATA(0x02);
	EPD_W21_WriteCMD(0xE6);  
	EPD_W21_WriteDATA(tempvalue);
	
	EPD_W21_WriteCMD(0xA5);      
	lcd_chkstatus();          //waiting for the electronic paper IC to release the idle signal
	delay_xms(10);//At least 10ms delay 	
	
}

void EPD_init(void)
{
	delay_xms(10);//At least 10ms delay 	
	EPD_W21_RST_0;		// Module reset
	delay_xms(10);//At least 10ms delay 
	EPD_W21_RST_1;
	delay_xms(10);//At least 10ms delay 
	lcd_chkstatus();          //waiting for the electronic paper IC to release the idle signal

	EPD_W21_WriteCMD(0x00);  //PSR
	EPD_W21_WriteDATA(0x27);
	EPD_W21_WriteDATA(0x0E);
	lcd_chkstatus();          //waiting for the electronic paper IC to release the idle signal

	EPD_W21_WriteCMD(0x06);//BTST
	EPD_W21_WriteDATA(0x0F);
	EPD_W21_WriteDATA(0x8B);
	EPD_W21_WriteDATA(0x9C);
	EPD_W21_WriteDATA(0xC1);

	EPD_W21_WriteCMD(0xE7);     //PST
	EPD_W21_WriteDATA(0xC1);

	EPD_W21_WriteCMD(0x30);// frame go with waveform
	EPD_W21_WriteDATA(0x08); 	

	EPD_W21_WriteCMD(0x50);//CDI
	EPD_W21_WriteDATA(0x77);  //border white

	EPD_W21_WriteCMD(0x61);//0x61	
	EPD_W21_WriteDATA(Source_BITS/256);	
	EPD_W21_WriteDATA(Source_BITS%256);	
	EPD_W21_WriteDATA(Gate_BITS/256);	
	EPD_W21_WriteDATA(Gate_BITS%256);	

	EPD_W21_WriteCMD(0x62);  // HTOTAL       
	EPD_W21_WriteDATA(0x98);                                                      	
	EPD_W21_WriteDATA(0x98);
	EPD_W21_WriteDATA(0x98);                                                      	
	EPD_W21_WriteDATA(0x75);
	EPD_W21_WriteDATA(0xCA);                                                      	
	EPD_W21_WriteDATA(0xB2); 
	EPD_W21_WriteDATA(0x98);                                                      	
	EPD_W21_WriteDATA(0x7E); 

	EPD_W21_WriteCMD(0x65);   //GSST
	EPD_W21_WriteDATA(0x00);  
	EPD_W21_WriteDATA(0x00);
	EPD_W21_WriteDATA(0x00);  
	EPD_W21_WriteDATA(0x00);

	EPD_W21_WriteCMD(0xE9);     //PST
	EPD_W21_WriteDATA(0x01);

	Write_LUT_All();
	
	EPD_W21_WriteCMD(0x04); //Power on
	lcd_chkstatus();          //waiting for the electronic paper IC to release the idle signal
	

}
void EPD_sleep(void)
{  	
	EPD_W21_WriteCMD(0X02);  	//power off
	EPD_W21_WriteDATA(0x00);
	lcd_chkstatus();          //waiting for the electronic paper IC to release the idle signal
   
	EPD_W21_WriteCMD(0X07);  	//deep sleep
	EPD_W21_WriteDATA(0xA5);
}
void EPD_update(void)
{   
  EPD_W21_WriteCMD(0x12); //Display Update Control
	EPD_W21_WriteDATA(0x00);
  lcd_chkstatus();   
}

void lcd_chkstatus(void)
{ 
  while(1)
  {	 //=0 BUSY
     if(isEPD_W21_BUSY==1) break;
  }  
}


void Display_All_Black(void)
{
  unsigned long i;

  EPD_W21_WriteCMD(0x10);
	lcd_chkstatus();
	for(i=0;i<ALLSCREEN_BYTES*2;i++)  // FIX: Was ALLSCREEN_BYTES, should be *2
	{
		EPD_W21_WriteDATA(0x00);
	}
  EPD_update();

}

// One panel row: 2 bits per pixel, so Source_BITS/4 bytes. Rows go out in one SPI burst.
static unsigned char rowBuf[Source_BITS / 4];

void Display_All_White(void)
{
  EPD_W21_WriteCMD(0x10);
	lcd_chkstatus();
	memset(rowBuf, 0xFF, sizeof rowBuf);
	for (int row = 0; row < Gate_BITS; row++)
		EPD_W21_WriteDATA_Bytes(rowBuf, sizeof rowBuf);
	
	 EPD_update();	
}

// Expand 4 one-bit pixels (MSB first) to 4 two-bit pixels: 1 -> 11 (white), 0 -> 00 (black).
static unsigned char expandNibble(unsigned char nibble)
{
  unsigned char out = 0;
  for (int k = 3; k >= 0; k--)
    if (nibble & (1 << k)) out |= 0x03 << (2 * k);
  return out;
}

void EPD_W21_WriteDATA_1To2(const unsigned char* picData)
{
  for (int row = 0; row < Gate_BITS; row++)
  {
    const unsigned char* src = picData + row * (Source_BITS / 8);
    for (int j = 0; j < Source_BITS / 8; j++)
    {
      rowBuf[2 * j] = expandNibble(src[j] >> 4);
      rowBuf[2 * j + 1] = expandNibble(src[j] & 0x0F);
    }
    EPD_W21_WriteDATA_Bytes(rowBuf, sizeof rowBuf);
  }
}


void PIC_display(const unsigned char* picData)
{ 
  EPD_W21_WriteCMD(0x10);
	EPD_W21_WriteDATA_1To2(picData);
	//update
  EPD_update();	
}


void EPD_init_Part(void)
{
  delay_xms(10);//At least 10ms delay
	EPD_W21_RST_0;		// Module reset
	delay_xms(10);//At least 10ms delay
	EPD_W21_RST_1;
	delay_xms(10);//At least 10ms delay
	lcd_chkstatus();          //waiting for the electronic paper IC to release the idle signal

	EPD_W21_WriteCMD(0x00);  //PSR
	EPD_W21_WriteDATA(0x27);
	EPD_W21_WriteDATA(0x0E);
	lcd_chkstatus();          //waiting for the electronic paper IC to release the idle signal

	EPD_W21_WriteCMD(0x06);//BTST
	EPD_W21_WriteDATA(0x0F);
	EPD_W21_WriteDATA(0x8B);
	EPD_W21_WriteDATA(0x9C);
	EPD_W21_WriteDATA(0xC1);

	EPD_W21_WriteCMD(0xE7);     //PST
	EPD_W21_WriteDATA(0xC1);

	EPD_W21_WriteCMD(0x30);// frame go with waveform
	EPD_W21_WriteDATA(0x08);  // vendor value. 0x87 was faster (540 ms) but partial updates came out blank after sleep or power cycle

	EPD_W21_WriteCMD(0x50);//CDI
	EPD_W21_WriteDATA(0x17);  // FASTEST: 0x17 - most aggressive timing

	EPD_W21_WriteCMD(0x61);//0x61	
	EPD_W21_WriteDATA(Source_BITS/256);	
	EPD_W21_WriteDATA(Source_BITS%256);	
	EPD_W21_WriteDATA(Gate_BITS/256);	
	EPD_W21_WriteDATA(Gate_BITS%256);	

	EPD_W21_WriteCMD(0x62);  // HTOTAL       
	EPD_W21_WriteDATA(0x98);                                                      	
	EPD_W21_WriteDATA(0x98);
	EPD_W21_WriteDATA(0x98);                                                      	
	EPD_W21_WriteDATA(0x75);
	EPD_W21_WriteDATA(0xCA);                                                      	
	EPD_W21_WriteDATA(0xB2); 
	EPD_W21_WriteDATA(0x98);                                                      	
	EPD_W21_WriteDATA(0x7E); 

	EPD_W21_WriteCMD(0x65);   //GSST
	EPD_W21_WriteDATA(0x00);  
	EPD_W21_WriteDATA(0x00);
	EPD_W21_WriteDATA(0x00);  
	EPD_W21_WriteDATA(0x00);

	EPD_W21_WriteCMD(0xE9);     //PST
	EPD_W21_WriteDATA(0x01);
	
	//Partial OTP
	 EPD_W21_WriteCMD(0xE0);
	 EPD_W21_WriteDATA(0x00);
	 EPD_W21_WriteCMD(0xA5);
	 lcd_chkstatus();   
	 
	 EPD_W21_WriteCMD(0x04); //Power on
	 lcd_chkstatus();          //waiting for the electronic paper IC to release the idle signal
				 
}
void BLACK_TO_WHITE(void)
{
  unsigned int i,j,pcnt,pcnt1;
  
 
 
   
	EPD_W21_WriteCMD(0x10);   // DTM1 Write
lcd_chkstatus();  
                
  pcnt = 0;
 
  for(i=0; i <680; i++)							
  {
    
          for(j=0; j<115; j++)						
          {
            
              EPD_W21_WriteDATA(0xFF);
              EPD_W21_WriteDATA(0x00);
							
            
            pcnt++;
           
           
          }     
  }
  EPD_update();
 

}

void WHITE_TO_BLACK(void)
{
  unsigned int i,j,pcnt,pcnt1;
  
 
 
   
	EPD_W21_WriteCMD(0x10);   // DTM1 Write
lcd_chkstatus();  
                
  pcnt = 0;
 
  for(i=0; i <680; i++)							
  {
    
          for(j=0; j<115; j++)						
          {
            
              EPD_W21_WriteDATA(0x00);
              EPD_W21_WriteDATA(0xFF);							
            
            pcnt++;
           
           
          }     
  }
  EPD_update();
 

}

// Old/new image bits for 8 pixels -> 16 bits: bit 2p+1 = old pixel p, bit 2p = new pixel p.
static unsigned short bitInterleave(const unsigned char bytes1, const unsigned char bytes2)
{
  unsigned short result = 0;
  for (int p = 0; p < 8; p++)
  {
    result |= ((bytes1 >> p) & 1) << (2 * p + 1);
    result |= ((bytes2 >> p) & 1) << (2 * p);
  }
  return result;
}
void PIC_display_Part_ALL(const unsigned char *bytes1, const unsigned char *bytes2)
{
	EPD_W21_WriteCMD(0x10);   // DTM1 Write
	lcd_chkstatus(); 

	unsigned int pcnt = 0;
	for (int row = 0; row < Gate_BITS; row++)
	{
		for (int j = 0; j < Source_BITS / 8; j++)
		{
			unsigned short v = bitInterleave(bytes1[pcnt], bytes2[pcnt]);
			rowBuf[2 * j] = v >> 8;
			rowBuf[2 * j + 1] = v & 0xFF;
			pcnt++;
		}
		EPD_W21_WriteDATA_Bytes(rowBuf, sizeof rowBuf);
	}
	EPD_update();

}

/***********************************************************
						end file
***********************************************************/

