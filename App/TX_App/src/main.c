#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"

#include "hw_conf.h"
#include "mcp25625.h"

void can_irq_handler(uint gpio, uint32_t events) {
    // Check which interrupt occurred on the MCP25625
    uint8_t status = MCP25625_readStatus();

    if (status & 0x01) { // RXB0 has a message (Read Status bit 0 is RX0IF)
        // You can call your getMessage logic here or 
        // signal a background task to handle it.
    }
    
    if (status & 0x80) { // Error flag (Read Status bit 7 is CANINTF.ERRIF)
        // Handle bus errors here
        MCP25625_bitModify(CANINTF, (1 << ERRIF), 0x00);
    }
}

int main() {
    stdio_init_all();
    sleep_ms(10000);

    // SPI initialisation. This example will use SPI at 1MHz.
    uint baudrate = spi_init(CAN_SPI_PORT, 1000*1000);
    printf("BAUDRATE %d \n", baudrate);
    spi_set_format(CAN_SPI_PORT, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    gpio_set_function(CAN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(CAN_CS,   GPIO_FUNC_SIO);
    gpio_set_function(CAN_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(CAN_MOSI, GPIO_FUNC_SPI);

    // Chip select is active-low, so we'll initialise it to a driven-high state
    gpio_set_dir(CAN_CS, GPIO_OUT);
    gpio_put(CAN_CS, 1);

    // Load CAN default config
    MCP25625_init(MCP25625_500KBPS); 

    uint8_t counter = 0;
    uint8_t mode = 0x00;
    
    struct CAN_frame msg;
    msg.CAN_standard = 0;          // Standard-Frame
    msg.priority     = 0;          // Niedrigste Priorität
    msg.id           = 0x123;      // Beliebige ID
    msg.rtr          = 0;          // Kein RTR
    msg.dlc          = 8;          // 1 Datenbyte
    //memset(msg.data, 0, msg.dlc);

    while (true) {
        msg.data[0]      = counter++;  // Inkrementierender Wert
        MCP25625_sendMessage(msg);
        printf("TX: ID=0x%03X | Data[0]=0x%02X\n", msg.id, msg.data[0]);
        
        sleep_ms(1000);
    }
}
