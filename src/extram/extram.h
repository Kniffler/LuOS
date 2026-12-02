#ifndef __LUOS_EXTRAM__
#define __LUOS_EXTRAM__

#include <stdio.h>
#include <stdint.h>
#include <stdarg.h>
#include <hardware/pio.h>
#include <hardware/gpio.h>
#include "config.h"
#include "extram.pio.h"
#include "extram_cmds.h"

#define RAM_QUAD_PIO			pio0
#define RAM_QUAD_SM				0
#define RAM_SPI_PIO				pio1
#define RAM_SPI_SM				0

#define RAM_IO_BASE_GPIO	2
#define RAM_SI_GPIO			2
#define RAM_SO_GPIO			3
#define RAM_CS_GPIO			20
#define RAM_CLK_GPIO		21
#define RAM_CLK_FREQ		84000000 // 84Mhz

static void extram_initPIOs();

extern void extram_enterQuadMode();
extern void extram_exitQuadMode();

extern void extram_reset();
extern void extram_initAll();

extern void extram_writeSPI(uint32_t address, uint8_t source);
extern void extram_writeSPIBuffer(uint32_t address, uint8_t *source, size_t writeLength);
extern uint8_t extram_readSPI(uint32_t address);
extern void extram_readSPIBuffer(uint8_t *dest, uint32_t address, size_t readLength);


extern void extram_writeQSPI(uint32_t address, uint8_t source);
extern void extram_writeQSPIBuffer(uint32_t address, uint8_t *source, size_t writeLength);
extern uint8_t extram_readQSPI(uint32_t address);
extern void extram_readQSPIBuffer(uint8_t *dest, uint32_t address, size_t readLength);




#endif //__LUOS_EXTRAM__
