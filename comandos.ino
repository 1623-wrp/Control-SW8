/*
control 1
F0 21 25 7F 4D 50 2D 32 12 00 00 00 00 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 01 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 02 04 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 03 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 04 02 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 05 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 06 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 07 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 08 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 09 01 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 0A 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 0B 00 F7

control 2
F0 21 25 7F 4D 50 2D 32 12 00 00 00 00 02 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 01 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 02 04 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 03 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 04 02 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 05 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 06 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 07 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 08 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 09 01 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 0A 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 0B 00 F7

control 3
F0 21 25 7F 4D 50 2D 32 12 00 00 00 00 06 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 01 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 02 04 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 03 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 04 02 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 05 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 06 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 07 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 08 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 09 01 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 0A 00 F7
F0 21 25 7F 4D 50 2D 32 12 00 00 00 0B 00 F7*/

//comandos Zoom G6
/*
B0 20 1B controlChange  muda bancos
C0 03  programChange muda Presets 0 a 3
F0 52 00 6E 50 F7  enable Editor
F0 52 00 6E 33 F7  request Patch
*/
// //BLEMidiClient.controlChange(0, 0, 127);

void updateEeprom(int j, int k) {
  if (EEPROM.read(j) != k) {
    EEPROM.write(j, k);
    delay(50);
    EEPROM.commit();
  }
}
void savePresetToEEPROM() {
  // Salva o programa e preset na EEPROM
  EEPROM.write(EEPROM_PROGRAM_ADDR, currentProgram);
  EEPROM.write(EEPROM_PRESET_ADDR, currentPreset);
  EEPROM.commit();  // Grava na EEPROM
}

// Função para limpar toda a EEPROM
void resetEEPROM() {
  Serial.println("Limpando EEPROM...");
  for (int i = 0; i < EEPROM_SIZE; i++) {
    EEPROM.write(i, 0xFF);  // Grava 0xFF ou outro valor padrão em cada byte
  }
  EEPROM.commit();  // Salva as mudanças na EEPROM
  Serial.println("EEPROM limpa com sucesso!");
}


void midiProgChange(uint8_t p) {
  midi_channel = 1;                        //EEPROM.read(midiCh);
  MIDI_SERIAL.write(0xc0 | midi_channel);  // PC message
  MIDI_SERIAL.write(p);
  //MIDI.programChange(p, midi_channel);  //BLUETOOTH
}

void midiCtrlChange(uint8_t c, uint8_t v) {
  midi_channel = 1;                        //EEPROM.read(midiCh);
  MIDI_SERIAL.write(0xb0 | midi_channel);  // CC message
  MIDI_SERIAL.write(c);                    // controller
  MIDI_SERIAL.write(v);                    // value
  //MIDI.controlChange(c, v, midi_channel);  //BLUETOOTH
}

void sendMidi(uint8_t program, char preset) {
  // Mapeia as letras A, B, C, D para números MIDI
  uint8_t presetNumber = preset - 'A';  // 'A' -> 0, 'B' -> 1, 'C' -> 2, 'D' -> 3
  uint8_t programNumber = (program - 1) * 4 + presetNumber;
  Serial.printf("Enviando MIDI Program Change: %d (P%d-%c)\n", programNumber, program, preset);
  //BLEMidiClient.programChange(0, programNumber);  // Envia no canal 0
}

void Intro() {
  for (int i = 0; i < 10; i++) {
    midiProgChange(i);
    delay(200);
  }
}



void Preset_UD() {
  MSB();
  if (foot_2 == 1) {
    Preset++;
    if (Preset > 127) {
      Preset = 0;
    }
    midiProgChange(Preset);
    // BLEMidiClient.programChange(0, Preset);
    showOnDisplay(Preset);
    updateEeprom(store_ultimo_preset, Preset);
  }
  if (foot_1 == 1) {
    Preset--;
    if (Preset < 0) {
      Preset = 127;
    }
    midiProgChange(Preset);
    //BLEMidiClient.programChange(0, Preset);
    showOnDisplay(Preset);
    updateEeprom(store_ultimo_preset, Preset);
  }
}

void MSB() {
  if (foot_3 == 1) {
    msb++;
    if (msb > 2) {
      msb = 0;
    }
    midiCtrlChange(1, msb);
    midiProgChange(Preset);
    showOnDisplay(Preset);
  }
}

/*// Função para alternar o modo
void checkForModeChange() {
  if (foot_1 == 2) {
    Modo++;
    if (Modo > 1) {
      Modo = 0;
    }
    updateEeprom(storeModo, Modo);
    switch (Modo) {
      case 0:
        apagaLed();
        disconnectBluetooth();
        tft.setFont();
        tft.fillScreen(ST77XX_BLUE);     // Limpa a tela com a cor azul
        tft.setTextColor(ST77XX_WHITE);  // Define a cor do texto como branco
        tft.setTextSize(2);
        tft.setCursor(10, 25);  // Define a posição do cursor
        tft.println("BANCO ");  // Define o tamanho do texto
        delay(1000);
        tft.fillScreen(ST77XX_BLUE);
        apagaLed();
        load_bancos();
        tft.fillRoundRect(3, 100, 320, 75, 5, ST77XX_BLUE);

        break;
      case 1:
        apagaLed();
        disconnectBluetooth();
        tft.setFont();
        tft.fillScreen(ST77XX_BLUE);     // Limpa a tela com a cor azul
        tft.setTextColor(ST77XX_WHITE);  // Define a cor do texto como branco
        tft.setTextSize(2);
        tft.setCursor(10, 25);   // Define a posição do cursor
        tft.println("PRESET ");  // Define o tamanho do texto
        delay(1000);
        tft.fillScreen(ST77XX_BLUE);
        apagaLed();
        Preset = EEPROM.read(store_ultimo_preset);
        midiProgChange(Preset);
        showOnDisplay(Preset);
        tft.fillRoundRect(3, 100, 320, 75, 5, ST77XX_BLUE);
        print_cena();
        break;
      case 2:
        apagaLed();
        tft.setFont();
        tft.fillScreen(ST77XX_BLUE);     // Limpa a tela com a cor azul
        tft.setTextColor(ST77XX_WHITE);  // Define a cor do texto como branco
        tft.setTextSize(2);
        tft.setCursor(10, 25);     // Define a posição do cursor
        tft.println("BLUETOOTH");  // Define o tamanho do texto
        delay(1000);
        tft.fillScreen(ST77XX_BLUE);
        tft.setCursor(10, 25);         // Define a posição do cursor
        tft.println("CONECTANDO...");  // Define o tamanho do texto
        scan_Ble();
        reconnectBluetooth();
        delay(1000);
        tft.fillScreen(ST77XX_BLUE);
        apagaLed();
        String deviceName = readStringFromEEPROM();
        tft.setCursor(10, 15);  // Ajuste a posição conforme necessário
        tft.setFont(&FreeMonoBoldOblique12pt7b);
        tft.setTextSize(1);
        tft.setTextColor(ST77XX_WHITE);
        tft.println(deviceName);
        // Carrega último programa e preset da EEPROM TANK-G
        currentProgram = EEPROM.read(EEPROM_PROGRAM_ADDR);
        currentPreset = EEPROM.read(EEPROM_PRESET_ADDR);
        updatePresetDisplay(currentProgram, currentPreset);
        sendMidi(currentProgram, currentPreset);

        break;
    }
  }
}*/

void modo_init() {
  Modo = EEPROM.read(storeModo);

  if (Modo == 0) {  //MODO_BANCO
    disconnectBluetooth();
    Preset = EEPROM.read(store_ultimo_preset);
    midiProgChange(Preset);
    load_bancos();
    imprimirLetra(alfa[0], ST77XX_WHITE);
    tapT = EEPROM.read(storeTap);
    bpmGlobal = readSavedBPM(EEPROM_ADDR_GLOBAL);
    if (tapT == 1) {
      //updateLED();
      ledBlinkInterval = calculateBlinkInterval(bpmGlobal);
      updateDisplay_Tap(bpmGlobal);
      SendMIDITAP_ampero(bpmGlobal);
      //tap_GLOBAL();
      tapPreset();
    } else if (tapT == 2) {
      apagaLed();
      tft.setFont();
      tft.setTextSize(2);
      tft.setCursor(100, 150);
      tft.print("Cenas");
      delay(1000);
      tft.fillRect(100, 150, 60, 30, ST77XX_BLUE);
      clear_cenas();
      print_cena();
      prit_cena_1();
    }
  } else if (Modo == MODO_PRESET) {
    disconnectBluetooth();
    tft.fillRoundRect(3, 100, 320, 75, 5, ST77XX_BLUE);
    Preset = EEPROM.read(store_ultimo_preset);
    midiProgChange(Preset);
    showOnDisplay(Preset);
    //print_cena();
    load_modos();

    // modo_cenas_efx();
  } else if (Modo == MODO_TANK_G) {
    apagaLed();
    tft.setFont();
    tft.fillScreen(ST77XX_BLUE);     // Limpa a tela com a cor azul
    tft.setTextColor(ST77XX_WHITE);  // Define a cor do texto como branco
    tft.setTextSize(2);
    tft.setCursor(10, 25);     // Define a posição do cursor
    tft.println("BLUETOOTH");  // Define o tamanho do texto
    delay(1000);
    tft.fillScreen(ST77XX_BLUE);
    tft.setCursor(10, 25);         // Define a posição do cursor
    tft.println("CONECTANDO...");  // Define o tamanho do texto
    scan_Ble();
    reconnectBluetooth();
    delay(1000);
    tft.fillScreen(ST77XX_BLUE);
    apagaLed();
    String deviceName = readStringFromEEPROM();
    tft.setCursor(10, 15);  // Ajuste a posição conforme necessário
    tft.setFont(&FreeMonoBoldOblique12pt7b);
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.println(deviceName);
    // Carrega último programa e preset da EEPROM TANK-G
    currentProgram = EEPROM.read(EEPROM_PROGRAM_ADDR);
    currentPreset = EEPROM.read(EEPROM_PRESET_ADDR);
    updatePresetDisplay(currentProgram, currentPreset);
    sendMidi(currentProgram, currentPreset);
  }
}

// Função para aumentar o valor MIDI
void increaseMidiValue() {
  if (midiValue < 127) {
    midiValue++;
  } else {
    midiValue = 0;  // Retorna para 127 se for menor que 0
  }

  midiProgChange(midiValue);
  //tft.fillRect(190, 15, 50, 30, ST77XX_BLUE);
  //tft.print(midiValue);  // Exibe o texto fornecido
}

// Função para diminuir o valor MIDI
void decreaseMidiValue() {
  if (midiValue > 0) {
    midiValue--;
  } else {
    midiValue = 127;  // Retorna para 127 se for menor que 0
  }

  midiProgChange(midiValue);
  //tft.fillRect(190, 15, 50, 30, ST77XX_BLUE);

  //tft.print(midiValue);  // Exibe o texto fornecido
}

void on_off_Ble() {
  if (foot_4 == 2) {  // Verifica o estado do botão
    Ble_On_Off++;
    if (Ble_On_Off > 1) {
      Ble_On_Off = 0;
    }
    switch (Ble_On_Off) {
      case 0:
        tft.fillRoundRect(265, 5, 50, 35, 5, ST77XX_BLUE);
        tft.setCursor(290, 25);
        tft.setTextColor(ST77XX_RED);
        tft.setTextSize(1);
        tft.println("B");
        Serial.println("Disabling Bluetooth...");
        disconnectBluetooth();  // Desconecta
        break;

      case 1:
        tft.fillRoundRect(265, 5, 50, 35, 5, ST77XX_BLUE);
        tft.setCursor(290, 25);
        tft.setTextColor(ST77XX_WHITE);
        tft.setTextSize(1);
        tft.println("B");
        Serial.println("Enabling Bluetooth...");
        reconnectBluetooth();  // Reconecta
        break;
    }
  }
}

void clear_memo() {
  tft.fillScreen(ST77XX_BLUE);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  tft.setCursor(5, 10);
  tft.setTextSize(2);
  tft.print(F("RESET"));

  // Desenha o contorno da barra de progresso
  int barWidth = 120;  // Largura da barra de progresso
  int barHeight = 10;  // Altura da barra de progresso
  int barX = 10;       // Posição X da barra
  int barY = 50;       // Posição Y da barra
  tft.drawRect(barX, barY, barWidth, barHeight, ST77XX_WHITE);

  // Limpeza de todos os 1024 bytes da EEPROM com barra de progresso
  for (int i = 0; i < 1024; i++) {
    EEPROM.write(i, 0);
    if (i % 10 == 0) {                              // Atualiza a barra a cada 10 bytes
      int progress = map(i, 0, 1023, 0, barWidth);  // Calcula o progresso
      tft.fillRect(barX + 1, barY + 1, progress, barHeight - 2, ST77XX_WHITE);
    }
  }
  EEPROM.commit();

  // Exibe mensagem de reinício após a limpeza
  tft.fillScreen(ST77XX_BLUE);
  tft.setCursor(5, 10);
  tft.setTextSize(2);
  tft.print(F("REINICIAR"));
  delay(3000);
  updateEeprom(UPDATE_FLAG_ADDR, 1);
  // Reinicia o ESP automaticamente
  ESP.restart();
}
