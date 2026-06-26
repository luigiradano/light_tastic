// #include "variant_B_L072Z_LRWAN1.h"
// #ifndef RADIO_IF_INC
// #define RADIO_IF_INC

// #include <Arduino.h>
// #include <RadioLib.h>


// class RadioIF {
// public:
//   virtual ~RadioIF();
//   virtual void set_config(ConfigLoRa_t config) = 0;
//   virtual void send_raw(const uint8_t *data, uint16_t len) = 0;
//   virtual uint16_t receive_raw(uint8_t *data, uint16_t maxLen) = 0;
  
//   // Extended interface for modem command handling
//   virtual uint16_t getPacketLength() = 0;
//   virtual uint16_t getIrqFlags() = 0;
//   virtual void clearIrqFlags() = 0;
//   virtual void startReceive() = 0;
//   virtual void setCRC(bool enable, bool mode) = 0;
//   virtual bool isReceiving() = 0;
//   virtual int16_t scanChannel() = 0;
  
// };
