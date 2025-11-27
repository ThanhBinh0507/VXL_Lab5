/*
 * lab5_fsm.h
 */

#ifndef INC_LAB5_FSM_H_
#define INC_LAB5_FSM_H_

#include "main.h"
#include <stdio.h>
#include <string.h>

/* --- DEFINES --- */
#define MAX_BUFFER_SIZE 30

#define CMD_EMPTY 0
#define CMD_RST   1
#define CMD_OK    2

#define UART_STATE_IDLE 0
#define UART_STATE_SEND 1
#define UART_STATE_WAIT 2

/* --- GLOBAL VARIABLES (EXTERN) --- */
extern uint8_t buffer_flag;
extern uint8_t command_flag;
extern uint8_t index_buffer;
extern uint8_t buffer[];
extern uint8_t uart_state;

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

/* --- FUNCTION PROTOTYPES --- */

void command_parser_fsm(void);
void uart_communication_fsm(void);

#endif /* INC_LAB5_FSM_H_ */
