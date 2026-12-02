#include "extram.h"
#include <hardware/gpio.h>
#include <pico/time.h>

static void extram_initPIOs()
{
	uint offset = pio_add_program(RAM_QUAD_PIO, &extram_qtc_program);
	uint offset2 = pio_add_program(RAM_SPI_PIO, &extram_stc_program);
	extram_qtc_init(RAM_QUAD_PIO, RAM_QUAD_SM, offset, RAM_CLK_FREQ, RAM_IO_BASE_GPIO, RAM_CS_GPIO);
	extram_stc_init(RAM_SPI_PIO, RAM_SPI_SM, offset2, RAM_CLK_FREQ, RAM_SI_GPIO, RAM_SO_GPIO, RAM_CS_GPIO);
}

extern void extram_enterQuadMode() { extram_stc_cmd(RAM_SPI_PIO, RAM_SPI_SM, RAM_ENTER_QUAD); }
extern void extram_exitQuadMode() { extram_qtc_cmd(RAM_QUAD_PIO, RAM_QUAD_SM, RAM_EXIT_QUAD); }


extern void extram_reset()
{
	extram_stc_cmd(RAM_SPI_PIO, RAM_SPI_SM, RAM_RESET_EN);
	extram_stc_cmd(RAM_SPI_PIO, RAM_SPI_SM, RAM_RESET);
}

extern void extram_initAll()
{
	extram_initPIOs();
	extram_reset();
}



extern void extram_writeSPI(uint32_t address, uint8_t source)
	{ extram_stc_write_data(RAM_SPI_PIO, RAM_SPI_SM, address, &source, 1); }

extern void extram_writeSPIBuffer(uint32_t address, uint8_t *source, size_t writeLength)
	{ extram_stc_write_data(RAM_SPI_PIO, RAM_SPI_SM, address, source, writeLength); }

extern uint8_t extram_readSPI(uint32_t address)
{
	uint8_t ret = 0;
	extram_stc_read_data(RAM_SPI_PIO, RAM_SPI_SM, address, &ret, 1);
	return ret;
}

extern void extram_readSPIBuffer(uint8_t *dest, uint32_t address, size_t readLength)
	{ extram_stc_read_data(RAM_SPI_PIO, RAM_SPI_SM, address, dest, readLength); }



extern void extram_writeQSPI(uint32_t address, uint8_t source)
	{ extram_qtc_write_data(RAM_QUAD_PIO, RAM_QUAD_SM, address, &source, 1); }

extern void extram_writeQSPIBuffer(uint32_t address, uint8_t *source, size_t writeLength)
	{ extram_qtc_write_data(RAM_QUAD_PIO, RAM_QUAD_SM, address, source, writeLength); }

extern uint8_t extram_readQSPI(uint32_t address)
{
	uint8_t ret = 0;
	extram_qtc_read_data(RAM_QUAD_PIO, RAM_QUAD_SM, address, &ret, 1);
	return ret;
}

extern void extram_readQSPIBuffer(uint8_t *dest, uint32_t address, size_t readLength)
	{ extram_qtc_read_data(RAM_QUAD_PIO, RAM_QUAD_SM, address, dest, readLength); }
