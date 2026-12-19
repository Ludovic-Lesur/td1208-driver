/*
 * td1208.c
 *
 *  Created on: 14 oct. 2024
 *      Author: Ludo
 */

#include "td1208.h"

#ifndef TD1208_DRIVER_DISABLE_FLAGS_FILE
#include "td1208_driver_flags.h"
#endif
#ifndef EMBEDDED_UTILS_DISABLE_FLAGS_FILE
#include "embedded_utils_flags.h"
#endif
#include "at_master.h"
#include "error.h"
#include "maths.h"
#include "types.h"

#ifndef TD1208_DRIVER_DISABLE

/*** TD1208 local macros ***/

#define TD1208_UART_BAUD_RATE       9600
#define TD1208_BUFFER_SIZE_BYTES    64
#define TD1208_REPLY_TIMEOUT_MS     10000
#if (EMBEDDED_UTILS_AT_MASTER_INSTANCES_NUMBER > 1)
#define AT_MASTER_INSTANCE          TD1208_DRIVER_AT_MASTER_INSTANCE
#endif

/*** TD1208 local functions ***/

/*******************************************************************/
static TD1208_status_t _TD1208_send_command(char_t* command, AT_MASTER_data_t* data) {
    // Local variables.
    TD1208_status_t status = TD1208_SUCCESS;
    AT_MASTER_status_t at_master_status = AT_MASTER_SUCCESS;
    AT_MASTER_command_t at_master_command;
    AT_MASTER_reply_status_t at_master_reply_status;
    uint8_t command_buffer[TD1208_BUFFER_SIZE_BYTES] = { 0x00 };
    uint8_t command_size = 0;
    // Fill command buffer.
    while (*command) {
        command_buffer[command_size] = (uint8_t) (*(command++));
        command_size++;
    }
    command_buffer[command_size++] = STRING_CHAR_CR;
    command_buffer[command_size++] = STRING_CHAR_NULL;
    // Build command.
    at_master_command.syntax = (char_t*) command_buffer;
    at_master_command.timeout_ms = TD1208_REPLY_TIMEOUT_MS;
    // Send command through UART.
    at_master_status = AT_MASTER_SEND_COMMAND(&at_master_command, data, 1, &at_master_reply_status);
    AT_MASTER_exit_error(TD1208_ERROR_BASE_AT_MASTER);
    // Check status.
    if (at_master_reply_status.error_received != 0) {
        status = TD1208_ERROR_REPLY_ERROR;
        goto errors;
    }
    if (at_master_reply_status.parser_error != 0) {
        status = TD1208_ERROR_REPLY_PARSING;
        goto errors;
    }
    if ((at_master_reply_status.reply_timeout != 0) || (at_master_reply_status.sequence_timeout != 0)) {
        status = TD1208_ERROR_REPLY_TIMEOUT;
        goto errors;
    }
errors:
    return status;
}

/*******************************************************************/
static TD1208_status_t _TD1208_send_command_wait_ok(char_t* command) {
    // Local variables.
    TD1208_status_t status = TD1208_SUCCESS;
    AT_MASTER_data_t at_master_data;
    // Build expected data.
    at_master_data.type = AT_MASTER_DATA_TYPE_OK;
    // Send command through UART.
    status = _TD1208_send_command(command, &at_master_data);
    if (status != TD1208_SUCCESS) goto errors;
errors:
    return status;
}

/*** TD1208 functions ***/

/*******************************************************************/
TD1208_status_t TD1208_init(void) {
    // Local variables.
    TD1208_status_t status = TD1208_SUCCESS;
    AT_MASTER_status_t at_master_status = AT_MASTER_SUCCESS;
    AT_MASTER_configuration_t at_master_config;
    // Configuration.
    at_master_config.terminal_instance = TD1208_DRIVER_TERMINAL_INSTANCE;
#ifndef EMBEDDED_UTILS_AT_MASTER_BAUD_RATE
    at_master_config.terminal_baud_rate = TD1208_UART_BAUD_RATE;
#endif
    // Init AT interface.
    at_master_status = AT_MASTER_INIT(&at_master_config);
    AT_MASTER_exit_error(TD1208_ERROR_BASE_AT_MASTER);
errors:
    return status;
}

/*******************************************************************/
TD1208_status_t TD1208_de_init(void) {
    // Local variables.
    TD1208_status_t status = TD1208_SUCCESS;
    AT_MASTER_status_t at_master_status = AT_MASTER_SUCCESS;
    // Release AT interface.
    at_master_status = AT_MASTER_DE_INIT();
    AT_MASTER_exit_error(TD1208_ERROR_BASE_AT_MASTER);
errors:
    return status;
}

/*******************************************************************/
TD1208_status_t TD1208_reset(void) {
    // Local variables.
    TD1208_status_t status = TD1208_SUCCESS;
    // Send command.
    status = _TD1208_send_command_wait_ok("ATZ");
    if (status != TD1208_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
TD1208_status_t TD1208_get_sigfox_ep_id(uint8_t* sigfox_ep_id) {
    // Local variables.
    TD1208_status_t status = TD1208_SUCCESS;
    AT_MASTER_data_t at_master_data;
    int32_t sigfox_ep_id_value = 0;
    // Check parameter.
    if (sigfox_ep_id == NULL) {
        status = TD1208_ERROR_NULL_PARAMETER;
        goto errors;
    }
    // Build expected data.
    at_master_data.type = AT_MASTER_DATA_TYPE_VALUE;
    at_master_data.format = STRING_FORMAT_HEXADECIMAL;
    at_master_data.value = &sigfox_ep_id_value;
    // Send command through UART.
    status = _TD1208_send_command("ATI7", &at_master_data);
    if (status != TD1208_SUCCESS) goto errors;
    // Convert value to byte array.
    sigfox_ep_id[0] = (uint8_t) ((((uint32_t) sigfox_ep_id_value) & 0xFF000000) >> 24);
    sigfox_ep_id[1] = (uint8_t) ((((uint32_t) sigfox_ep_id_value) & 0x00FF0000) >> 16);
    sigfox_ep_id[2] = (uint8_t) ((((uint32_t) sigfox_ep_id_value) & 0x0000FF00) >> 8);
    sigfox_ep_id[3] = (uint8_t) ((((uint32_t) sigfox_ep_id_value) & 0x000000FF) >> 0);
errors:
    return status;
}

/*******************************************************************/
TD1208_status_t TD1208_send_bit(uint8_t ul_bit) {
    // Local variables.
    TD1208_status_t status = TD1208_SUCCESS;
    char_t command[TD1208_BUFFER_SIZE_BYTES] = { 0x00 };
    // Build AT command.
    command[0] = 'A';
    command[1] = 'T';
    command[2] = '$';
    command[3] = 'S';
    command[4] = 'B';
    command[5] = '=';
    command[6] = ul_bit ? '1' : '0';
    command[7] = ',';
    command[8] = '2';
    command[9] = STRING_CHAR_NULL;
    // Send command through UART.
    status = _TD1208_send_command_wait_ok(command);
    if (status != TD1208_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
TD1208_status_t TD1208_send_frame(uint8_t* ul_payload, uint8_t ul_payload_size_bytes) {
    // Local variables.
    TD1208_status_t status = TD1208_SUCCESS;
    STRING_status_t string_status = STRING_SUCCESS;
    char_t command[TD1208_BUFFER_SIZE_BYTES] = { 0x00 };
    uint8_t idx = 0;
    // Check parameters.
    if (ul_payload == NULL) {
        status = TD1208_ERROR_NULL_PARAMETER;
        goto errors;
    }
    if (ul_payload_size_bytes > TD1208_SIGFOX_UL_PAYLOAD_SIZE_BYTES_MAX) {
        status = TD1208_ERROR_SIGFOX_UL_PAYLOAD_SIZE;
        goto errors;
    }
    // Header.
    command[idx++] = 'A';
    command[idx++] = 'T';
    command[idx++] = '$';
    command[idx++] = 'S';
    command[idx++] = 'F';
    command[idx++] = '=';
    // Data.
    string_status = STRING_byte_array_to_hexadecimal_string(ul_payload, ul_payload_size_bytes, 0, (char_t*) &(command[idx]));
    STRING_exit_error(TD1208_ERROR_BASE_STRING);
    // AT command end.
    idx += (uint8_t) (ul_payload_size_bytes * MATH_U8_SIZE_HEXADECIMAL_DIGITS);
    command[idx++] = STRING_CHAR_NULL;
    // Send command through UART.
    status = _TD1208_send_command_wait_ok(command);
    if (status != TD1208_SUCCESS) goto errors;
errors:
    return status;
}

#endif /* TD1208_DRIVER_DISABLE */
