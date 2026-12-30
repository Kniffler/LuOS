#ifndef __LUOS_EXTRAM__
#define __LUOS_EXTRAM__

#include <stdio.h>
#include <stdint.h>
#include <stdarg.h>
#include <hardware/pio.h>
#include <hardware/gpio.h>
#include "config.h"
#include "extram.pio.h"
// #include "extram_cmds.h"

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
#define RAM_TOGGLE_WRAP		0xC0
#define RAM_READ_ID			0x9F

#define MANAGER_PIO			pio0
#define MANAGER_SM			0
#define TRANS_PIO			pio1
#define TRANS_SM_RX_SPI		0
#define TRANS_SM_TX_SPI		1
#define TRANS_SM_RX_QPI		2
#define TRANS_SM_TX_QPI		3

// CPB = Cycles Per Byte
#define CPB_SPI				8
#define CPB_QPI				2

#define RAM_IO_BASE_GPIO	2
#define RAM_SI_GPIO			2
#define RAM_SO_GPIO			3
#define RAM_CS_GPIO			20
#define RAM_CLK_GPIO		21

#define RAM_CLK_FREQ_LOW	33000000.0 // 33Mhz for literally only that 0x03 read command
#define RAM_CLK_FREQ_MAX	75000000.0 // 75Mhz is unfortunately the maximum
#define RAM_CLK_FREQ_HIGH	133000000.0 // 133Mhz (max. is 75Mhz tho, without overclocking)

static void extram_initPIOs();

static void extram_changeTransmissionFrequency(float newFrequency);

static void extram_sendSerialCommand(uint8_t cmd);
static void extram_sendQuadCommand(uint8_t cmd);


extern void extram_enterQuadMode();
extern void extram_exitQuadMode();

extern void extram_reset();
extern void extram_initAll();

extern void extram_writeSPI(uint32_t address, uint8_t source);
extern void extram_writeSPIBuffer(uint32_t address, uint8_t *source, size_t writeLength);
extern uint8_t extram_readSPI(uint32_t address);
extern void extram_readSPIBuffer(uint8_t *dest, uint32_t address, size_t readLength);


extern void extram_writeQPI(uint32_t address, uint8_t source);
extern void extram_writeQPIBuffer(uint32_t address, uint8_t *source, size_t writeLength);
extern uint8_t extram_readQPI(uint32_t address);
extern void extram_readQPIBuffer(uint8_t *dest, uint32_t address, size_t readLength);




#endif //__LUOS_EXTRAM__
