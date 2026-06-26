    #ifndef __BOARD_CONFIG_H__
    #define __BOARD_CONFIG_H__

    #ifdef __cplusplus
    extern "C" {
    #endif

    /*!
     * Defines the time required for the TCXO to wakeup [ms].
     */
    #define BOARD_TCXO_WAKEUP_TIME 5

    /*!
     * Board MCU pins definitions
     */
    #define RADIO_RESET PC0

    #define RADIO_MOSI PA7
    #define RADIO_MISO PA6
    #define RADIO_SCLK PB3

    #define RADIO_NSS PA15

    #define RADIO_DIO_0 PB4
    #define RADIO_DIO_1 PB1
    #define RADIO_DIO_2 PB0
    #define RADIO_DIO_3 PC13
    #define RADIO_DIO_4 PA5
    #define RADIO_DIO_5 PA4

    #define RADIO_TCXO_POWER PA12

    #define RADIO_ANT_SWITCH_RX PA1
    #define RADIO_ANT_SWITCH_TX_BOOST PC1
    #define RADIO_ANT_SWITCH_TX_RFO PC2

    #define BTN_1 PB2

    #define OSC_LSE_IN PC14
    #define OSC_LSE_OUT PC15

    #define OSC_HSE_IN PH0
    #define OSC_HSE_OUT PH1

    #define SWCLK PA14
    #define SWDAT PA13

    #define I2C_SCL PB8
    #define I2C_SDA PB9

    #define UART_TX PA2
    #define UART_RX PA3

    // Debug pins definition.
    #define RADIO_DBG_PIN_TX PB13
    #define RADIO_DBG_PIN_RX PB14

    #ifdef __cplusplus
    }
    #endif

    #endif  // __BOARD_CONFIG_H__