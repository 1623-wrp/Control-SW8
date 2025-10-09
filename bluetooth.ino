void initt_BLE() {
 /* if (!BLEMidiClient.isConnected()) {
    // If we are not already connected, we try te connect to the first BLE Midi device we find
    int nDevices = BLEMidiClient.scan();
    if (nDevices > 0) {
      if (BLEMidiClient.connect(0))
        Serial.println("Connection established");
      else {
        Serial.println("Connection failed");
        delay(3000);  // We wait 3s before attempting a new connection
      }
    }
  }*/
}

void disconnectBluetooth() {
 /* if (BLEMidiClient.isConnected()) {
    BLEMidiClient.end();  // Finaliza o cliente BLE MIDI, forçando a desconexão
    Serial.println("Bluetooth MIDI disconnected");
  } else {
    Serial.println("Bluetooth MIDI is already disconnected");
  }*/
}

void reconnectBluetooth() {
 /* if (!BLEMidiClient.isConnected()) {
    BLEMidiClient.end();
    delay(100);  // Pequeno atraso para garantir que o BLE seja reiniciado corretamente

    // Reinicia o cliente BLE MIDI
    BLEMidiClient.begin("ESP32 BLE MIDI");  // Use o nome desejado para o dispositivo BLE
    Serial.println("Bluetooth restarted and ready to scan.");
    int nDevices = BLEMidiClient.scan();  // Escaneia dispositivos BLE MIDI disponíveis
    if (nDevices > 0) {
      if (BLEMidiClient.connect(0)) {  // Tenta conectar ao primeiro dispositivo encontrado
        Serial.println("Bluetooth MIDI connected");
      } else {
        Serial.println("Failed to connect to Bluetooth MIDI device");
        delay(3000);  // Espera 3 segundos antes de tentar novamente
      }
    } else {
      Serial.println("No Bluetooth MIDI devices found");
    }
  } else {
    Serial.println("Bluetooth MIDI is already connected");
  }*/
}

void scan_Ble() {
 /* pBLEScan = BLEDevice::getScan();  //create new scan
  pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());
  pBLEScan->setActiveScan(true);  //active scan uses more power, but get results faster
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(99);  // less or equal setInterval value*/
}





