/*
 * mcp25625.h
 *
 * Created: 29.01.2026
 * Author: TK
 */ 

#ifndef MCP25625_H_
#define MCP25625_H_

#include "mcp25625_conf.h"
#include "hw_conf.h"

void CS_low();
void CS_high();

void MCP25625_init(const enum MCP25625_BAUD baudRate);

void MCP25625_reset();

void MCP25625_writeReg(uint8_t address, uint8_t value);

uint8_t MCP25625_readReg(uint8_t address);

void MCP25625_readRegs(uint8_t address, uint8_t rx_buf[], uint8_t len);

uint8_t MCP25625_setBitTimingCustom(uint8_t cnf1_a, uint8_t cnf2_a, uint8_t cnf3_a);

void MCP25625_bitModify(uint8_t address, uint8_t mask, uint8_t value);

uint8_t MCP25625_setBitTiming(const enum MCP25625_BAUD baudRate);

uint8_t MCP25625_getMode();

void MCP25625_setMode(const enum MCP25625_MODE mode);

void MCP25625_sendTestMessage();

void MCP25625_sendMessage();

enum RECEIVE_STATUS MCP25625_receiveMessageStatus();

uint8_t MCP25625_readStatus();

void MCP25625_getMessage(struct CAN_frame *message);

void MCP25625_sendMessage(struct CAN_frame message);

void MCP25625_setFilter(enum FILTER_ID filter, uint32_t filter_value, uint8_t extended);

void MCP25625_setMask(enum MASK_ID mask, uint32_t mask_value);

void MCP25625_enableInterrupt();

#endif