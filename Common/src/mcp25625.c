/*
 * mcp25625.c
 *
 * Created: 29.01.2026
 * Author: TK
*/

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "hardware/spi.h"
#include "hardware/gpio.h"

#include "dma_conf.h"
#include "mcp25625.h"
#include "pico/stdlib.h"


static uint8_t rx_buf[MCP25625_BUFFER_SIZE];
static uint8_t tx_buf[MCP25625_BUFFER_SIZE];

#ifdef USE_DMA
int dma_rx_ch;
dma_channel_config_t dma_rx_conf;

int dma_tx_ch;
dma_channel_config_t dma_tx_conf;

void MCP25625_config_channels(uint32_t txrx_len) {
	// Force the DMA internal pointers back to the start of your global buffers
    dma_channel_set_read_addr(dma_tx_ch, tx_buf, false);
    dma_channel_set_write_addr(dma_tx_ch, &spi_get_hw(CAN_SPI_PORT)->dr, false);
    dma_channel_set_trans_count(dma_tx_ch, txrx_len, false);

    dma_channel_set_read_addr(dma_rx_ch, &spi_get_hw(CAN_SPI_PORT)->dr, false);
    dma_channel_set_write_addr(dma_rx_ch, rx_buf, false);
    dma_channel_set_trans_count(dma_rx_ch, txrx_len, false);
}

void MCP25625_dma_init() {
	// Claim unused DMA Cha	nnels | If none available: panic
	dma_rx_ch = dma_claim_unused_channel(true);
	dma_tx_ch = dma_claim_unused_channel(true);
	
	// Reads from SPI-FIFO while writing to incrementing address
	dma_rx_conf = dma_channel_get_default_config(dma_rx_ch);
    channel_config_set_transfer_data_size(&dma_rx_conf, DMA_DATASIZE);
	channel_config_set_dreq(&dma_rx_conf, spi_get_dreq(CAN_SPI_PORT, false));
    channel_config_set_read_increment(&dma_rx_conf, false);
    channel_config_set_write_increment(&dma_rx_conf, true);

	// Writes to SPI-FIFO while reading from incrementing address
	dma_tx_conf = dma_channel_get_default_config(dma_tx_ch);
    channel_config_set_transfer_data_size(&dma_tx_conf, DMA_DATASIZE);
	channel_config_set_dreq(&dma_tx_conf, spi_get_dreq(CAN_SPI_PORT, true));
	channel_config_set_read_increment(&dma_tx_conf, true);
    channel_config_set_write_increment(&dma_tx_conf, false);

	// Apply the configs to the hardware channels (without this, DMA runs on garbage defaults)
	dma_channel_set_config(dma_rx_ch, &dma_rx_conf, false);
	dma_channel_set_config(dma_tx_ch, &dma_tx_conf, false);
	
	// Base config
	MCP25625_config_channels(1);
}
#endif

void MCP25625_write(uint32_t len) {
	#ifdef USE_DMA
	// Configure channels
	MCP25625_config_channels(len);

	CS_low();

	// Start channels simultaneously to avoid race-conditions
	dma_start_channel_mask((1u << dma_tx_ch) | (1u << dma_rx_ch));

	// Just for testing, non-blocking later on
	dma_channel_wait_for_finish_blocking(dma_rx_ch); 

	CS_high();
	#else
	CS_low();
	
	spi_write_blocking(CAN_SPI_PORT, tx_buf, len);	
	
	CS_high();
	#endif
}


void MCP25625_read(uint32_t len) {
	#ifdef USE_DMA
	// Fill dma_tx_buf with dummy data to use for clock cycles
	memset(tx_buf, 0x00, len);

	// Configure channels
	MCP25625_config_channels(len);

	CS_low();

	// Start channels simultaneously to avoid race-conditions
	dma_start_channel_mask((1u << dma_tx_ch) | (1u << dma_rx_ch));

	// Just for testing, non-blocking later on
	dma_channel_wait_for_finish_blocking(dma_rx_ch); 

	CS_high();
	#else
	CS_low();
	
	spi_read_blocking(CAN_SPI_PORT, 0x00, rx_buf, len);	
	
	CS_high();
	#endif
}


void MCP25625_write_while_read(uint32_t len) {
	#ifdef USE_DMA
	// Configure channels
	MCP25625_config_channels(len);

	CS_low();

	// Start channels simultaneously to avoid race-conditions
	dma_start_channel_mask((1u << dma_tx_ch) | (1u << dma_rx_ch));

	// Just for testing, non-blocking later on
	dma_channel_wait_for_finish_blocking(dma_rx_ch); 
    
	CS_high();
	#else
	CS_low();
	
	spi_write_read_blocking(CAN_SPI_PORT, tx_buf, rx_buf, len);
	
	CS_high();
	#endif
}

void MCP25625_reset() {
	tx_buf[0] = RESET_INSTRUCTION;
	MCP25625_write(1);
	sleep_ms(20);
}

void MCP25625_writeReg(uint8_t address, uint8_t value) {
	// Form the tx header
    tx_buf[0] = WRITE_INSTRUCTION;
    tx_buf[1] = address;
    tx_buf[2] = value;

	MCP25625_write(3);
}


uint8_t MCP25625_readReg(uint8_t address) {
    tx_buf[0] = READ_INSTRUCTION;
	tx_buf[1] = address;
	tx_buf[2] = 0x00; // added dummy byte for clock cycles

	MCP25625_write_while_read(3);

	return rx_buf[2];
}

void MCP25625_readRegs(uint8_t address, uint8_t* rx_buf_ptr, uint8_t len) {
	tx_buf[0] = READ_INSTRUCTION;
	tx_buf[1] = address;
	memset(&tx_buf[2], 0x00, len); // Fill rest with dummy bytes

	MCP25625_write_while_read(len + 2);

	// Copy just the data bytes (skip instruction and address response)
    memcpy(rx_buf_ptr, &rx_buf[2], len);
}

void MCP25625_bitModify(uint8_t address, uint8_t mask, uint8_t value) {
    tx_buf[0] = BIT_MODIFY_INSTRUCTION;
    tx_buf[1] = address;
    tx_buf[2] = mask;
    tx_buf[3] = value;

	MCP25625_write(4);
}

uint8_t MCP25625_readStatus() {
	tx_buf[0] = READ_STATUS_INSTRUCTION;
	tx_buf[1] = 0x00; // Dummy byte
	
	MCP25625_write_while_read(2);

	return rx_buf[1];
}

void MCP25625_init(const enum MCP25625_BAUD baudRate) {
	#ifdef USE_DMA
	MCP25625_dma_init();
	#endif

	MCP25625_reset();
	MCP25625_setMode(CONFIGURATION_MODE);
    sleep_ms(50);

	MCP25625_setBitTiming(baudRate);
	MCP25625_bitModify(RXB0CTRL, (1<<BUKT), 0xFF); //enable rollover
	MCP25625_setMask(MASK0, 0x00000000);
	MCP25625_setMask(MASK1, 0x00000000);
	MCP25625_setFilter(FILTER0, 0x00000000, 0);
	MCP25625_setFilter(FILTER1, 0x00000000, 0);
	MCP25625_setFilter(FILTER2, 0x00000000, 0);
	MCP25625_setFilter(FILTER3, 0x00000000, 0);
	MCP25625_setFilter(FILTER4, 0x00000000, 0);
	MCP25625_setFilter(FILTER5, 0x00000000, 0);
	MCP25625_setMode(NORMAL_MODE);
}

uint8_t MCP25625_setBitTimingCustom(uint8_t cnf1_a, uint8_t cnf2_a, uint8_t cnf3_a) {
	if(MCP25625_getMode() == CONFIGURATION_MODE){
		MCP25625_writeReg(CNF1, cnf1_a);
		MCP25625_writeReg(CNF2, cnf2_a);
		MCP25625_writeReg(CNF3, cnf3_a);
		return 1;
	}
	return 0;
}

uint8_t MCP25625_setBitTiming(const enum MCP25625_BAUD baudRate) {
	switch(baudRate) {
		case MCP25625_1000KBPS:
			return MCP25625_setBitTimingCustom(0x00, 0xd0, 0x82);
		break;
				
		case MCP25625_500KBPS:
			return MCP25625_setBitTimingCustom(0x01, 0xd0, 0x82);
		break;
			
		case MCP25625_250KBPS:
			return MCP25625_setBitTimingCustom(0x03, 0xd0, 0x82);
		break;
			
		case MCP25625_125KBPS:
			return MCP25625_setBitTimingCustom(0x07, 0xd0, 0x82);
		break;
			
		case MCP25625_100KBPS:
			return MCP25625_setBitTimingCustom(0x09, 0xd0, 0x82);
		break;
				
		case MCP25625_50KBPS:
			return MCP25625_setBitTimingCustom(0x11, 0xd0, 0x82);
		break;
		
		default:
			return 0;
		break;
	}
}


uint8_t MCP25625_getMode() {
	uint8_t status = (MCP25625_readReg(CANSTAT) >> 5);
	return status;
}

void MCP25625_setMode(const enum MCP25625_MODE mode) {
	MCP25625_bitModify(CANCTRL, 0xE0, (uint8_t) (mode << 5));

	uint32_t timeout = 50; // 50ms safety hatch
    while(MCP25625_getMode() != (uint8_t) mode && timeout > 0) {
        sleep_ms(1);
        timeout--;
    }

    if (timeout == 0) {
        printf("CRITICAL ERROR: MCP25625 Mode Timeout (Requested: %d)\n", mode);
        // This prevents the infinite loop that kills your COM port
    }
}

void MCP25625_sendMessage(struct CAN_frame message) {
	// Get status byte: bits 2, 4, and 6 represent TXB0, TXB1, and TXB2 busy (TXREQ) flags
    uint8_t status = MCP25625_readStatus();
    
    uint8_t buffer_idx;
    uint8_t rts_instruction;

    // Check for the first available buffer (TXREQ bit == 0)
    if (!(status & (1 << 2))) {      // TXB0 is free
        tx_buf[0] = LOAD_TX_BUF_INSTRUCTION(0, 0, 0);
        rts_instruction = RTS_TXB0;
    } 
    else if (!(status & (1 << 4))) { // TXB1 is free
       tx_buf[0] = LOAD_TX_BUF_INSTRUCTION(0, 1, 0);
        rts_instruction = RTS_TXB1;
    } 
    else if (!(status & (1 << 6))) { // TXB2 is free
        tx_buf[0] = LOAD_TX_BUF_INSTRUCTION(1, 0, 0); 
        rts_instruction = RTS_TXB2;
    } 
    else {
        // All buffers busy - TX queue full
        return; 
    }

	// Header setup
    tx_buf[1] = message.id >> 3;
    tx_buf[2] = message.id << 5;

	// Differentiate between extended and Standard Frames
	if(message.CAN_standard == 1) {
		tx_buf[2] |= (1 << 3) | (message.eid >> 16); // EXIDE & EID17:16
		tx_buf[3] = message.eid >> 8; 				 // EID15:8
    	tx_buf[4] = message.eid; 	  			     // EID7:0
	}
	else{
		tx_buf[2] &= ~0x0B; 						 // EXIDE & EID17:16
		tx_buf[3] = 0x00;			 				 // EID15:8
    	tx_buf[4] = 0x00; 	  			     		 // EID7:0
	}
	tx_buf[5] =  message.dlc | (message.rtr << 6);

	// Copy over data
	memcpy(&tx_buf[6], message.data, message.dlc);
	MCP25625_write(6 + message.dlc);

	// Trigger transmission for the specific buffer
    tx_buf[0] = rts_instruction;
    MCP25625_write(1);
}

void MCP25625_getMessage(struct CAN_frame *message) {
	uint8_t status = MCP25625_readStatus();
	uint8_t int_flag; // register-to-read

	if(status & (1 << RX0IF)) {
		tx_buf[0] = READ_RX_BUF_INSTRUCTION(0, 0);
		int_flag = RX0IF;
	}
	else if (status & (1 << RX1IF)) {
		tx_buf[0] = READ_RX_BUF_INSTRUCTION(1, 0);
		int_flag = RX1IF;
	}
	else { 
		return; // Failssafe
	}

	// Read 14 Bytes, the first is garbage
	// The next 5 are RXBxSIDH, RXBxSIDL, RXBxEID8, RXBxEID0, RXBxDLC
	// Followed by up to 8 bytes of data 
	MCP25625_write_while_read(14);

	// Extract the data fields
	message->id = (0x0000 | (rx_buf[1] << 3) | (rx_buf[2] >> 5));
	message->rtr = (rx_buf[2] & (1 << 4));
	message->dlc = (rx_buf[5] & 0x0F);
	
	// Copy over the message data
	for(int i = 0; i < message->dlc; i++){
		message->data[i] = rx_buf[i+6];
	}

	// Check if the frame is extended or not
	if(rx_buf[2] & (1 << 3)) {
		message->CAN_standard = 1;

		// Extract the data fields 
		message->eid = (0x000000 | ((rx_buf[2] & 0x03) << 16) | (rx_buf[3] << 8) | (rx_buf[4]));
		message->rtr = rx_buf[5] & (1 << 6); // Overwrite if extended (Different bit for E-Frames)
	}

	// Clear interrupt
	MCP25625_bitModify(CANINTF, (1 << int_flag), 0x00);
}

void MCP25625_setFilter(enum FILTER_ID filter, uint32_t filter_value, uint8_t extended) {
	uint8_t reg_base;
	
	if (MCP25625_getMode() != CONFIGURATION_MODE) {
		MCP25625_setMode(CONFIGURATION_MODE);
	}

	switch(filter) {
		case FILTER0:
		reg_base = 0x00;
		break;
		case FILTER1:
		reg_base = 0x04;
		break;
		case FILTER2:
		reg_base = 0x08;
		break;
		case FILTER3:
		reg_base = 0x10;
		break;
		case FILTER4:
		reg_base = 0x14;
		break;
		case FILTER5:
		reg_base = 0x18;
		break;
		default:
		reg_base = 0x00;
		break;
	}

	// RXBxSIDH
	MCP25625_writeReg(reg_base, (uint8_t)(filter_value >> 3));

	// RXBxSIDL
	if (extended) {
		MCP25625_writeReg(reg_base+1, (uint8_t)((filter_value << 5) | (filter_value >> 27) | (1<<EXIDE)));
	}
	else {
		MCP25625_writeReg(reg_base+1, (uint8_t)((filter_value << 5) | (filter_value >> 27)));
	}

	// RXBxEID8 & RXBxEID0
	MCP25625_writeReg(reg_base+2, (uint8_t)((filter_value) >> 19));
	MCP25625_writeReg(reg_base+3, (uint8_t)((filter_value) >> 11));
}

void MCP25625_setMask(enum MASK_ID mask, uint32_t mask_value)
{
	if (MCP25625_getMode() != CONFIGURATION_MODE) {
		MCP25625_setMode(CONFIGURATION_MODE);
	}
	if(mask == MASK0) {
		MCP25625_writeReg(RXM0SIDH, (uint8_t)(mask_value >> 3));
		MCP25625_writeReg(RXM0SIDL, (uint8_t)((mask_value << 5) | (mask_value >> 27)));
		MCP25625_writeReg(RXM0EID8, (uint8_t)(mask_value >> 19));
		MCP25625_writeReg(RXM0EID0, (uint8_t)(mask_value >> 11));	
	}
	if(mask == MASK1) {
		MCP25625_writeReg(RXM1SIDH, (uint8_t)(mask_value >> 3));
		MCP25625_writeReg(RXM1SIDL, (uint8_t)((mask_value << 5) | (mask_value >> 27)));
		MCP25625_writeReg(RXM1EID8, (uint8_t)((mask_value) >> 19));
		MCP25625_writeReg(RXM1EID0, (uint8_t)((mask_value) >> 11));
	}
}

void MCP25625_enableInterrupt() {
	MCP25625_bitModify(CANINTE, 0x03, (1<<RX0IE) | (1<<RX1IE));
}

void CS_low() {
    gpio_put(CAN_CS, 0);
}

void CS_high() {
    gpio_put(CAN_CS, 1);
}
