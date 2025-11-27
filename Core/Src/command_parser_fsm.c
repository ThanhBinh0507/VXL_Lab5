#include "lab5_fsm.h"

void command_parser_fsm() {
    if (index_buffer > 0) {
        buffer[index_buffer] = '\0';

        if (strstr((char*)buffer, "!RST#") != NULL) {
            command_flag = CMD_RST;
            index_buffer = 0;
            memset(buffer, 0, MAX_BUFFER_SIZE);
        }
        else if (strstr((char*)buffer, "!OK#") != NULL) {
            command_flag = CMD_OK;
            // Reset buffer
            index_buffer = 0;
            memset(buffer, 0, MAX_BUFFER_SIZE);
        }
    }
}
