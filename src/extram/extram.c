#include "extram.h"
#include "extram.pio.h"
#include "src/include/debug.h"
#include <hardware/gpio.h>
#include <hardware/pio.h>
#include <pico/time.h>

static void extram_initPIOs()
{
	int offset0 = pio_add_program_at_offset(MANAGER_PIO, &extram_IdLikeToSpeakToYourManager_program, 0);
	extram_IdLikeToSpeakToYourManager_init(MANAGER_PIO, MANAGER_SM, offset0, RAM_CS_GPIO);

	int offset1 = pio_add_program(TRANS_PIO, &extram_rxSPI_program);
	extram_rxSPI_init(TRANS_PIO, TRANS_SM_RX_SPI, offset1, RAM_CLK_FREQ_LOW, RAM_SO_GPIO, RAM_CLK_GPIO);

	int offset2 = pio_add_program(TRANS_PIO, &extram_txSPI_program);
	extram_txSPI_init(TRANS_PIO, TRANS_SM_TX_SPI, offset2, RAM_CLK_FREQ_LOW, RAM_SI_GPIO, RAM_CLK_GPIO);

	int offset3 = pio_add_program(TRANS_PIO, &extram_rxQPI_program);
	extram_txSPI_init(TRANS_PIO, TRANS_SM_RX_QPI, offset3, RAM_CLK_FREQ_MAX, RAM_IO_BASE_GPIO, RAM_CLK_GPIO);

	int offset4 = pio_add_program(TRANS_PIO, &extram_txQPI_program);
	extram_txSPI_init(TRANS_PIO, TRANS_SM_TX_QPI, offset4, RAM_CLK_FREQ_MAX, RAM_IO_BASE_GPIO, RAM_CLK_GPIO);
	DEBUG_PRINT_ERR_UNDER_CONDITION(offset0<0, "Illegal manager offset!\n");
	DEBUG_PRINT_ERR_UNDER_CONDITION(offset1<0, "Illegal offset1!\n");
	DEBUG_PRINT_ERR_UNDER_CONDITION(offset2<0, "Illegal offset2!\n");
	DEBUG_PRINT_ERR_UNDER_CONDITION(offset3<0, "Illegal offset3!\n");
	DEBUG_PRINT_ERR_UNDER_CONDITION(offset4<0, "Illegal offset4!\n");
}

static void extram_changeTransmissionFrequency(float newFrequency)
{
	// Stall until no process is happening.
	for(uint8_t i = 0; i < 8; i++) { if(pio_interrupt_get(TRANS_PIO, i)) { i = 0; } }

	// Turn off only the managing SM since the others will be stalled until it activates the
	// respective IRQ flags
	pio_sm_set_enabled(MANAGER_PIO, MANAGER_SM, false);
	// Change to new timings
	float newClockDiv = 150000000.0/(newFrequency*2.0);
	pio_sm_set_clkdiv(TRANS_PIO, TRANS_SM_RX_SPI, newClockDiv);
	pio_sm_set_clkdiv(TRANS_PIO, TRANS_SM_TX_SPI, newClockDiv);
	pio_sm_set_clkdiv(TRANS_PIO, TRANS_SM_RX_QPI, newClockDiv);
	pio_sm_set_clkdiv(TRANS_PIO, TRANS_SM_TX_QPI, newClockDiv);

	pio_sm_set_enabled(MANAGER_PIO, MANAGER_SM, true);
}
static void extram_sendSerialCommand(uint8_t cmd)
{
	extram_IdLikeToSpeakToYourManager_EnforceCommand(MANAGER_PIO, MANAGER_SM, false, false, false, false);
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_SPI, CPB_SPI, cmd);
}
static void extram_sendQuadCommand(uint8_t cmd)
{
	extram_IdLikeToSpeakToYourManager_EnforceCommand(MANAGER_PIO, MANAGER_SM, true, false, false, false);
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_QPI, CPB_QPI, cmd);
}

extern void extram_enterQuadMode() { extram_sendSerialCommand(RAM_ENTER_QUAD); }
extern void extram_exitQuadMode() { extram_sendQuadCommand(RAM_EXIT_QUAD); }


extern void extram_reset()
{
	extram_sendSerialCommand(RAM_RESET_EN);
	extram_sendSerialCommand(RAM_RESET);
	sleep_ms(50);
}

extern void extram_initAll()
{
	gpio_init(RAM_CS_GPIO);
	gpio_put(RAM_CS_GPIO, 1);
	extram_initPIOs();
	extram_reset();
	// extram_sendSerialCommand(RAM_TOGGLE_WRAP);
	// extram_changeTransmissionFrequency(RAM_CLK_FREQ_MAX);
}



extern void extram_writeSPI(uint32_t address, uint8_t source)
{
	// DEBUG_PRINT("Enforcing\n");
	extram_IdLikeToSpeakToYourManager_EnforceCommand(MANAGER_PIO, MANAGER_SM, false, true, false, true);
	// DEBUG_PRINT("Sending command\n");
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_SPI, CPB_SPI, RAM_WRITE);
	// DEBUG_PRINT("Sending address\n");
	extram_tx_pushArgs(TRANS_PIO, TRANS_SM_TX_SPI, CPB_SPI, 3, (address>>16)&0xFF, (address>>8)&0xFF, (address>>0)&0xFF);
	// DEBUG_PRINT("Sending byte\n");
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_SPI, CPB_SPI, source);
}

extern void extram_writeSPIBuffer(uint32_t address, uint8_t *source, size_t writeLength)
{
	extram_IdLikeToSpeakToYourManager_EnforceCommand(MANAGER_PIO, MANAGER_SM, false, true, false, true);
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_SPI, CPB_SPI, RAM_WRITE);
	extram_tx_pushArgs(TRANS_PIO, TRANS_SM_TX_SPI, CPB_SPI, 3, (address>>16)&0xFF, (address>>8)&0xFF, (address>>0)&0xFF);
	extram_tx_pushBuffer(TRANS_PIO, TRANS_SM_TX_SPI, CPB_SPI, source, writeLength);
}

extern uint8_t extram_readSPI(uint32_t address)
{
	extram_IdLikeToSpeakToYourManager_EnforceCommand(MANAGER_PIO, MANAGER_SM, false, true, false, false);
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_SPI, CPB_SPI, RAM_FAST_READ);
	extram_tx_pushArgs(TRANS_PIO, TRANS_SM_TX_SPI, CPB_SPI, 3, (address>>16)&0xFF, (address>>8)&0xFF, (address>>0)&0xFF);
	return extram_rx_pullByte(TRANS_PIO, TRANS_SM_RX_SPI, CPB_SPI, 8);
}

extern void extram_readSPIBuffer(uint8_t *dest, uint32_t address, size_t readLength)
{
	extram_IdLikeToSpeakToYourManager_EnforceCommand(MANAGER_PIO, MANAGER_SM, false, true, false, false);
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_SPI, CPB_SPI, RAM_FAST_READ);
	extram_tx_pushArgs(TRANS_PIO, TRANS_SM_TX_SPI, CPB_SPI, 3, (address>>16)&0xFF, (address>>8)&0xFF, (address>>0)&0xFF);
	extram_rx_pullBuffer(TRANS_PIO, TRANS_SM_RX_SPI, CPB_SPI, 8, dest, readLength);
}



extern void extram_writeQPI(uint32_t address, uint8_t source)
{
	extram_IdLikeToSpeakToYourManager_EnforceCommand(MANAGER_PIO, MANAGER_SM, true, true, true, true);
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_QPI, CPB_QPI, RAM_QUAD_WRITE);
	extram_tx_pushArgs(TRANS_PIO, TRANS_SM_TX_QPI, CPB_QPI, 3, (address>>16)&0xFF, (address>>8)&0xFF, (address>>0)&0xFF);
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_QPI, CPB_QPI, source);
}

extern void extram_writeQPIBuffer(uint32_t address, uint8_t *source, size_t writeLength)
{
	extram_IdLikeToSpeakToYourManager_EnforceCommand(MANAGER_PIO, MANAGER_SM, true, true, true, true);
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_QPI, CPB_QPI, RAM_QUAD_WRITE);
	extram_tx_pushArgs(TRANS_PIO, TRANS_SM_TX_QPI, CPB_QPI, 3, (address>>16)&0xFF, (address>>8)&0xFF, (address>>0)&0xFF);
	extram_tx_pushBuffer(TRANS_PIO, TRANS_SM_TX_QPI, CPB_QPI, source, writeLength);
}

extern uint8_t extram_readQPI(uint32_t address)
{
	extram_IdLikeToSpeakToYourManager_EnforceCommand(MANAGER_PIO, MANAGER_SM, true, true, true, false);
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_QPI, CPB_QPI, RAM_QUAD_FAST_READ);
	extram_tx_pushArgs(TRANS_PIO, TRANS_SM_TX_QPI, CPB_QPI, 3, (address>>16)&0xFF, (address>>8)&0xFF, (address>>0)&0xFF);
	return extram_rx_pullByte(TRANS_PIO, TRANS_SM_RX_QPI, CPB_QPI, 6);
}

extern void extram_readQPIBuffer(uint8_t *dest, uint32_t address, size_t readLength)
{
	extram_IdLikeToSpeakToYourManager_EnforceCommand(MANAGER_PIO, MANAGER_SM, true, true, true, false);
	extram_tx_pushByte(TRANS_PIO, TRANS_SM_TX_QPI, CPB_QPI, RAM_QUAD_FAST_READ);
	extram_tx_pushArgs(TRANS_PIO, TRANS_SM_TX_QPI, CPB_QPI, 3, (address>>16)&0xFF, (address>>8)&0xFF, (address>>0)&0xFF);
	extram_rx_pullBuffer(TRANS_PIO, TRANS_SM_RX_QPI, CPB_QPI, 6, dest, readLength);
}
