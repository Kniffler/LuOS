#include "extram.h"
#include <hardware/gpio.h>
#include <pico/time.h>

static void extram_initFirstPIO()
{
	uint offset0 = pio_add_program(RX_PIO, &extram_tx);
	uint offset1 = pio_add_program(RX_PIO, &extram_rx);
	uint offset2 = pio_add_program(RX_PIO, &extram_qtx);
	uint offset3 = pio_add_program(RX_PIO, &extram_qrx);
	extram_tx_init(RX_PIO, SM_TX, offset0, RAM_CLK_FREQ, RAM_SI_GPIO, RAM_CLK_GPIO);
	extram_rx_init(RX_PIO, SM_RX, offset1, RAM_CLK_FREQ, RAM_SO_GPIO, RAM_CLK_GPIO);
	extram_qtx_init(RX_PIO, SM_QTX, offset2, RAM_CLK_FREQ, RAM_IO_BASE_GPIO, RAM_CLK_GPIO);
	extram_qrx_init(RX_PIO, SM_QRX, offset3, RAM_CLK_FREQ, RAM_IO_BASE_GPIO, RAM_CLK_GPIO);
}
static void extram_initSecondPIO()
{
	uint offset = pio_add_program(SECOND_PIO, &extram_x_delay);
	extram_x_delay_init(SECOND_PIO, SM_DELAYER, offset, RAM_CLK_GPIO);
}

static void extram_enterQuadMode()
{
	gpio_put(RAM_CS_GPIO, 0);
	extram_tx_send_byte(RX_PIO, SM_TX, RAM_ENTER_QUAD);
	sleep_ms(10);
	gpio_put(RAM_CS_GPIO, 1);

}
static void extram_exitQuadMode()
{
	gpio_put(RAM_CS_GPIO, 0);
	extram_qtx_send_byte(RX_PIO, SM_QTX, RAM_EXIT_QUAD);
	sleep_ms(10);
	gpio_put(RAM_CS_GPIO, 1);
}

extern void extram_initAll()
{
	gpio_init(RAM_CS_GPIO);
	gpio_put(RAM_CS_GPIO, 1);
	extram_initFirstPIO();
	extram_initSecondPIO();
	extram_reset();
}

extern void extram_reset()
{
	gpio_put(RAM_CS_GPIO, 0);
	extram_tx_send_byte(RX_PIO, SM_TX, RAM_RESET_EN);
	gpio_put(RAM_CS_GPIO, 1);
	sleep_us(10);
	gpio_put(RAM_CS_GPIO, 0);
	extram_tx_send_byte(RX_PIO, SM_TX, RAM_RESET);
	sleep_ms(10);
	gpio_put(RAM_CS_GPIO, 1);
}


extern void extram_writeSPI(uint32_t address, uint8_t source)
{
	gpio_put(RAM_CS_GPIO, 0);
	extram_tx_send_byte(RX_PIO, SM_TX, RAM_WRITE);
	extram_tx_send_byte(RX_PIO, SM_TX, (address>>16)&0xFF);
	extram_tx_send_byte(RX_PIO, SM_TX, (address>>8)&0xFF);
	extram_tx_send_byte(RX_PIO, SM_TX, address&0xFF);
	extram_tx_send_byte(RX_PIO, SM_TX, source);
	sleep_ms(10);
	gpio_put(RAM_CS_GPIO, 1);
}
extern void extram_writeSPIBuffer(uint32_t address, uint8_t *source, size_t writeLength)
{
	for(size_t i = 0; i < writeLength; i++) { extram_writeSPI(address+i, source[i]); }
}
extern uint8_t extram_readSPI(uint32_t address)
{
	gpio_put(RAM_CS_GPIO, 0);


	uint8_t result = extram_rx_get_byte(RX_PIO, SM_RX, address);
	gpio_put(RAM_CS_GPIO, 1);
}

extern void extram_writeQSPI(uint32_t address, uint8_t source);
extern void extram_writeQSPIBuffer(uint32_t address, uint8_t *source, size_t writeLength);
extern uint8_t extram_readQSPI(uint32_t address);

