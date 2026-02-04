#include "hardware/spi.h"
#include "hardware/dma.h"

/* MCP25625 (CANBus Transceiver) DEFINES */
// The MCP25625 uses the exposed SPI Port for Communication
#define CAN_SPI_PORT spi1
#define CAN_CS       19
#define CAN_SCK      14
#define CAN_MOSI     15
#define CAN_MISO     8
#define CAN_STANDBY  16
#define CAN_TX0_RTS  17
#define CAN_RX0_BF   23
#define CAN_INT      22
#define CAN_RESET    18

/* SPI Defines */
#define SPI_BAUDRATE 1000000 // 1 MHz
