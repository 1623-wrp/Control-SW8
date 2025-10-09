void processEffect(int &reading, int &estado_efx, int efxNumber, int pixelIndex, int circleX, int circleY, uint16_t eepromAddress) {
  if (reading == 1) {
    // Alterna o estado do efeito
    estado_efx = !estado_efx;

    // Atualiza o estado na EEPROM
    updateEeprom(eepromAddress, estado_efx);

    // Envia o comando MIDI baseado no estado do efeito
    int efx = EEPROM.read(efxNumber);
    //int midiValue = estado_efx ? 0 : 127;
    int midiValue = estado_efx ? 127 : 0;
    // int midiValue = estado_efx ? MAX : MIN;

    //midiCtrlChange(efx, midiValue);
    // delay(100);
    midiCtrlChange(efx, midiValue);

    // Atualiza o display e os LEDs com a cor apropriada
    uint16_t circleColor = estado_efx ? ST77XX_GREEN : ST77XX_BLUE;
    uint32_t ledColor = estado_efx ? cores[1] : cores[8];

    tft.fillCircle(circleX, circleY, 6, circleColor);
    setPixelColor(pixelIndex, ledColor);
  }
}

void btEFX_Preset() {
  processEffect(foot_4, estado_efx[0], 0, 3, 84, 153, ccEfx_AS2_state[0]);
  processEffect(foot_5, estado_efx[1], 1, 4, 159, 153, ccEfx_AS2_state[1]);
  processEffect(foot_6, estado_efx[2], 2, 5, 234, 153, ccEfx_AS2_state[2]);
}

void btEFX__3_5() {
  processEffect(foot_6, estado_efx[5], store_efx_8_Banco[5], 5, 100, 55, ccEfx_AS2_state[5]);
  processEffect(foot_7, estado_efx[6], store_efx_8_Banco[6], 6, 160, 55, ccEfx_AS2_state[6]);
  processEffect(foot_8, estado_efx[7], store_efx_8_Banco[7], 7, 220, 55, ccEfx_AS2_state[7]);

  processEffect(foot_1, estado_efx[0], store_efx_8_Banco[0], 0, 60, 135, ccEfx_AS2_state[0]);
  processEffect(foot_2, estado_efx[1], store_efx_8_Banco[1], 1, 110, 135, ccEfx_AS2_state[1]);
  processEffect(foot_3, estado_efx[2], store_efx_8_Banco[2], 2, 160, 135, ccEfx_AS2_state[2]);
  processEffect(foot_4, estado_efx[3], store_efx_8_Banco[3], 3, 210, 135, ccEfx_AS2_state[3]);
  processEffect(foot_5, estado_efx[4], store_efx_8_Banco[4], 4, 260, 135, ccEfx_AS2_state[4]);
}


void atualizarEfeitos_6() {
  // Array para armazenar os valores de 'reading'
  int readings[] = { foot_1, foot_2, foot_3, foot_4, foot_5, foot_6, foot_7, foot_8 };
  int x_positions[] = { 60, 110, 160, 210, 260, 100, 160, 220 };     // Posições X para os efeitos
  int y_positions[] = { 135, 135, 135, 135, 135, 135, 55, 55, 55 };  // Posições Y para os efeitos
  for (int i = 0; i < 8; i++) {
    if (readings[i] == 1) {
      // Alterna o estado do efeito e salva na EEPROM
      estado_efx[i] = !estado_efx[i];
      updateEeprom(ccEfx_AS2_state[i], estado_efx[i]);

      // Verifica o estado para enviar o comando MIDI e ajustar o LED e cores correspondentes
      if (estado_efx[i] == 1) {
        midiCtrlChange(90 + i, 127);                                  // Envia o comando MIDI para ativar o efeito
        colorEfxOnOff(x_positions[i], y_positions[i], ST77XX_GREEN);  // Define a cor verde quando ativo
        ledOn(i, 0, 255, 0);                                          // Ativa o LED verde para o efeito atual
      } else {
        midiCtrlChange(90 + i, 0);                                   // Envia o comando MIDI para desativar o efeito
        colorEfxOnOff(x_positions[i], y_positions[i], ST77XX_BLUE);  // Define a cor preta quando desativado
        ledOn(i, 0, 0, 0);                                           // Apaga o LED para o efeito atual
      }
    }
  }
}


void efx_state_eeprom_Pedal_8() {
  uint16_t efx1 = EEPROM.read(store_efx_8_Banco[0]);
  uint16_t efx2 = EEPROM.read(store_efx_8_Banco[1]);
  uint16_t efx3 = EEPROM.read(store_efx_8_Banco[2]);
  uint16_t efx4 = EEPROM.read(store_efx_8_Banco[3]);
  uint16_t efx5 = EEPROM.read(store_efx_8_Banco[4]);
  uint16_t efx6 = EEPROM.read(store_efx_8_Banco[5]);
  uint16_t efx7 = EEPROM.read(store_efx_8_Banco[6]);
  uint16_t efx8 = EEPROM.read(store_efx_8_Banco[7]);

  estado_efx[0] = EEPROM.read(ccEfx_AS2_state[0]);
  estado_efx[1] = EEPROM.read(ccEfx_AS2_state[1]);
  estado_efx[2] = EEPROM.read(ccEfx_AS2_state[2]);
  estado_efx[3] = EEPROM.read(ccEfx_AS2_state[3]);
  estado_efx[4] = EEPROM.read(ccEfx_AS2_state[4]);
  estado_efx[5] = EEPROM.read(ccEfx_AS2_state[5]);
  estado_efx[6] = EEPROM.read(ccEfx_AS2_state[6]);
  estado_efx[7] = EEPROM.read(ccEfx_AS2_state[7]);


  //1
  if (estado_efx[0] == 1) {
    midiCtrlChange(efx1, 127);
    tft.fillCircle(60, 135, 6, ST77XX_GREEN);
    ledGreenOn(0, 255);
  } else {
    midiCtrlChange(efx1, 0);
    tft.fillCircle(60, 135, 6, ST77XX_BLUE);
    ledRedOn(0, 0);
  }
  //2
  if (estado_efx[1] == 1) {
    midiCtrlChange(efx2, 127);
    tft.fillCircle(110, 135, 6, ST77XX_GREEN);
    ledGreenOn(1, 255);
  } else {
    midiCtrlChange(efx2, 0);
    tft.fillCircle(110, 135, 6, ST77XX_BLUE);
    ledRedOn(1, 0);
  }
  //3
  if (estado_efx[2] == 1) {
    midiCtrlChange(efx3, 127);
    tft.fillCircle(160, 135, 6, ST77XX_GREEN);
    ledGreenOn(2, 255);
  } else {
    midiCtrlChange(efx3, 0);
    tft.fillCircle(160, 135, 6, ST77XX_BLUE);
    ledRedOn(2, 0);
  }
  //4
  if (estado_efx[3] == 1) {
    midiCtrlChange(efx4, 127);
    tft.fillCircle(210, 135, 6, ST77XX_GREEN);
    ledGreenOn(3, 255);
  } else {
    midiCtrlChange(efx4, 0);
    tft.fillCircle(210, 135, 6, ST77XX_BLUE);
    ledRedOn(3, 0);
  }
  //5
  if (estado_efx[4] == 1) {
    midiCtrlChange(efx5, 127);
    tft.fillCircle(260, 135, 6, ST77XX_GREEN);
    ledGreenOn(4, 255);
  } else {
    midiCtrlChange(efx5, 0);
    tft.fillCircle(260, 135, 6, ST77XX_BLUE);
    ledRedOn(4, 0);
  }
  //6
  if (estado_efx[5] == 1) {
    midiCtrlChange(efx6, 127);
    tft.fillCircle(100, 55, 6, ST77XX_GREEN);
    ledGreenOn(5, 255);
  } else {
    midiCtrlChange(efx6, 0);
    tft.fillCircle(100, 55, 6, ST77XX_BLUE);
    ledRedOn(5, 0);
  }
  //7

  if (estado_efx[6] == 1) {
    midiCtrlChange(efx7, 127);
    tft.fillCircle(160, 55, 6, ST77XX_GREEN);
    ledGreenOn(6, 255);
  } else {
    midiCtrlChange(efx7, 0);
    tft.fillCircle(160, 55, 6, ST77XX_BLUE);
    ledRedOn(6, 0);
  }

  //8
  if (estado_efx[7] == 1) {
    midiCtrlChange(efx8, 127);
    tft.fillCircle(220, 55, 6, ST77XX_GREEN);
    ledGreenOn(7, 255);
  } else {
    midiCtrlChange(efx8, 0);
    tft.fillCircle(220, 55, 6, ST77XX_BLUE);
    ledRedOn(7, 0);
  }
}
void efx_in() {
  if (foot_4 == 2) {
    tft.fillScreen(ST77XX_BLUE);
    Modo = MODO_EFX;
    // escreverPreset(1, 3, 20);
    midiCtrlChange(Patch_Stomp, CC_on);
    print_pedals_3_5();
    efx_state_eeprom_Pedal_8();
  }
}

void exit_efx() {
  if (foot_4 == 2) {
    tft.fillScreen(ST77XX_BLUE);
    midiCtrlChange(Patch_Stomp, CC_off);
    modo_init();
  }
}