
// class DiscoveryLrwan : public RadioIF {
// public:
//   DiscoveryLrwan() {
//     // Allocate SPI on the heap to prevent scope issues
//     spiRadio = new SPIClass(RADIO_MOSI, RADIO_MISO, RADIO_SCLK);
//     SPISettings spiSettings(1000000, MSBFIRST, SPI_MODE0);
    
//     // FIX: Create a Module, then pass it to the SX1276 constructor
//     Module* mod = new Module(RADIO_NSS, RADIO_DIO_0, RADIO_RESET, RADIO_DIO_1, *spiRadio, spiSettings);
//     radio = new SX1276(mod);
    
//     spiRadio->begin();
// #ifdef DEBUG_INFO
//     Serial.println("SPI setup for Radio complete");
// #endif

//     pinMode(LED_GREEN, OUTPUT);
//     pinMode(LED_BLUE, OUTPUT);
//     pinMode(LED_RED2, OUTPUT);
//     pinMode(LED_RED, OUTPUT);
    
//   }

//   ~DiscoveryLrwan() {
//     delete radio;
//     delete spiRadio;
//   }

//   void set_config(ConfigLoRa_t config) override {
//     int state = radio->begin(
//         config.frequency, config.bandwidth, config.spreadingFactor, 
//         config.codingRate, config.syncWord, config.power, config.preambleLength
//     );
    
// #ifdef DEBUG_WARN
//     if (state == RADIOLIB_ERR_NONE) {
//       Serial.println(F("Radio Begin Success!"));
//       digitalWrite(LED_LD2, 1);
//     } else {
//       Serial.print(F("Radio Begin Failed, code "));
      
//       Serial.println(state);
//       digitalWrite(LED_LD2, 0);
//       while (true) { 
//         delay(100); 
//         digitalWrite(LED_RED, 1);
//         delay(100); 
//         digitalWrite(LED_RED, 0);
//         } // Halt on failure
//     }
// #endif
//   }

//   void send_raw(const uint8_t *data, uint16_t len) override {
//     digitalWrite(LED_BLUE, 1);
//     delay(10);
//     radio->startTransmit((uint8_t*)data, len);
//     digitalWrite(LED_BLUE, 0);
//   }

//   uint16_t receive_raw(uint8_t *data, uint16_t maxLen) override {
//     digitalWrite(LED_GREEN, 1);
//     uint16_t len = radio->getPacketLength();
//     if (len > 0 && len <= maxLen) {
//       int state = radio->readData(data, len);
//       if (state == RADIOLIB_ERR_NONE) return len;
//     }
//     delay(10);
//     digitalWrite(LED_GREEN, 0);
//     return 0;
//   }

//   uint16_t getPacketLength() override { return radio->getPacketLength(); }
//   uint16_t getIrqFlags() override { return radio->getIRQFlags(); }
//   void clearIrqFlags() override { radio->clearIrqFlags(0); }
//   void startReceive() override { radio->startReceive(); }
//   void setCRC(bool enable, bool mode) override { radio->setCRC(enable, mode); }
  
//   bool isReceiving() override { return isRecievinVar; }
//   int16_t scanChannel() override { return radio->scanChannel(); }
//   bool isRecievinVar = false;
// private:
//   SX1276* radio;
//   SPIClass* spiRadio;

// };

// #endif