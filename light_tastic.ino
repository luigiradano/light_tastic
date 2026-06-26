#include <Arduino.h>
#include "board-config/disco-lrwan.h"
#include <RadioLib.h>
#include <SPI.h>

SPIClass* spiRadio;
Module* mod;
SX1276* radio;
#define MAX_RX_PACKET 100
#define MAX_TX_PACKET 100

#define SERIAL_PKG_SIZE 512
// Modem fullCmdS Enum (Must match the host's Mode fullCmdSByte_t)
typedef enum {
  NOP = 0x00,
  GET_RX_LEN,
  GET_RX_PACKET,
  GET_SNR,
  GET_IRQ_FLAGS,
  BEGIN,
  SET_FREQUENCY,
  SET_BANDWIDTH,
  SET_SPREADING_FACTOR,
  SET_CODING_RATE,
  SET_SYNC_WORD,
  SET_OUTPUT_POWER,
  SET_CURRENT_LIMIT,
  SET_PREAMBLE_LENGTH,
  SET_CRC,
  TRANSMIT,
  START_TRANSMIT,
  FINISH_TRANSMIT,
  RECEIVE,
  START_RECEIVE,
  STANDBY,
  SLEEP,
  GET_RSSI,
  GET_FREQUENCY_ERROR,
  GET_DATA_RATE,
  SET_DIO1_ACTION,
  CLEAR_IRQ_FLAGS,
  SEND_ISR = 0xFF
} Command_t;

void errorHandler() {
  while (1) {
    digitalWrite(LED_RED2, 1);
    digitalWrite(LED_GREEN, 1);
    digitalWrite(LED_BLUE, 1);
    delay(100);
    digitalWrite(LED_RED2, 0);
    digitalWrite(LED_GREEN, 0);
    digitalWrite(LED_BLUE, 0);

    delay(100);
  }
}

uint8_t blueState = 1;
uint8_t greenState = 1;
uint8_t redState = 1;

char convertHexToHalfByte(char ch) {
  char returnType;
  switch (ch) {
    case '0':
      returnType = 0;
      break;
    case '1':
      returnType = 1;
      break;
    case '2':
      returnType = 2;
      break;
    case '3':
      returnType = 3;
      break;
    case '4':
      returnType = 4;
      break;
    case '5':
      returnType = 5;
      break;
    case '6':
      returnType = 6;
      break;
    case '7':
      returnType = 7;
      break;
    case '8':
      returnType = 8;
      break;
    case '9':
      returnType = 9;
      break;
    case 'A':
      returnType = 10;
      break;
    case 'B':
      returnType = 11;
      break;
    case 'C':
      returnType = 12;
      break;
    case 'D':
      returnType = 13;
      break;
    case 'E':
      returnType = 14;
      break;
    case 'F':
      returnType = 15;
      break;
    default:
      returnType = 0;
      break;
  }
  return returnType;
}
// Convert the serial data recieved with HEX encoding to raw bytes, in the same array
// NOTE: The lenthg must exclude the \n
void serialHEX2DATA(char* stringIn, size_t len) {
  size_t readIdx = 0;
  size_t writeIdx = 0;

  while (readIdx < len) {
    uint8_t currentByte = convertHexToHalfByte(stringIn[readIdx]) << 4 | convertHexToHalfByte(stringIn[readIdx + 1]);
    stringIn[writeIdx] = currentByte;
    writeIdx++;
    readIdx += 2;
  }
}

// Covert data and send it
void sendData(Command_t cmd, uint8_t* data, size_t len) {
  digitalWrite(LED_GREEN, greenState);
  greenState = !greenState;
  // char OutBuff[SERIAL_PKG_SIZE];
  char currentByte[3];
  sprintf(currentByte, "%02X", cmd);
  Serial.print(currentByte);

  for (size_t i = 0; i < len; i++) {
    sprintf(currentByte, "%02X", data[i]);
    Serial.print(currentByte);
  }

  Serial.print('\n');
}


volatile uint8_t isrSendState = 0;

void txCall() {
  isrSendState |= 0b10;
}

void rxCall() {
  isrSendState |= 0b01;
}

void setup() {
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  pinMode(LED_RED2, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  // Initialize Hardware UART (Adjust baud rate if necessary)
  Serial.begin(115200);
  // Initialize the radio module
  spiRadio = new SPIClass(RADIO_MOSI, RADIO_MISO, RADIO_SCLK);
  SPISettings spiSettings(1000000, MSBFIRST, SPI_MODE0);
  mod = new Module(RADIO_NSS, RADIO_DIO_0, RADIO_RESET, RADIO_DIO_1, *spiRadio, spiSettings);
  radio = new SX1276(mod);
  // Set a default configuration and start receiving
  ConfigLoRa_t defaultCfg = {
    869.525,  // frequency
    250.0,    // bandwidth (kHz)
    9,        // SF9
    5,        // CR = 4/5
    0x2B,     // sync word
    10,       // TX power (ignored for RX-only)
    8         // preamble
  };

  int state = radio->begin();

  if (state == RADIOLIB_ERR_NONE) {
    digitalWrite(LED_RED, 1);
  } else {
    errorHandler();
  }

  radio->setPacketSentAction(txCall);
  radio->setPacketReceivedAction(rxCall);

  radio->startReceive();
  // uint32_t test = 0;

  // sendData(NOP, (uint8_t*)&test, sizeof(test));
}


void serialHandler() {
  char fullCmdStr[SERIAL_PKG_SIZE];
  size_t bytesRead = 0;
  bytesRead = Serial.readBytesUntil('\n', fullCmdStr, SERIAL_PKG_SIZE);

  if (bytesRead == 0) {
    errorHandler();
  }

  serialHEX2DATA(fullCmdStr, bytesRead);

  Command_t command = (Command_t)fullCmdStr[0];
  uint32_t dataUInt;
  float dataFloat;


  switch (command) {
    case NOP:
      {


        uint32_t data = 10;
        memcpy(&data, fullCmdStr + 1, sizeof(data));
        data++;
        sendData(NOP, (uint8_t*)&data, sizeof(data));
        break;
      }

    case GET_RX_LEN:
      {
        size_t data = radio->getPacketLength();
        sendData(GET_RX_LEN, (uint8_t*)&data, sizeof(data));
        break;
      }

    case GET_RX_PACKET:
      {
        uint8_t buf[MAX_RX_PACKET];
        size_t len = radio->getPacketLength();
        if (len > MAX_RX_PACKET) len = MAX_RX_PACKET;
        
        // Read raw binary data directly into the buffer
        int16_t state = radio->readData(buf, len);
        
        if (state == RADIOLIB_ERR_NONE && len > 0) {
          sendData(GET_RX_PACKET, buf, len);
        } else {
          // Send error state if something went wrong
          int16_t err = state;
          sendData(GET_RX_PACKET, (uint8_t*)&err, sizeof(err));
        }
        break;
      }

    case GET_SNR:
      {
        float data = radio->getSNR();
        sendData(GET_SNR, (uint8_t*)&data, sizeof(data));
        break;
      }

      // ---------------- Initialization / Configuration ----------------

      // case BEGIN:
      //   {
      //     // No parameters - just initialize the module at defaults
      //     int16_t state = radio->begin();
      //     sendData(BEGIN, (uint8_t*)&state, sizeof(state));
      //     break;
      //   }

    case SET_FREQUENCY:
      {
        float freq;
        memcpy(&freq, fullCmdStr + 1, sizeof(freq));
        int16_t state = radio->setFrequency(freq);
        sendData(SET_FREQUENCY, (uint8_t*)&state, sizeof(state));
        break;
      }

    case SET_BANDWIDTH:
      {
        float bw;
        memcpy(&bw, fullCmdStr + 1, sizeof(bw));
        int16_t state = radio->setBandwidth(bw);
        sendData(SET_BANDWIDTH, (uint8_t*)&state, sizeof(state));
        break;
      }

    case SET_SPREADING_FACTOR:
      {
        uint8_t sf;
        memcpy(&sf, fullCmdStr + 1, sizeof(sf));
        int16_t state = radio->setSpreadingFactor(sf);
        sendData(SET_SPREADING_FACTOR, (uint8_t*)&state, sizeof(state));
        break;
      }

    case SET_CODING_RATE:
      {
        uint8_t cr;
        memcpy(&cr, fullCmdStr + 1, sizeof(cr));
        int16_t state = radio->setCodingRate(cr);
        sendData(SET_CODING_RATE, (uint8_t*)&state, sizeof(state));
        break;
      }

    case SET_SYNC_WORD:
      {
        uint8_t sw;
        memcpy(&sw, fullCmdStr + 1, sizeof(sw));
        int16_t state = radio->setSyncWord(sw);
        sendData(SET_SYNC_WORD, (uint8_t*)&state, sizeof(state));
        break;
      }

    case SET_OUTPUT_POWER:
      {
        int8_t pwr;
        memcpy(&pwr, fullCmdStr + 1, sizeof(pwr));
        int16_t state = radio->setOutputPower(pwr);
        sendData(SET_OUTPUT_POWER, (uint8_t*)&state, sizeof(state));
        break;
      }

    case SET_CURRENT_LIMIT:
      {
        float lim;
        memcpy(&lim, fullCmdStr + 1, sizeof(lim));
        int16_t state = radio->setCurrentLimit(lim);
        sendData(SET_CURRENT_LIMIT, (uint8_t*)&state, sizeof(state));
        break;
      }

    case SET_PREAMBLE_LENGTH:
      {
        uint16_t len;
        memcpy(&len, fullCmdStr + 1, sizeof(len));
        int16_t state = radio->setPreambleLength(len);
        sendData(SET_PREAMBLE_LENGTH, (uint8_t*)&state, sizeof(state));
        break;
      }

    case SET_CRC:
      {
        uint8_t crc;  // 0 = disabled, 1 = enabled
        memcpy(&crc, fullCmdStr + 1, sizeof(crc));
        int16_t state = radio->setCRC(crc);
        sendData(SET_CRC, (uint8_t*)&state, sizeof(state));
        break;
      }

      // ---------------- Transmission ----------------

    case TRANSMIT:
      {
        // Layout: [cmd][uint16_t length][payload bytes...]
        uint16_t len;
        memcpy(&len, fullCmdStr + 1, sizeof(len));

        // Clamp to a safe maximum
        if (len > MAX_TX_PACKET) len = MAX_TX_PACKET;

        uint8_t buf[MAX_TX_PACKET];
        memcpy(buf, fullCmdStr + 1 + sizeof(len), len);

        int16_t state = radio->transmit(buf, len);
        sendData(TRANSMIT, (uint8_t*)&state, sizeof(state));
        break;
      }

    case START_TRANSMIT:
      {
        uint16_t len;
        memcpy(&len, fullCmdStr + 1, sizeof(len));
        if (len > MAX_TX_PACKET) len = MAX_TX_PACKET;

        uint8_t buf[MAX_TX_PACKET];
        memcpy(buf, fullCmdStr + 1 + sizeof(len), len);

        int16_t state = radio->startTransmit(buf, len);
        sendData(START_TRANSMIT, (uint8_t*)&state, sizeof(state));
        break;
      }

    case FINISH_TRANSMIT:
      {
        int16_t state = radio->finishTransmit();
        sendData(FINISH_TRANSMIT, (uint8_t*)&state, sizeof(state));
        break;
      }

      // ---------------- Reception / Mode Control ----------------

    case RECEIVE:
      {
        // Optional timeout in microseconds (uint32_t). 0 = timeout off.
        uint32_t timeout = 0;
        memcpy(&timeout, fullCmdStr + 1, sizeof(timeout));

        uint8_t buf[MAX_RX_PACKET];
        size_t len = 0;
        int16_t state = radio->receive(buf, MAX_RX_PACKET, timeout);
        if (state == RADIOLIB_ERR_NONE) {
          len = radio->getPacketLength();
        }
        // Pack: [state][len][payload]
        uint8_t out[2 + sizeof(len) + MAX_RX_PACKET];
        memcpy(out, &state, sizeof(state));
        memcpy(out + sizeof(state), &len, sizeof(len));
        memcpy(out + sizeof(state) + sizeof(len), buf, len);
        sendData(RECEIVE, out, sizeof(state) + sizeof(len) + len);
        break;
      }

    case START_RECEIVE:
      {
        int16_t state = radio->startReceive();
        sendData(START_RECEIVE, (uint8_t*)&state, sizeof(state));
        break;
      }

    case STANDBY:
      {
        int16_t state = radio->standby();
        sendData(STANDBY, (uint8_t*)&state, sizeof(state));
        break;
      }

    case SLEEP:
      {
        int16_t state = radio->sleep();
        sendData(SLEEP, (uint8_t*)&state, sizeof(state));
        break;
      }

      // ---------------- Status / Telemetry ----------------

    case GET_RSSI:
      {
        float data = radio->getRSSI();
        sendData(GET_RSSI, (uint8_t*)&data, sizeof(data));
        break;
      }

    case GET_FREQUENCY_ERROR:
      {
        float data = radio->getFrequencyError();
        sendData(GET_FREQUENCY_ERROR, (uint8_t*)&data, sizeof(data));
        break;
      }

      // case GET_DATA_RATE:
      //   {
      //     float data = radio->getDataRate();
      //     sendData(GET_DATA_RATE, (uint8_t*)&data, sizeof(data));
      //     break;
      //   }

      // ---------------- Interrupts ----------------

    // case SET_DIO1_ACTION:
    //   {
    //     // Register a callback. The host is expected to send the ISR address
    //     // as a function pointer-sized value. On AVR this is 2 bytes, on ARM 4.
    //     // For simplicity we just register a predefined handler.
    //     radio->setDio1Action(&radioISR);
    //     int16_t state = RADIOLIB_ERR_NONE;
    //     sendData(SET_DIO1_ACTION, (uint8_t*)&state, sizeof(state));
    //     break;
    //   }
    case CLEAR_IRQ_FLAGS:
      {
        // uint32_t data;
        // memcpy(&data, fullCmdStr + 1, sizeof(uint32_t));
        radio->clearIrqFlags(0xFFFF);
        int16_t state = RADIOLIB_ERR_NONE;
        sendData(CLEAR_IRQ_FLAGS, (uint8_t*)&state, sizeof(state));
        break;
      }

    case GET_IRQ_FLAGS:
      {
        uint32_t data = radio->getIRQFlags();

        sendData(GET_IRQ_FLAGS, (uint8_t*)&data, sizeof(data));
        break;
      }

    default:
      {
        int16_t state = RADIOLIB_ERR_UNKNOWN;
        sendData(command, (uint8_t*)&state, sizeof(state));
        break;
      }
  }
}



void loop() {
  if (Serial.available()) {
    digitalWrite(LED_BLUE, blueState);
    blueState = !blueState;
    serialHandler();
  }

  if (isrSendState) {
    sendData(SEND_ISR, (uint8_t*)&isrSendState, 1);
    digitalWrite(LED_RED2, redState);
    redState = !redState;
    isrSendState = 0;
  }

  // uint8_t test[] = { 0xAB, 0xCD, 0xDE, 0x12, 0x34 };
  // uint32_t test = 0;

  // sendData(NOP, (uint8_t*)&test, sizeof(test));

  // delay(1000);
}
