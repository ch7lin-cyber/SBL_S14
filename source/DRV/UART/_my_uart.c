/*
 * _my_uart.c
 *
 *  Created on: Dec 23, 2021
 *      Author: JIM.TUNG
 */

#include "_my_sys_header.h"

#include "_my_main_header.h"
#include "_my_sbl_header.h"

_Usart_attribute_t _my_uart;

void my_uart_decode(_Usart_attribute_t *uart__, uint8_t c_rx)
{
    switch(uart__->mystatus)
    {
    case kUSART_myRxListening:
        if(c_rx == ':')
        {
            uart__->rxCount = 0;
            uart__->mystatus = kUSART_myRxBusy;
        }
        break;

    case kUSART_myRxBusy:
        uart__->g_rxBuffer[uart__->rxCount++] = c_rx;

        if( uart__->rxCount >= 4 &&
            uart__->g_rxBuffer[(uart__->rxCount)-1] == '\n' &&
            uart__->g_rxBuffer[(uart__->rxCount)-2] == '\r')
        {
            uart__->mystatus = kUSART_myRxDataProcess;
        }
        break;

    default:
        break;
    }
}

void my_uart_recv(_Usart_attribute_t *uart__, uint8_t *buf, uint32_t len)
{
    uint16_t i;

    for(i = 0; i < len; i++)
    {
        my_uart_decode(uart__, buf[i]);
    }
}

void FLEXCOMM1_IRQHandler(void)
{
    uint8_t c;

    if ((kUSART_RxFifoNotEmptyFlag | kUSART_RxError) & USART_GetStatusFlags(USART1))
    {
        c = USART_ReadByte(USART1);

#ifdef USB_SECOND_BOOTLOADER
        my_uart_recv(&_my_uart, &c, 1);
#else
        /* feed recv data into mcuboot */
        mcuboot_recv(&_my_mcuboot, &c, 1);
        my_master_data_Length = 0;
#endif
    }
}

#ifdef COMBINE_HL_BYTE
uint16_t combine_HLByte(uint8_t high_byte,uint8_t low_byte)
{
    uint16_t byte_temp=0;

    byte_temp = ((uint16_t)(high_byte))&0x00FF;
    byte_temp <<= 8;
    byte_temp |= (uint16_t)low_byte;

    return(byte_temp);
}
#endif

uint8_t lrc1b_generate( const uint8_t  *buf, uint16_t  len, uint16_t  init)
{
    uint16_t checksum = init;

    while( len )
    {
        --len;
        checksum += *( buf + len );
    }

    checksum = ( ~checksum ) + 1U;
    return((uint8_t)checksum);
}

uint16_t dataString_hex_To_ASCII( uint8_t  *buf, uint16_t  len )
{
    uint8_t   tmp;
    uint8_t  *dst = ( buf + ( len * 2U ) );
    uint8_t  *end = ( buf + len );
    uint16_t  length = len;

    while( len-- )
    {
        tmp = *--end;
        *--dst
        = ( ( ( tmp & 0x0FU ) > 9U )
              ? ( ( ( tmp & 0x0FU ) - 10U ) + ( uint8_t )'A' ):( ( tmp & 0x0FU ) + ( uint8_t )'0' ) );
        *--dst
        = ( ( ( tmp>>4U ) > 9U )
              ? ( ( ( tmp>>4U ) - 10U ) + ( uint8_t )'A' ):( ( tmp>>4U ) + ( uint8_t )'0' ) );
    }
    return ( uint16_t )( length * 2U );
}

uint16_t dataString_ascii_to_hex( uint8_t  *dst, uint8_t *src, uint16_t  len )
{
    uint8_t  tmp;
    uint16_t i = 0U;

    while( i < len )
    {
        tmp = *src;
        if( ( tmp <= 57U ) && ( tmp >= 48U ) )  //     0~9
        {
            *dst = tmp - 48U;
        }
        else
        {
            if( ( tmp >= 65U ) && ( tmp <= 70U ) )  //       A~F
            {
                *dst = tmp - 55U;
            }
            else                         //       Others
            {
                *dst = 0U;
            }
        }

        *dst <<= 4U;
        if( ( ++i ) == len )
        {
            break;
        }
        src++;

        tmp = *src;
        if( ( tmp <= 57U ) && ( tmp >= 48U ) )
        {
            *dst += tmp - 48U;
        }
        else
        {
            if( ( tmp >= 65U ) && ( tmp <= 70U ) )
            {
                *dst += tmp - 55U;
            }
            else
            {
                *dst += 0U;
            }
        }

        i++;
        src++;
        dst++;
    }

    return ( ( i + 1U ) / 2U );
}

uint16_t modBusCheck(uint8_t *srcData ,uint16_t data_len)
{
    uint16_t err_ =0x0000;
    uint16_t crcCheckSum=0;
    uint16_t crcCheckSumCmdIn=0;

    crcCheckSumCmdIn = (uint16_t)srcData[data_len-1];
    crcCheckSum = lrc1b_generate((srcData),(data_len-1), 0x00);

    if (crcCheckSumCmdIn !=crcCheckSum)
        err_ |= UART_ERR_MODBUS_CHK_SUM;

    return (err_);
}

uint8_t fucntion_process(uint8_t  *srcData ,uint16_t *length_ )
{
    uint16_t dataAddress_;
    uint16_t dataLength_;

    uint8_t err__=0x00;

    switch(srcData[1])
    {
    case FUNCTION_READ:
#ifdef COMBINE_HL_BYTE
        dataAddress_ = combine_HLByte(srcData[2],srcData[3]);
        dataLength_  = combine_HLByte(srcData[4],srcData[5]);
#else
        dataAddress_ = (((uint16_t)srcData[2]) << 8) + srcData[3];
        dataLength_ = (((uint16_t)srcData[4]) << 8) + srcData[5];
#endif

        if(dataAddress_ >= 0x07EC)
            dataAddress_ -= 0x07EC;

        for (uint16_t lcnt=0; lcnt < dataLength_ ; lcnt++)
        {
            // ram
            srcData[2*lcnt+3]= (uint8_t)((g_sblSystem_parameter[dataAddress_+lcnt]&0xFF00)>>8);
            srcData[2*lcnt+4]= (uint8_t)( g_sblSystem_parameter[dataAddress_+lcnt]&0x00FF);
        }
        srcData[2]=2 * ((uint8_t)dataLength_);
        (*length_) = 3 + 2 * dataLength_ ;
        break;

    case FUNCTION_SINGLE_WRITE:
#ifdef COMBINE_HL_BYTE
        dataAddress_   = combine_HLByte(srcData[2],srcData[3]);
#else
        dataAddress_ = (((uint16_t)srcData[2]) << 8) + srcData[3];
#endif

        if(dataAddress_ >= 0x07EC)
            dataAddress_ -= 0x07EC;

#ifdef COMBINE_HL_BYTE
        uint16_t data_ = combine_HLByte(srcData[4],srcData[5]);
#else
        uint16_t data_ = (((uint16_t)srcData[4]) << 8) + srcData[5];
#endif

        // check data limit
        if(data_> g_sblSystem_parameter_LimitTop[dataAddress_]   )
            data_ = g_sblSystem_parameter_LimitTop[dataAddress_];
        else if(data_ < g_sblSystem_parameter_LimitBottom[dataAddress_])
            data_ = g_sblSystem_parameter_LimitBottom[dataAddress_];

        // check data attribute
        if( (g_sblSystem_parameter_Attribute[dataAddress_]&kNone_Re_Writable)== kNone_Re_Writable)
        {
            err__|= UART_ERR_NONE_WRITABLE;
        }
        // write to ram
        else
        {
            g_sblSystem_parameter[dataAddress_] = data_ ;
        }

        (*length_) = 6 ;
        break;
    }

    return err__ ;
}

uint16_t uartNullCharTimeOutChecknProcess(USART_Type *base , _Usart_attribute_t  *uart__)
{
    uint8_t lrcCheckSumCnt = 0;

    --(uart__->singleCharTimeOutcnt);
    if(uart__->singleCharTimeOutcnt <= 0)
    {
        uart__->singleCharTimeOutcnt = uart__->rxTimeOut_bytetime;
        switch(uart__->mystatus)
        {
        case kUSART_myRxDataProcess:
            //--- ascii to hex --------
            (uart__->rxByteSize) = dataString_ascii_to_hex((uart__->g_dataBuffer) , uart__->g_rxBuffer , (uart__->rxCount)-2 );
                                                                                    // offset ':'              // cut '\r\n'

            // process data ,all check
            uart__->uartErrCode = 0x0000;

            //----- Size Check -----//
            if (uart__->rxByteSize != 7)    // include check sum
                uart__->uartErrCode |= UART_ERR_R_W_LENGTH;

            //----- Device Addr Check -----//
            if (uart__->g_dataBuffer[0] != 1)
                uart__->uartErrCode |= UART_ERR_DEV_ADD;

            uart__->uartErrCode |= modBusCheck(uart__->g_dataBuffer , uart__->rxByteSize);

            //----- UartFunctionCodeCheck -----//
            if (uart__->g_dataBuffer[1] != FUNCTION_READ &&
                uart__->g_dataBuffer[1] != FUNCTION_SINGLE_WRITE)
                uart__->uartErrCode |= UART_ERR_FUNCTION_CODE;

            //----- Command Addr Check -----//
#ifdef COMBINE_HL_BYTE
            if( combine_HLByte(uart__->g_dataBuffer[2],uart__->g_dataBuffer[3]) < 0x03EC ||
                combine_HLByte(uart__->g_dataBuffer[2],uart__->g_dataBuffer[3]) > 0x03FF)
#else
            if( ((((uint16_t)uart__->g_dataBuffer[2]) << 8) + uart__->g_dataBuffer[3]) < 0x07EC ||
                ((((uint16_t)uart__->g_dataBuffer[2]) << 8) + uart__->g_dataBuffer[3]) > 0x07FF)
#endif
                uart__->uartErrCode |= UART_ERR_DATA_ADDRESS;

            //----- DataReadLengthCheck -----//
            if(uart__->g_dataBuffer[1] == FUNCTION_READ)
            {
#ifdef COMBINE_HL_BYTE
                if (combine_HLByte(uart__->g_dataBuffer[4],uart__->g_dataBuffer[5]) > USART_READ_DATA_MAX_LENGTH)
#else
                if (((((uint16_t)uart__->g_dataBuffer[4]) << 8) + uart__->g_dataBuffer[5]) > USART_READ_DATA_MAX_LENGTH)
#endif
                    uart__->uartErrCode |= UART_ERR_READ_LENGTH;
            }

            //--function code process------------------------------------------------------//
            if(uart__->uartErrCode==0x0000)
            {
                uart__->uartErrCode |= fucntion_process(uart__->g_dataBuffer, &uart__->rxByteSize );
            }
            //-------------------------------------------------------------------------------//

            //-- error code process------------------------------------------------------//
            if(uart__->uartErrCode!=0x0000)
            {
                uart__->g_dataBuffer[2] = (uint8_t)uart__->uartErrCode;
                uart__->g_dataBuffer[1] |= 0x80;
                uart__->rxByteSize = 3;
            }
            //-------------------------------------------------------------------------------//

            // generate check sum
            lrcCheckSumCnt = lrc1b_generate(uart__->g_dataBuffer, uart__->rxByteSize, 0x00); // init=0xFE ,
            uart__->rxByteSize++;
            uart__->g_dataBuffer[uart__->rxByteSize-1] = lrcCheckSumCnt;// LRC;

            // place data and hex to ascii
            uart__->rxByteSize = dataString_hex_To_ASCII(uart__->g_dataBuffer, uart__->rxByteSize);
            //_NOP_ ;
            memcpy((uart__->g_txBuffer+1), uart__->g_dataBuffer, uart__->rxByteSize);
            //_NOP_ ;
            uart__->rxByteSize += 3;
            uart__->g_txBuffer[0]=':';
            uart__->g_txBuffer[uart__->rxByteSize-2]='\r';
            uart__->g_txBuffer[uart__->rxByteSize-1]='\n';

            // done ,then change status
            uart__->mystatus = kUSART_myRxComplete;
            break;

        case kUSART_myRxComplete:
            memset(uart__->g_rxBuffer, 0, ECHO_BUFFER_LENGTH);

            // reset rx
            uart__->rxBufferEmpty = false;

            // done, back to rx listening
            uart__->mystatus = kUSART_myRxListening;
            break;

        default:
            break;
        }
    }

    //If TX is idle and g_txBuffer is full, start to send data.
    if ((!uart__->txOnGoing) && uart__->txBufferFull)
    {
        //uart__->txOnGoing = true;
        //--------CTS control------------------------------//
//        USART1_RTS_(TRANS_);

        for(uint8_t i = 0; i < uart__->rxByteSize; i++)
        {
            DIMAGE_TRACE("%c", uart__->g_txBuffer[i]);
        }
        uart__->txBufferFull = false;
//        USART1_RTS_(LISTEN);
    }

    // If g_txBuffer is empty and g_rxBuffer is full, copy g_rxBuffer to g_txBuffer.
    if ((!uart__->rxBufferEmpty) && (!uart__->txBufferFull))
    {
        uart__->rxBufferEmpty = true;
        uart__->txBufferFull  = true;
    }

    return 0;
}

void putUart_TxnRx_init_space( _Usart_attribute_t  *uart__)
{
    uart__->rxTimeOut_bytetime     = RX_TIMEOUT_BYTE_TIME_600US;
    uart__->singleCharTimeOutcnt = uart__->rxTimeOut_bytetime;

    // initial value
    uart__->rxBufferEmpty = true;
    uart__->txOnGoing    = false;
    uart__->txBufferFull= false;
}

void _my_uart_init(void)
{
    _my_uart.mystatus = kUSART_myRxListening;
    putUart_TxnRx_init_space(&_my_uart);
}
