/*
 * mcp25625_conf.h
 *
 * Created: 29.01.2026
 * Author: TK
*/

#ifndef MCP26525_CONF_H_
#define MCP26525_CONF_H_

#define MCP25625_BUFFER_SIZE 64 // Bytes

/* SPI INSTRUCTIONS */
#define RESET_INSTRUCTION       0xC0
#define READ_INSTRUCTION        0x03
#define WRITE_INSTRUCTION       0x02
#define READ_STATUS_INSTRUCTION 0xA0
#define RX_STATUS_INSTRUCTION   0xB0
#define BIT_MODIFY_INSTRUCTION  0x05

// Read RX Buffer with reduced overhead compared to READ_INSTRUCTION by placing the Address Pointer
// at one of four locations, as indicated by 'nm'
#define READ_RX_BUF_INSTRUCTION(n, m) \
    ( (0x12 << 3) | ((n & 1) << 2) | ((m & 1) << 1) )

// Write TX Buffer with reduced overhead compared to WRITE_INSTRUCTION by placing the Address Pointer
// at one of six locations, as indicated by 'abc'
#define LOAD_TX_BUF_INSTRUCTION(a, b, c) \
    ( (0x08 << 3) | ((a & 1) << 2) | ((b & 1) << 1) | (c & 1) )

// Begins message tranmission sequence for n transmit buffers (TXB2 | TXB1 | TXB0)
#define RTS_INSTRUCTION(n) \
    ((0x10 << 3) | (n))


/* REGISTERS */
#define CNF1 0x2A
#define CNF2 0x29
#define CNF3 0x28

#define CANSTAT 0xE
#define CANCTRL 0xf
#define TXB0CTRL 0x30
#define TXB1CTRL 0x40
#define TXB2CTRL 0x50

#define TXREQ 3
#define RTS_TXB0 0x81
#define RTS_TXB1 0x82
#define RTS_TXB2 0x84

// Interrupt enable register
#define CANINTE 0x2B
#define MERRE 0x7
#define WAKIE 0x6
#define ERRIE 0x5
#define TX2IE 0x4
#define TX1IE 0x3
#define TX0IE 0x2
#define RX1IE 0x1
#define RX0IE 0x0

// Interrupt flag register
#define CANINTF 0x2C
#define MERRF 0x7
#define WAKIF 0x6
#define ERRIF 0x5
#define TX2IF 0x4
#define TX1IF 0x3
#define TX0IF 0x2
#define RX1IF 0x1
#define RX0IF 0x0

// RX-Buffer register
#define RXB0CTRL 0x60
#define RXB1CTRL 0x70
#define RXB0SIDH 0x61
#define RXB1SIDH 0x71
#define RXB0SIDL 0x62
#define RXB1SIDL 0x72
#define RXB0EID8 0x63
#define RXB1EID8 0x73
#define RXB0EID0 0x64
#define RXB1EID0 0x74
#define RXB0DLC 0x65
#define RXB1DLC 0x75
#define RXB0D 0x66
#define RXB1D 0x76

#define RXF0SIDH 0x00
#define RXF1SIDH 0x04
#define RXF2SIDH 0x08
#define RXF3SIDH 0x10
#define RXF4SIDH 0x14
#define RXF5SIDH 0x18

#define RXF0SIDL 0x01
#define RXF1SIDL 0x05
#define RXF2SIDL 0x09
#define RXF3SIDL 0x11
#define RXF4SIDL 0x15
#define RXF5SIDL 0x19

#define RXF0EDI8 0x02
#define RXF1EDI8 0x06
#define RXF2EDI8 0x0A
#define RXF3EDI8 0x12
#define RXF4EDI8 0x16
#define RXF5EDI8 0x1A

#define RXF0EID0 0x03
#define RXF1EID0 0x07
#define RXF2EID0 0x0B
#define RXF3EID0 0x13
#define RXF4EID0 0x17
#define RXF5EID0 0x1B

#define RXM0SIDH 0x20
#define RXM1SIDH 0x24

#define RXM0SIDL 0x21
#define RXM1SIDL 0x25

#define RXM0EID8 0x22
#define RXM1EID8 0x26

#define RXM0EID0 0x23
#define RXM1EID0 0x27

#define BUKT 2
#define BUKT1 1
#define EXIDE 3

enum MCP25625_MODE {	
	NORMAL_MODE = 0x0,
	SLEEP_MODE = 0x1,
	LOOPBACK_MODE = 0x2,
	LISTEN_ONLY_MODE = 0x3,
	CONFIGURATION_MODE = 0x4
};

enum MCP25625_BAUD{
	MCP25625_1000KBPS,
	MCP25625_500KBPS,
	MCP25625_250KBPS,
	MCP25625_125KBPS,
	MCP25625_100KBPS,
	MCP25625_50KBPS
};

// Used for bit comparisons
enum MCP25625_STATUS {
	RX_BUFFER_0_FULL = 0x00,
	RX_BUFFER_1_FULL = 0x01,
	TX_BUFFER_0_EMPTY = 0x02,
	TX_BUFFER_1_EMPTY = 0x04,
	TX_BUFFER_2_EMPTY = 0x08,
	EFLG_TRIGGERED = 0x10,
	WAKE_UP = 0x20,
	MESSAGE_ERROR = 0x40
};

enum MESSAGE_PRIORITY{
	HIGH_PRIORITY = 0x3,
	HIGH_INTERMEDIATE_PRIORITY = 0x2,
	LOW_INTERMEDIATE_PRIORITY = 0x1,
	LOW_PRIORITY = 0
};

enum MASK_ID{
	MASK0,
	MASK1
};

enum FILTER_ID{
	FILTER0,
	FILTER1,
	FILTER2,
	FILTER3,
	FILTER4,
	FILTER5,
};

struct CAN_frame{
	uint8_t CAN_standard; // 0 for standard; 1 for extended can frames
	uint8_t priority;
	uint16_t id; // 11 Bits
	uint32_t eid; // 18 Bits, all 0 if CAN_standard == standard
	uint8_t rtr; // 0 for Data Frame; 1 for Remote Transmit Request
	uint8_t dlc;
	uint8_t data[8]; // 
};

#endif