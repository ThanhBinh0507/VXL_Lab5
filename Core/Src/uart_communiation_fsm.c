#include "lab5_fsm.h"

static uint32_t timer_start_value = 0;
static uint8_t timer_active = 0;

uint32_t ADC_value = 0;
char str_adc[20];

void uart_communication_fsm() {
    switch (uart_state) {
        case UART_STATE_IDLE:
            if (command_flag == CMD_RST) {
                command_flag = CMD_EMPTY;
                uart_state = UART_STATE_SEND;
            }
            break;

        case UART_STATE_SEND:
            ADC_value = HAL_ADC_GetValue(&hadc1);
            sprintf(str_adc, "!ADC=%lu#\r\n", ADC_value);

            HAL_UART_Transmit(&huart2, (uint8_t*)str_adc, strlen(str_adc), 1000);

            timer_start_value = HAL_GetTick();
            timer_active = 1;

            uart_state = UART_STATE_WAIT;
            break;

        case UART_STATE_WAIT:
            if (command_flag == CMD_OK) {
                command_flag = CMD_EMPTY;
                timer_active = 0;
                uart_state = UART_STATE_IDLE;
            }
            else if (timer_active && (HAL_GetTick() - timer_start_value >= 3000)) {
                sprintf(str_adc, "!ADC=%lu#\r\n", ADC_value);
                HAL_UART_Transmit(&huart2, (uint8_t*)str_adc, strlen(str_adc), 1000);

                timer_start_value = HAL_GetTick();
            }
            break;

        default:
            uart_state = UART_STATE_IDLE;
            break;
    }
}
