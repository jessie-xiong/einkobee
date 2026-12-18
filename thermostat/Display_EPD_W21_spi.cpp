#include "Display_EPD_W21_spi.h"
#include <SPI.h>

// shortcut: 10 MHz is a conservative guess; check the max SCL write clock in the GDEH0576T81 datasheet before raising it.
static const SPISettings epdSpiSettings(10000000, MSBFIRST, SPI_MODE0);

// Hardware SPI on the board's EPD pins (SCK 18, MOSI 23). The panel is the only device we talk to,
// so the transaction stays open and per-byte writes skip the bus lock.
void EPD_W21_SPI_begin(void)
{
    SPI.begin(18, -1, 23, -1);
    SPI.beginTransaction(epdSpiSettings);
}

void SPI_Write(unsigned char value)
{
    SPI.transfer(value);
}
//SPI write command
void EPD_W21_WriteCMD(unsigned char command)
{
	EPD_W21_CS_0;
	EPD_W21_DC_0;  // D/C#   0:command  1:data  
	SPI_Write(command);
	EPD_W21_CS_1;
}
//SPI write data
void EPD_W21_WriteDATA(unsigned char datas)
{
	EPD_W21_CS_0;
	EPD_W21_DC_1;  // D/C#   0:command  1:data
	SPI_Write(datas);
	EPD_W21_CS_1;
}
// SPI write a block of data with one CS/DC setup.
void EPD_W21_WriteDATA_Bytes(const unsigned char* data, size_t len)
{
	EPD_W21_CS_0;
	EPD_W21_DC_1;
	SPI.writeBytes(data, len);
	EPD_W21_CS_1;
}
unsigned char EPD_W21_ReadDATA(void)
{
	
	unsigned char i,temp;
   // The panel answers on the shared SDA line (3-wire read), so release hardware SPI and bit-bang this one byte.
   SPI.endTransaction();
   SPI.end();
   pinMode(18, OUTPUT); //SCL
   pinMode(23, INPUT);  //SDA IN
    EPD_W21_CS_0;                   
	  EPD_W21_DC_1;		// command write(Must be added)
     for(i=0; i<8; i++)   
    {
    EPD_W21_CLK_0;
		if(EPD_W21_READ==1)    	
	    temp=(temp<<1)|0x01;
		else
      temp=temp<<1;
    EPD_W21_CLK_1; 
    EPD_W21_CLK_0; 
    }
	pinMode(23, OUTPUT);  //SDA OUT
	EPD_W21_CS_1;
	EPD_W21_SPI_begin();
	return(temp);
}
