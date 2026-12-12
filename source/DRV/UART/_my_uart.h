/*
 * _my_uart.h
 *
 *  Created on: Dec 23, 2021
 *      Author: JIM.TUNG
 */

#ifndef PERIPHERAL__MY_MAIN_UART_H_
#define PERIPHERAL__MY_MAIN_UART_H_

#define LISTEN  0
#define TRANS_  1

//#define USART1_RTS_(x)    GPIO_PinWrite(BOARD_INITPINS_MAINCHIP_UART2_RTS_GPIO, BOARD_INITPINS_MAINCHIP_UART2_RTS_PORT, BOARD_INITPINS_MAINCHIP_UART2_RTS_PIN, x)

#define ECHO_BUFFER_LENGTH 100 // [byte]

#define USART_READ_DATA_MAX_LENGTH 20 // [word]

#define UART_ERR_R_W_LENGTH     0x01
#define UART_ERR_DEV_ADD        0x02
#define UART_ERR_MODBUS_CHK_SUM 0x04
#define UART_ERR_FUNCTION_CODE  0x08
#define UART_ERR_READ_LENGTH    0x10
#define UART_ERR_NONE_WRITABLE  0x20
#define UART_ERR_DATA_ADDRESS   0x40
#define UART_ERR_WRITE_MEMO_FAIL    0x80
//-----------------------------------------//
#define FUNCTION_READ           0x03
#define FUNCTION_SINGLE_WRITE   0x06

#define RX_TIMEOUT_BYTE_TIME_200US  2U      // 115200
#define RX_TIMEOUT_BYTE_TIME_400US  4U      //  57600
#define RX_TIMEOUT_BYTE_TIME_600US  6U      //  38400
#define RX_TIMEOUT_BYTE_TIME_1200US 12U     //  19200
#define RX_TIMEOUT_BYTE_TIME_2200US 22U     //   9600
#define RX_TIMEOUT_BYTE_TIME_4200US 42U     //   4800

typedef enum _usart_myRX_status
{
    kUSART_myRxListening    = 0x00U,
    kUSART_myRxBusy         = 0x01U,
    kUSART_myRxDataProcess  = 0x02U,
    kUSART_myRxComplete     = 0x03U,
} usart_myRX_status_t ;

typedef struct
{
    uint8_t g_txBuffer[ECHO_BUFFER_LENGTH];
    uint8_t g_rxBuffer[ECHO_BUFFER_LENGTH];
    uint8_t g_dataBuffer[ECHO_BUFFER_LENGTH]; // for process

    bool rxBufferEmpty ;
    bool txBufferFull;
    bool txOnGoing ;

    uint16_t rxTimeOut_bytetime;
    uint16_t singleCharTimeOutcnt;
    uint16_t rxCount ;
    uint16_t rxByteSize;
    uint16_t uartErrCode;

    usart_myRX_status_t mystatus;
}_Usart_attribute_t;

extern _Usart_attribute_t _my_uart;//[2];

uint16_t uartNullCharTimeOutChecknProcess(USART_Type *base , _Usart_attribute_t  *uart__);
void _my_uart_init(void);

#endif /* PERIPHERAL__MY_MAIN_UART_H_ */
