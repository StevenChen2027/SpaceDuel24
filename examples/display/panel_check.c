/* AI-assisted panel example. Replace production main in a separate target. */
#include "../../code/board/board.h"
#include "../../code/board/siqi_pins.h"
#include "../../code/drivers/siqi_spi.h"
#include "../../code/display/siqi_st7796.h"

volatile uint8_t panel_fault;

int main(void)
{
    board_clock_init();
    Siqi_PinsInit();
    Siqi_SPI_Init();
    Siqi_ST7796_Init();
    Siqi_ST7796_FillScreen(0xFFFFu);
    Siqi_ST7796_FillRect(136, 216, 48, 48, 0xF800u);
    panel_fault = Siqi_SPI_HasError();
    for (;;) { }
}
