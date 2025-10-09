// Function to draw a camera (rectangle with circle inside)
void drawPedal(int x, int y, int rectWidth, int rectHeight, int circleRadius) {
  // Draw rectangle
  tft.drawRect(x, y, rectWidth, rectHeight, LIGHT_RED);
  //tft.fillRoundRect(x, y, rectWidth, rectHeight, 5, ST7735_WHITE);

  // Draw circle
  int circleX = x + rectWidth / 2;
  int circleY = y + rectHeight / 2;
  // tft.fillCircle(circleX, circleY, circleRadius, ST7735_WHITE);
  //tft.drawCircle(circleX, circleY, circleRadius, GRAY_COLOR);
}

// Function to draw a camera (rectangle with circle inside)
void drawCamera(int x, int y, int rectWidth, int rectHeight, int circleRadius) {
  // Draw rectangle
  tft.drawRect(x, y, rectWidth, rectHeight, BEIGE_COLOR);
  //tft.fillRoundRect(x, y, rectWidth, rectHeight, 5, ST7735_WHITE);

  // Draw circle
  int circleX = x + rectWidth / 2;
  int circleY = y + rectHeight / 2;
  // tft.fillCircle(circleX, circleY, circleRadius, ST7735_WHITE);
  tft.drawCircle(circleX, circleY, circleRadius, GRAY_COLOR);
  //tft.drawCircle(15, 70, 10, ST77XX_WHITE);
}
void print_pedal_3() {
  // Dimensões ajustadas do pedal
  int pedalWidth = 35;
  int pedalHeight = 50;
  int pedalSpacing = 40;  // Espaçamento entre os pedais

  // Calcule a posição inicial para centralizar os pedais em 320 pixels
  int xOffset = (320 - (3 * pedalWidth + 2 * pedalSpacing)) / 2;

  // Pedal 1
  int x1 = xOffset;  // Começa no deslocamento calculado
  drawPedal(x1, 115, pedalWidth, pedalHeight, 8);
  tft.drawCircle(x1 + 7, 122, 4, ST77XX_WHITE);               // Círculo superior esquerdo
  tft.drawCircle(x1 + pedalWidth - 7, 122, 4, ST77XX_WHITE);  // Círculo superior direito
  tft.drawCircle(x1 + pedalWidth / 2, 132, 4, ST77XX_WHITE);  // Círculo central superior
  tft.drawCircle(x1 + pedalWidth / 2, 153, 8, ST77XX_WHITE);  // Círculo maior centralizado na parte inferior

  // Pedal 2
  int x2 = x1 + pedalWidth + pedalSpacing;
  drawPedal(x2, 115, pedalWidth, pedalHeight, 8);
  tft.drawCircle(x2 + 7, 122, 4, ST77XX_WHITE);               // Círculo superior esquerdo
  tft.drawCircle(x2 + pedalWidth - 7, 122, 4, ST77XX_WHITE);  // Círculo superior direito
  tft.drawCircle(x2 + pedalWidth / 2, 132, 4, ST77XX_WHITE);  // Círculo central superior
  tft.drawCircle(x2 + pedalWidth / 2, 153, 8, ST77XX_WHITE);  // Círculo maior centralizado na parte inferior

  // Pedal 3
  int x3 = x2 + pedalWidth + pedalSpacing;
  drawPedal(x3, 115, pedalWidth, pedalHeight, 8);
  tft.drawCircle(x3 + 7, 122, 4, ST77XX_WHITE);               // Círculo superior esquerdo
  tft.drawCircle(x3 + pedalWidth - 7, 122, 4, ST77XX_WHITE);  // Círculo superior direito
  tft.drawCircle(x3 + pedalWidth / 2, 132, 4, ST77XX_WHITE);  // Círculo central superior
  tft.drawCircle(x3 + pedalWidth / 2, 153, 8, ST77XX_WHITE);  // Círculo maior centralizado na parte inferior
}

void print_pedals_3_5() {
  int pedalWidth = 40;
  int pedalHeight = 50;
  int spacingTop = 20;
  int spacingBottom = 10;

  int screenWidth = 320;
  int topY = 20;
  int bottomY = 100;

  // --- Linha superior: 3 pedais centralizados ---
  int totalTopWidth = 3 * pedalWidth + 2 * spacingTop;
  int startXTop = (screenWidth - totalTopWidth) / 2;

  for (int i = 0; i < 3; i++) {
    int x = startXTop + i * (pedalWidth + spacingTop);
    drawPedal(x, topY, pedalWidth, pedalHeight, 8);
    // Elementos decorativos
    tft.drawCircle(x + 8, topY + 12, 3, ST77XX_WHITE);
    tft.drawCircle(x + pedalWidth - 8, topY + 12, 3, ST77XX_WHITE);
    tft.drawCircle(x + pedalWidth / 2, topY + 18, 3, ST77XX_WHITE);
    tft.drawCircle(x + pedalWidth / 2, topY + pedalHeight - 15, 8, ST77XX_WHITE);
  }

  // --- Linha inferior: 5 pedais igualmente espaçados ---
  int totalBottomWidth = 5 * pedalWidth + 4 * spacingBottom;
  int startXBottom = (screenWidth - totalBottomWidth) / 2;

  for (int i = 0; i < 5; i++) {
    int x = startXBottom + i * (pedalWidth + spacingBottom);
    drawPedal(x, bottomY, pedalWidth, pedalHeight, 8);
    // Elementos decorativos
    tft.drawCircle(x + 8, bottomY + 12, 3, ST77XX_WHITE);
    tft.drawCircle(x + pedalWidth - 8, bottomY + 12, 3, ST77XX_WHITE);
    tft.drawCircle(x + pedalWidth / 2, bottomY + 18, 3, ST77XX_WHITE);
    tft.drawCircle(x + pedalWidth / 2, bottomY + pedalHeight - 15, 8, ST77XX_WHITE);
  }
}


void print_pedal_6() {
  // Novas dimensões do pedal
  int pedalWidth = 35;
  int pedalHeight = 50;
  int pedalSpacing = 20;  // Espaçamento ajustado para pedais maiores
  int y = 115;            // Posição Y dos pedais

  // Calcule a largura total necessária para os seis pedais e cinco espaçamentos
  int totalWidth = 6 * pedalWidth + 5 * pedalSpacing;

  // Ponto inicial no eixo X para centralizar os pedais na tela de 320 pixels
  int startX = (320 - totalWidth) / 2;

  // Desenha cada pedal com as novas coordenadas centralizadas e maiores
  for (int i = 0; i < 6; i++) {
    int x = startX + i * (pedalWidth + pedalSpacing);

    // Desenha o pedal maior
    drawPedal(x, y, pedalWidth, pedalHeight, 8);

    // Desenha círculos decorativos maiores e mais centralizados
    tft.drawCircle(x + 8, y + 12, 3, ST77XX_WHITE);                             // Círculo superior esquerdo
    tft.drawCircle(x + pedalWidth - 8, y + 12, 3, ST77XX_WHITE);                // Círculo superior direito
    tft.drawCircle(x + pedalWidth / 2, y + 18, 3, ST77XX_WHITE);                // Círculo central superior
    tft.drawCircle(x + pedalWidth / 2, y + pedalHeight - 15, 8, ST77XX_WHITE);  // Círculo maior centralizado na parte inferior
  }
}
void print_cena() {
  control_cenas();
  print_camera_3();
  //print_cena_FS();
}

void print_camera_3() {
  // Calcule a posição inicial para centralizar as câmeras em uma tela de 320 pixels
  int xOffset = (320 - (3 * 40 + 2 * 30)) / 2;  // 35 é a largura da câmera, 15 é o espaço entre as câmeras

  // Câmera 1
  int x1 = xOffset;  // Posição inicial no centro da tela
  drawCamera(x1, 145, 45, 25, 8);

  // Câmera 2
  int x2 = x1 + 40 + 30;  // 35 é a largura da câmera, 15 é o espaço entre elas
  drawCamera(x2, 145, 45, 25, 8);

  // Câmera 3
  int x3 = x2 + 40 + 30;  // Mesma lógica para espaçamento
  drawCamera(x3, 145, 45, 25, 8);
}


void print_cena_FS() {
  tft.setFont();
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(75, 110);
  tft.print(F("CENA 1"));
  tft.setCursor(145, 110);
  tft.print(F("CENA 2"));
  tft.setCursor(215, 110);
  tft.print(F("CENA 3"));

  /*tft.setCursor(5, 85);
  tft.print(F("FS 1"));
  tft.setCursor(70, 85);
  tft.print(F("FS 2"));
  tft.setCursor(130, 85);
  tft.print(F("FS 3"));*/
}

void control_cenas() {
  // Define as leituras e valores das cenas
  bool foots[] = {
    foot_6,
    foot_7,
    foot_8
  };
  int val_cenas[] = { val_cena[0], val_cena[1], val_cena[2] };

  // Variáveis para armazenar o índice da cena ativa e o estado dos LEDs
  int activeScene = -1;  // Nenhuma cena ativa inicialmente

  // Verifica qual botão foi pressionado (primeira leitura válida define a cena ativa)
  for (int i = 0; i < 3; i++) {
    if (foots[i] == 1) {
      activeScene = i;                        // Define a cena ativa
      midiCtrlChange(cena_CC, val_cenas[i]);  // Envia o comando MIDI correspondente à cena
      break;                                  // Sai do loop após encontrar a cena ativa
    }
  }

  // Atualiza o display e os LEDs apenas se houve mudança de cena
  if (activeScene != -1) {
    // Atualiza as cores dos LEDs e o display de forma otimizada
    setPixelColor(5, activeScene == 0 ? cores[5] : cores[8]);
    setPixelColor(6, activeScene == 1 ? cores[5] : cores[8]);
    setPixelColor(7, activeScene == 2 ? cores[5] : cores[8]);

    // Desenha os círculos nas posições correspondentes
    tft.fillCircle(92, 157, 6, activeScene == 0 ? ICE_WHITE : ST77XX_BLUE);
    tft.fillCircle(162, 157, 6, activeScene == 1 ? ICE_WHITE : ST77XX_BLUE);
    tft.fillCircle(232, 157, 6, activeScene == 2 ? ICE_WHITE : ST77XX_BLUE);
  }
}

void clear_cenas() {
  setPixelColor(5, cores[8]);
  setPixelColor(6, cores[8]);
  setPixelColor(7, cores[8]);

  tft.fillCircle(92, 157, 6, ST77XX_BLUE);
  tft.fillCircle(162, 157, 6, ST77XX_BLUE);
  tft.fillCircle(232, 157, 6, ST77XX_BLUE);
}

void prit_cena_1() {
  clear_cenas();
  print_camera_3();
  midiCtrlChange(Patch_Stomp, CC_on);
  setPixelColor(5, cores[5]);
  tft.fillCircle(92, 157, 6, ST77XX_WHITE);
  midiCtrlChange(cena_CC, val_cena[0]);
}


void modo_cenas_efx() {
  if (foot_4 == 2) {
    modos++;
    if (modos > 2) {
      modos = 0;
    }
    updateEeprom(storeModos, modos);
    apagaLed();
    tft.fillRoundRect(3, 100, 320, 75, 5, ST77XX_BLUE);

    switch (modos) {
      case 0:
        apagaLed();
        clear_cenas();
        print_cena();
        break;
      case 1:
        // apagaLed();
        // efx_state_bank_3();
        print_pedal_3();

        break;
      case 2:
        btEFX__3_5();
        print_pedals_3_5();
        efx_state_eeprom_Pedal_8();
        break;
    }
  }
  if (modos == 0) {
    Preset_UD();
    print_cena();
  } else if (modos == 1) {
    Preset_UD();
    // efx_state_bank_3();
    btEFX_Preset();
    print_pedal_3();
  } else if (modos == 2) {
    btEFX__3_5();
    print_pedals_3_5();
  }
}

void load_modos() {
  modos = EEPROM.read(storeModos);
  tft.fillRoundRect(3, 100, 320, 75, 5, ST77XX_BLUE);
  if (modos == 0) {
    Preset_UD();
    print_cena();
  } else if (modos == 1) {
    Preset_UD();
    btEFX_Preset();
    print_pedal_3();
    //efx_state_bank_3();
  } else if (modos == 2) {
    btEFX__3_5();
    print_pedals_3_5();
    efx_state_eeprom_Pedal_8();
  }
}


void SendMIDITAP_ampero(int bpm) {
  if (bpm >= 40 && bpm <= 127) {
    midiCtrlChange(74, 0);
    midiCtrlChange(75, (uint8_t)(bpm));
  } else if (bpm >= 128 && bpm <= 255) {
    bpm = bpm - 128;
    midiCtrlChange(74, 1);
    midiCtrlChange(75, (uint8_t)(bpm));
  } else if (bpm >= 256 && bpm <= 300) {
    bpm = bpm - 256;
    midiCtrlChange(74, 2);
    midiCtrlChange(75, (uint8_t)(bpm));
  }
}
void updateLED() {
  if (bpmGlobal > 0) {
    if (millis() - lastLEDUpdateTime >= ledBlinkInterval) {
      ledState = !ledState;
      if (ledState) {
        pixels.setPixelColor(7, pixels.Color(255, 255, 255));  // LED vermelho
      } else {
        pixels.setPixelColor(7, pixels.Color(0, 0, 0));  // LED apagado
      }
      pixels.show();
      lastLEDUpdateTime = millis();
    }
  }
}


void updateDisplay_Tap(int bpm) {
  tft.fillRect(160, 150, 40, 25, ST77XX_BLUE);  // Limpa a área onde o BPM será mostrado
  tft.setFont();
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  tft.setTextSize(2);
  tft.setCursor(160, 150);
  tft.print(bpm);
}

void handleGlobalMode() {
  if (millis() - lastMIDISendTime >= MIDI_SEND_INTERVAL) {
    SendMIDITAP_ampero(bpmGlobal);
    lastMIDISendTime = millis();
  }
}

void updateGlobalBPM(int bpm) {
  bpmGlobal = bpm;
  saveBPM(bpmGlobal, EEPROM_ADDR_GLOBAL);
  SendMIDITAP_ampero(bpmGlobal);
}

void tap_GLOBAL() {
  if (foot_8 == 1) {
    unsigned long currentTapTime = millis();
    if (tapIndex == 0 || (currentTapTime - tapTimes[tapIndex - 1]) < TAP_TIMEOUT) {
      tapTimes[tapIndex] = currentTapTime;
      lastTapTime = currentTapTime;
      tapIndex++;
    } else {
      // Reinicia o contador se o tempo entre toques for maior que o TAP_TIMEOUT
      tapIndex = 0;
      tapTimes[tapIndex] = currentTapTime;
      lastTapTime = currentTapTime;
      tapIndex++;
    }

    if (tapIndex == 3) {
      unsigned long interval = (tapTimes[2] - tapTimes[0]) / 2;
      int newBPM = 60000 / interval;  // Calcula o BPM
      // Limita o BPM entre MIN_BPM e MAX_BPM
      newBPM = constrain(newBPM, MIN_BPM, MAX_BPM);

      updateGlobalBPM(newBPM);

      // Atualiza o intervalo de piscar do LED com base no BPM atual
      ledBlinkInterval = calculateBlinkInterval(bpmGlobal);

      // Atualiza o display com o novo BPM
      updateDisplay_Tap(bpmGlobal);

      tapIndex = 0;  // Reseta o índice dos toques
    }

    //delay(200);  // Debounce do botão
  }

  // Verifica se o tempo limite para redefinir os toques foi atingido
  if (tapIndex > 0 && millis() - lastTapTime >= TAP_TIMEOUT) {
    tapIndex = 0;  // Reseta o índice dos toques
  }
}
void tap_SINGLE() {
}

void saveBPM(int bpm, int address) {
  EEPROM.write(address, bpm);
  EEPROM.commit();
}

int readSavedBPM(int address) {
  int savedBPM = EEPROM.read(address);
  return constrain(savedBPM, MIN_BPM, MAX_BPM);  // Garante que o BPM lido está dentro dos limites
}

unsigned long calculateBlinkInterval(int bpm) {
  return (60000 / bpm) / 2;  // Calcula o intervalo de piscar do LED com base no BPM, dividindo por 2 para piscar em cada oitava nota
}
void updateDisplayModo() {
  Modo_Tap = EEPROM.read(store_Modo_Tap);
  tft.setFont();
  tft.setTextSize(1);
  if (Modo_Tap == 0) {
    tft.setCursor(90, 150);
    tft.print("S-BPM:");
  }
  if (Modo_Tap == 1) {
    tft.setCursor(90, 150);
    tft.print("G-BPM:");
  }
}


void tapPreset() {
  Modo_Tap = EEPROM.read(store_Modo_Tap);
  tft.setFont();
  tft.setTextSize(2);
  if (Modo_Tap == 0) {
    tap_GLOBAL();
    updateLED();
    tft.setCursor(90, 150);
    tft.print("S-BPM:");
  }

  else if (Modo_Tap == 1) {
    tap_GLOBAL();
    updateLED();
    handleGlobalMode();
    tft.setCursor(90, 150);
    tft.print("G-BPM:");
  }
}

void tapModo() {
  if (foot_4 == 1) {
    Tap++;
    if (Tap > 1) {
      Tap = 0;
    }
  }
  if (foot_5 == 2) {
    Modo_Tap = 0;
    updateEeprom(store_Modo_Tap, Modo_Tap);
    tft.setTextColor(ST77XX_RED);
    tft.setCursor(20, 50);
    tft.print("Foot 5 - Single ");
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(20, 70);
    tft.print("Foot 6 - Global ");
  }
  if (foot_6 == 2) {
    Modo_Tap = 1;
    updateEeprom(store_Modo_Tap, Modo_Tap);
    tft.setTextColor(ST77XX_RED);
    tft.setCursor(20, 70);
    tft.print("Foot 6 - Global ");
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(20, 50);
    tft.print("Foot 5 - Single ");
  }
}