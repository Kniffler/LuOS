#include "test_suite.h"
#include "buffy.h"
#include "i2ckbd.h"
#include "src/extram/extram.h"
#include "src/include/debug.h"
#include "ui.h"

extern void suite_TestGrid(MBNA AGrid_t *grid, size_t x_step, size_t y_step)
{
	static unsigned char str[] =  "sphinx of black quartz judge my vow SPHINX OF BLACK QUARTZ JUDGE MY VOW 012345789 !\" #$%&/()=?'@§{[]}+*-_.:,;~^<> \017sphinx of black quartz judge my vow SPHINX OF BLACK QUARTZ JUDGE MY VOW 012345789 !\" #$%&/()=?'@§{[]}+*-_.:,;~^<>\016\0";
	static unsigned char str2[] = " ";

	static unsigned char command[512];
	uint8_t sub = 32;

	int x = 0, y = 0, c = -1;
	bool grid_shift_mode = 0;

	ui_PrintString(MBNAP grid, x, str, strlen(str));
	// lcd_refresh(lcd_buffer);
	kbd_Init();
	for(;;)
	{
		c = kbd_Read();
		if(c==-1) { continue; }

		if(c=='u') { lcd_ShowDisplayTop(); continue; }
		if(c=='j') { lcd_ShowDisplayBot(); continue; }
		if(c=='m') { suite_MemoryByte(sub); continue; }
		if(c=='h') { sub--; suite_MemoryByte(sub); continue; }
		if(c=='k') { sub++; suite_MemoryByte(sub); continue; }
		if(c=='1') { lcd_Clear(MBNAP BLACK); }
		if(c=='2') { lcd_Clear(MBNAP WHITE);}
		if(c=='3') { lcd_Clear(MBNAP RED); }
		if(c=='4') { lcd_Clear(MBNAP GREEN); }
		if(c=='5') { lcd_Clear(MBNAP BLUE); }
		if(c=='6') { lcd_Clear(MBNAP VIOLET); }
		if(c=='7') { lcd_Clear(MBNAP YELLOW); }
		if(c=='8') { lcd_Clear(MBNAP ORANGE); }
		if(grid_shift_mode)
		{
			switch(c)
			{
				case KEY_UP:	grid->pixelOffsetY--; break;
				case KEY_DOWN:	grid->pixelOffsetY++; break;
				case KEY_LEFT:	grid->pixelOffsetX--; break;
				case KEY_RIGHT:	grid->pixelOffsetX++; break;
				case 'g': grid_shift_mode = false; continue; break;
			}
			ui_ShowDemo(MBNAP grid);
			// lcd_refresh(lcd_buffer);
			continue;
		}

		switch(c)
		{
			case KEY_UP:	y -= y_step; break;
			case KEY_DOWN:	y += y_step; break;
			case KEY_LEFT:	x -= x_step; break;
			case KEY_RIGHT:	x += x_step; break;
			case 'g':
				grid_shift_mode = true;
				ui_ShowDemo(MBNAP grid);
				// lcd_refresh(lcd_buffer);
				continue; break;
		}
		if(y<0) { y += grid->glyph_count_vertical; }
		if(x<0) { x += grid->glyph_count_horizontal; }
		y %= grid->glyph_count_vertical;
		x %= grid->glyph_count_horizontal;
		lcd_Clear(MBNAP BLACK);
		ui_PrintString(MBNAP grid, (y*grid->glyph_count_horizontal) + x, str, strlen(str));
		// lcd_Refresh(lcd_buffer);
	}
}

extern void suite_MemoryByte(uint8_t subject)
{
	static int init = 0;
	if(!init) { extram_initAll(); init = 1; }
	const uint32_t addr = 20;
	uint8_t testByte = subject, read[4];
	DEBUG_PRINT("Byte test subject: 0x%X, 0b%b, \'%c\'\n", testByte, testByte, testByte);

	extram_writeSPI(addr, testByte);
	// extram_enterQuadMode();
	// extram_writeQPI(addr+1, testByte);
	// read[2] = extram_readQPI(addr);
	// read[3] = extram_readQPI(addr+1);
	// DEBUG_PRINT("Do we exit quad mode?\n");
	// extram_exitQuadMode();
	// DEBUG_PRINT("Sure do! Can we read?\n");
	read[0] = extram_readSPI(addr);
	// DEBUG_PRINT("Maybe...\n");
	read[1] = extram_readSPI(addr+1);
	// DEBUG_PRINT("Hell yeah!\n");

	DEBUG_PRINT(" SENT | READ | VALUE (0x%X) \n", testByte);
	DEBUG_PRINT("  SPI |  SPI |  0x%X\n", read[0]);
	DEBUG_PRINT("  SPI |  QPI |  0x%X\n", read[2]);
	DEBUG_PRINT("  QPI |  SPI |  0x%X\n", read[1]);
	DEBUG_PRINT("  QPI |  QPI |  0x%X\n", read[3]);
}
extern void suite_MemoryBuffer()
{
	DEBUG_PRINT("Finished init for memory, starting SPI test...\n");
	static unsigned char str[] =  "sphinx of black quartz judge my vow SPHINX OF BLACK QUARTZ JUDGE MY VOW 012345789 !\" #$%&/()=?'@§{[]}+*-_.:,;~^<> \017sphinx of black quartz judge my vow SPHINX OF BLACK QUARTZ JUDGE MY VOW 012345789 !\" #$%&/()=?'@§{[]}+*-_.:,;~^<>\016\0";


	char *str_recovered = calloc(strlen(str), sizeof(unsigned char));


	extram_writeSPIBuffer(0, (uint8_t*)str, strlen(str));
	extram_readSPIBuffer((uint8_t*)str_recovered, 0, strlen(str));
	DEBUG_PRINT("Original message:\n\n::\n%s\n::\n\nRecovered string from spi ram:\n\n::\n%s\n::\n\n", str, str_recovered);
	/*
	extram_enterQuadMode();
	extram_writeQSPIBuffer(0, (uint8_t*)str, strlen(str));
	extram_readQSPIBuffer((uint8_t*)str_recovered, 0, strlen(str));
	extram_exitQuadMode();

	DEBUG_PRINT("Original message:\n\n::\n%s\n::\n\nRecovered string from qspi ram:\n\n::\n%s\n::\n\n", str, str_recovered);
	*/
	free(str_recovered);
}
