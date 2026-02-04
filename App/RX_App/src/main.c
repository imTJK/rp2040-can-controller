#include <stdio.h>
#include "pico/stdlib.h"

#include "hw_conf.h"
#include "mcp25625.h"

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

    while (true) {
        uint8_t status = MCP25625_readStatus();

        if (status && (RX_BUFFER_0_FULL | RX_BUFFER_1_FULL)) {
            struct CAN_frame rx_msg;
            MCP25625_getMessage(&rx_msg);
            printf("RX: ID=0x%03X | DLC=%d | Data=0x", 
                rx_msg.id, rx_msg.dlc);
                
            for(int i = 0; i < rx_msg.dlc; i++){
                printf("%02X", rx_msg.data[i]);
            }
            printf("\n");
        }
        sleep_ms(10); // Don't hammer the SPI bus
    }
}
