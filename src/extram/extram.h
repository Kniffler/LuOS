#ifndef __LUOS_EXTRAM__
#define __LUOS_EXTRAM__

#include <stdio.h>
#include <stdint.h>
#include <stdarg.h>
#include <hardware/pio.h>
#include <hardware/gpio.h>
#include "config.h"
#include "extram.pio.h"

// Commands
#define RAM_READ			0x03
#define RAM_FAST_READ		0x0B
#define RAM_QUAD_FAST_READ	0xEB
#define RAM_WRITE			0x02
#define RAM_QUAD_WRITE		0x38
#define RAM_ENTER_QUAD		0x35
#define RAM_EXIT_QUAD		0xF5
#define RAM_RESET_EN		0x66
#define RAM_RESET			0x99
#define RAM_SET_BUST_LEN	0xC0
#define RAM_READ_ID			0x9F

#define TRX_PIO				pio0
#define SM_TX				0
#define SM_RX				1
#define SM_QTX				2
#define SM_QRX				3
#define SECOND_PIO			pio1
#define SM_DELAYER			0

#define RAM_IO_BASE_GPIO	2
#define RAM_SI_GPIO			2
#define RAM_SO_GPIO			3
#define RAM_CS_GPIO			20
#define RAM_CLK_GPIO		21
#define RAM_CLK_FREQ		84000000 // 84Mhz

static void extram_initFirstPIO();
static void extram_initSecondPIO();

static void extram_enterQuadMode();
static void extram_exitQuadMode();

extern void extram_initAll();

extern void extram_reset();

extern void extram_writeSPI(uint32_t address, uint8_t source);
extern void extram_writeSPIBuffer(uint32_t address, uint8_t *source, size_t writeLength);
extern uint8_t extram_readSPI(uint32_t address);

extern void extram_writeQSPI(uint32_t address, uint8_t source);
extern void extram_writeQSPIBuffer(uint32_t address, uint8_t *source, size_t writeLength);
extern uint8_t extram_readQSPI(uint32_t address);


#endif //__LUOS_EXTRAM__
