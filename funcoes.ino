void up_down_bank() {
  if (foot_5 == 2) {
    // Incrementa o contador
    counter1++;

    // Verifica se o contador ultrapassou o limite de 2
    if (counter1 > 2) {
      counter1 = 0;  // Reseta o contador para 0 quando passa de 2
    }
    // Salva o valor atualizado na EEPROM
    updateEeprom(storeCounterHX, counter1);

    // Seleciona a ação baseada no valor de counter1
    switch (counter1) {
      case 0:
        tft.fillScreen(ST77XX_BLUE);  // Limpa a tela
        //initFlags(1, 1, 1);                   // Inicializa as flags
        imprimirLetra(alfaBt[0], ST77XX_WHITE);  // Imprime a primeira letra

        blinkRed();  // Pisca LED vermelho
        break;

      case 1:
        tft.fillScreen(ST77XX_BLUE);  // Limpa a tela
        //initFlags(1, 1, 1);                   // Inicializa as flags
        imprimirLetra(alfaBt[1], ST77XX_WHITE);  // Imprime a segunda letra
        blinkGrenn();                            // Pisca LED verde
        break;

      case 2:
        tft.fillScreen(ST77XX_BLUE);  // Limpa a tela
        //initFlags(1, 1, 1);                   // Inicializa as flags
        imprimirLetra(alfaBt[2], ST77XX_WHITE);  // Imprime a terceira letra
        blinkBlue();                             // Pisca LED azul

        break;
    }
  }
}

void load_bancos() {
  counter1 = EEPROM.read(storeCounterHX);
  tft.fillScreen(ST77XX_BLUE);  // Limpa a tela
  if (counter1 == 0) {
    tft.fillScreen(ST77XX_BLUE);  // Limpa a tela
    blinkBlue();
    imprimirLetra(alfaBt[0], ST77XX_WHITE);  // Imprime a primeira letra
  } else if (counter1 == 1) {
    tft.fillScreen(ST77XX_BLUE);  // Limpa a tela
    blinkGrenn();
    imprimirLetra(alfaBt[1], ST77XX_WHITE);  // Imprime a segunda letra
  } else if (counter1 == 2) {
    tft.fillScreen(ST77XX_BLUE);  // Limpa a tela
    blinkRed();
    imprimirLetra(alfaBt[2], ST77XX_WHITE);  // Imprime a terceira letra
  }
}

//Entra no menu edit
void editAmpero() {
  if (foot_2 == 2) {
    tft.setFont();
    Modo = MODO_MENU;
    tft.fillScreen(ST77XX_BLUE);
    tft.setTextWrap(true);
    tft.setTextColor(ST77XX_WHITE);
    tft.setFont(&FreeSans12pt7b);
    tft.setCursor(10, 20);
    tft.setTextSize(1);
    tft.print("Edit Menu");
    delay(1000);
    apagaLed();
    tft.fillScreen(ST77XX_BLUE);
    Preset = EEPROM.read(storePT_ampero);
    msb = EEPROM.read(store_CC_ampero_MSB);
    menu = 0;
    screnPreset_Edit("PROGRAMA", Preset);
    print_bank();
    bank_Ampero = 0;
    //editMenu();
  }
}
// entra menu Global
void menu_global_init() {
  if (foot_3 == 2) {
    Modo = MODO_GLOBAL;
    menu_global = 0;
    apagaLed();
    midi_channel = EEPROM.read(midiCh);
    tft.setFont();
    tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(10, 10);
    tft.setTextSize(2);
    tft.print("MENU GLOBAL");
    delay(1500);

    tft.fillScreen(ST77XX_BLACK);
    tft.setTextWrap(true);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(30, 10);
    tft.setTextSize(2);
    tft.print("CANAL MIDI");
    delay(500);
    //screenEdit("CHANNEL", midi_channel + 1);
  }
}

void scroll_edit_menu() {
  if (foot_1 == 1) {
    menu++;
    if (menu > 4) {
      menu = 0;
    }
    switch (menu) {

      case 0:
        tft.setFont();
        bank_Ampero = 0;
        apagaLed();
        tft.fillScreen(ST77XX_BLUE);
        tft.setTextWrap(true);
        tft.setTextColor(ST77XX_WHITE);
        tft.setCursor(10, 10);
        tft.setTextSize(2);
        tft.print(F("PRESET"));
        delay(500);
        tft.fillScreen(ST77XX_BLUE);
        Preset = EEPROM.read(storePT_ampero);
        msb = EEPROM.read(store_CC_ampero_MSB);
        screnPreset_Edit("PROGRAMA", Preset);
        print_bank_color(texto[0], texto[1], texto[2], 2, 1, 1);
        break;
      case 1:
        apagaLed();
        tft.setFont();
        tft.fillScreen(ST77XX_BLUE);
        tft.setTextWrap(true);
        tft.setTextColor(ST77XX_WHITE);
        tft.setCursor(75, 75);
        tft.setTextSize(3);
        tft.print("EFX");
        delay(1000);
        tft.setTextSize(2);
        tft.fillScreen(ST77XX_BLUE);
        tft.setCursor(15, 20);
        tft.print(F("EFX"));
        midiCtrlChange(Patch_Stomp, CC_on);
        screenEFX_edit(blocosEfx_AS2[efecct], ccEfx_AS2[efecct]);
        screen_efx_edit();
        print_bank_color(texto[3], texto[4], texto[5], 2, 1, 1);
        break;

      case 2:
        midiCtrlChange(Patch_Stomp, CC_off);
        apagaLed();
        tft.fillScreen(ST77XX_WHITE);
        tft.setTextWrap(true);
        tft.setTextColor(ST77XX_RED);
        tft.setFont();
        tft.setCursor(20, 50);
        tft.setTextSize(3);
        tft.print("UPDATE");
        ledRedOn(5, 255);
        break;
      case 3:
        apagaLed();
        tft.setFont();
        tft.fillScreen(BEIGE_COLOR);
        tft.setTextWrap(true);
        tft.setTextColor(ST77XX_GREEN);
        //tft.setFont();
        tft.setCursor(40, 50);
        tft.setTextSize(3);
        tft.print("RESET");
        ledGreenOn(3, 255);
        break;
      case 4:
        apagaLed();
        tft.setFont();
        tft.fillScreen(GRAY_COLOR);
        tft.setTextWrap(true);
        tft.setTextColor(ST77XX_BLUE);
        //tft.setFont();
        tft.setCursor(40, 50);
        tft.setTextSize(3);
        tft.print("EXIT");
        ledBlueOn(1, 255);
        break;
    }
  }
}

// Função para entrar no modo Update
void startUpdateMode() {
  // Configurações ou funções específicas para o modo Update
  Serial.println("Modo Update Ativo");
  updateEeprom(UPDATE_FLAG_ADDR, 1);
  Serial.println("Update concluído. Reiniciando...");
  ESP.restart();
}

// Função para iniciar normalmente
void startNormalMode() {
  // Configurações ou funções específicas para o modo Normal
  Serial.println("Modo Normal Ativo");
}

// Função para alternar para o modo Update
void enableUpdateMode() {
  updateEeprom(UPDATE_FLAG_ADDR, 0);  // Seta a flag para 0 (modo Update)
  Serial.println("Modo Update habilitado");
  ESP.restart();
}

void tap_cenas_SW8() {
  if (foot_8 == 2) {
    tapT = (tapT + 1) % 3;
    updateEeprom(storeTap, tapT);
    switch (tapT) {
      case 0:
        apagaLed();
        tft.fillScreen(ST77XX_BLUE);
        tft.setFont();
        tft.setTextSize(2);
        tft.setCursor(100, 150);
        tft.print("Normal");
        delay(1000);
        midiCtrlChange(Patch_Stomp, CC_off);
        tft.fillRect(100, 150, 60, 30, ST77XX_BLUE);
        updateEeprom(storeTap, tapT);
        Preset = EEPROM.read(store_ultimo_preset);
        tft.fillScreen(ST77XX_BLUE);
        midiProgChange(Preset);
        imprimirLetra(alfa[0], ST77XX_WHITE);
        break;
      case 1:
        apagaLed();
        tft.setFont();
        tft.setTextSize(2);
        tft.setCursor(100, 150);
        tft.print("TAP");
        delay(1000);
        tft.fillRect(100, 150, 60, 30, ST77XX_BLUE);
        updateDisplayModo();
        bpmGlobal = readSavedBPM(EEPROM_ADDR_GLOBAL);
        ledBlinkInterval = calculateBlinkInterval(bpmGlobal);
        updateDisplay_Tap(bpmGlobal);
        SendMIDITAP_ampero(bpmGlobal);
        tap_GLOBAL();
        break;
      case 2:
        apagaLed();
        tft.fillRect(70, 148, 200, 37, ST77XX_BLUE);
        clear_cenas();
        tft.setFont();
        tft.setTextSize(2);
        tft.setCursor(100, 150);
        tft.print("Cenas");
        delay(1000);
        tft.fillRect(70, 148, 200, 37, ST77XX_BLUE);
        midiCtrlChange(Patch_Stomp, CC_on);
        //print_cena();
        prit_cena_1();
        break;
    }
  }
}

void checkForModeChange() {
  if (foot_1 == 2) {
    Modo = (Modo + 1) % 2;          // Alterna entre os modos (0, 1, 2)
    updateEeprom(storeModo, Modo);  // Salva o novo modo na EEPROM

    apagaLed();
    disconnectBluetooth();
    initializeDisplay(ST77XX_BLUE, ST77XX_WHITE);  // Inicializa o display com cor e texto padrão

    switch (Modo) {
      case 0:
        displayMessage("BANCO");
        load_bancos();
        clearDisplayArea(3, 145, 320, 40, ST77XX_BLUE);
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
        break;

      case 1:
        displayMessage("PRESET");
        Preset = EEPROM.read(store_ultimo_preset);
        midiProgChange(Preset);
        showOnDisplay(Preset);
        clearDisplayArea(3, 100, 320, 75, ST77XX_BLUE);
        //print_cena();
        load_modos();
        prit_cena_1();
        break;

      case 2:
        displayMessage("BLUETOOTH");
        delay(1000);
        tft.fillScreen(ST77XX_BLUE);
        tft.setCursor(10, 25);
        tft.println("CONECTANDO...");
        scan_Ble();
        reconnectBluetooth();
        delay(1000);
        tft.fillScreen(ST77XX_BLUE);
        displayDeviceName();
        loadLastSettings();
        break;
    }
  }
}

// Função auxiliar para inicializar o display
void initializeDisplay(uint16_t bgColor, uint16_t textColor) {
  tft.setFont();
  tft.fillScreen(bgColor);
  tft.setTextColor(textColor);
  tft.setTextSize(2);
}

// Função auxiliar para exibir mensagens de texto no display
void displayMessage(const char* message) {
  tft.setCursor(10, 25);
  tft.println(message);
  delay(1000);
  tft.fillScreen(ST77XX_BLUE);
}

// Função auxiliar para limpar áreas específicas do display
void clearDisplayArea(int x, int y, int w, int h, uint16_t color) {
  tft.fillRoundRect(x, y, w, h, 5, color);
}

// Função para exibir o nome do dispositivo Bluetooth
void displayDeviceName() {
  String deviceName = readStringFromEEPROM();
  tft.setCursor(10, 15);
  tft.setFont(&FreeMonoBoldOblique12pt7b);
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.println(deviceName);
}

// Função para carregar as configurações salvas
void loadLastSettings() {
  currentProgram = EEPROM.read(EEPROM_PROGRAM_ADDR);
  currentPreset = EEPROM.read(EEPROM_PRESET_ADDR);
  updatePresetDisplay(currentProgram, currentPreset);
  sendMidi(currentProgram, currentPreset);
}
