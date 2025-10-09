void bancoA_AM() {
  // Array para armazenar os valores de 'reading'
  int readings[] = { foot_1, foot_2, foot_3, foot_4, foot_5, foot_6, foot_7, foot_8 };

  // Loop para processar cada índice
  tapT = EEPROM.read(storeTap);
  Modo_Tap = 0;  //EEPROM.read(store_Modo_Tap);
  tap_cenas_SW8();
  if (tapT == 0) {
    for (int i = 0; i < 8; i++) {
      if (readings[i] == 1) {
        // Lê o preset correspondente
        int preset = EEPROM.read(AS2_A[i]);
        MSB_A = EEPROM.read(store_bank_MSB_A[i]);
        Preset = preset;
        // Envia o comando MIDI, escreve no display e controla o LED
        midiCtrlChange(0, MSB_A);
        midiProgChange(preset);
        // BLEMidiClient.programChange(0, preset);
        imprimirLetra(myStrings[0][i], ICE_WHITE);
        apagaLed();
        setPixelColor(i, cores[0]);
        ultimo_preset = Preset;
        updateEeprom(store_ultimo_preset, ultimo_preset);
      }
    }

  } else if (tapT == 1) {
    tapPreset();
    for (int i = 0; i < 7; i++) {
      if (readings[i] == 1) {
        int preset = EEPROM.read(AS2_A[i]);
        MSB_A = EEPROM.read(store_bank_MSB_A[i]);
        Preset = preset;
        // Envia o comando MIDI, escreve no display e controla o LED
        midiCtrlChange(0, MSB_A);
        midiProgChange(preset);
        // BLEMidiClient.programChange(0, preset);
        imprimirLetra(myStrings[0][i], ICE_WHITE);
        apagaLed();
        setPixelColor(i, cores[0]);
        ultimo_preset = Preset;
        updateEeprom(store_ultimo_preset, ultimo_preset);
      }
    }

  } else if (tapT == 2) {
     print_cena();
    for (int i = 0; i < 5; i++) {
      if (readings[i] == 1) {
        int preset = EEPROM.read(AS2_A[i]);
        MSB_A = EEPROM.read(store_bank_MSB_A[i]);
        Preset = preset;
        // Envia o comando MIDI, escreve no display e controla o LED
        midiCtrlChange(0, MSB_A);
        midiProgChange(preset);
        // BLEMidiClient.programChange(0, preset);
        imprimirLetra(myStrings[0][i], ICE_WHITE);
        apagaLed();
        setPixelColor(i, cores[0]);
        prit_cena_1();
        ultimo_preset = Preset;
        updateEeprom(store_ultimo_preset, ultimo_preset);
      }
    }
  }
}
void bancoB_AM() {
  // Array para armazenar os valores de 'reading'
  int readings[] = { foot_1, foot_2, foot_3, foot_4, foot_5, foot_6, foot_7, foot_8 };

  // Loop para processar cada índice
  tapT = EEPROM.read(storeTap);
  Modo_Tap = 0;  //EEPROM.read(store_Modo_Tap);
  if (tapT == 0) {
    for (int i = 0; i < 8; i++) {
      if (readings[i] == 1) {
        // Lê o preset correspondente
        int preset = EEPROM.read(AS2_B[i]);
        MSB_B = EEPROM.read(store_bank_MSB_B[i]);
        Preset = preset;
        // Envia o comando MIDI, escreve no display e controla o LED
        midiCtrlChange(0, MSB_B);
        midiProgChange(preset);
        imprimirLetra(myStrings[1][i], ICE_WHITE);
        apagaLed();
        setPixelColor(i, cores[1]);
        ultimo_preset = Preset;
        updateEeprom(store_ultimo_preset, ultimo_preset);
      }
    }
  } else if (tapT == 1) {
    tapPreset();
    for (int i = 0; i < 7; i++) {
      if (readings[i] == 1) {
        // Lê o preset correspondente
        int preset = EEPROM.read(AS2_B[i]);
        MSB_B = EEPROM.read(store_bank_MSB_B[i]);
        Preset = preset;
        // Envia o comando MIDI, escreve no display e controla o LED
        midiCtrlChange(0, MSB_B);
        midiProgChange(preset);
        imprimirLetra(myStrings[1][i], ICE_WHITE);
        apagaLed();
        setPixelColor(i, cores[1]);
        ultimo_preset = Preset;
        updateEeprom(store_ultimo_preset, ultimo_preset);
      }
    }
  }
}
void bancoC_AM() {
  // Array para armazenar os valores de 'reading'
  int readings[] = { foot_1, foot_2, foot_3, foot_4, foot_5, foot_6, foot_7, foot_8 };

  // Loop para processar cada índice
  tapT = EEPROM.read(storeTap);
  Modo_Tap = 0;  //EEPROM.read(store_Modo_Tap);
  if (tapT == 0) {
    for (int i = 0; i < 8; i++) {
      if (readings[i] == 1) {
        // Lê o preset correspondente
        int preset = EEPROM.read(AS2_C[i]);
        MSB_C = EEPROM.read(store_bank_MSB_C[i]);
        Preset = preset;
        // Envia o comando MIDI, escreve no display e controla o LED
        midiCtrlChange(0, MSB_C);
        midiProgChange(preset);
        imprimirLetra(myStrings[2][i], ICE_WHITE);
        apagaLed();
        setPixelColor(i, cores[2]);
        ultimo_preset = Preset;
        updateEeprom(store_ultimo_preset, ultimo_preset);
      }
    }
  } else if (tapT == 1) {
    tapPreset();
    for (int i = 0; i < 7; i++) {
      if (readings[i] == 1) {
        // Lê o preset correspondente
        int preset = EEPROM.read(AS2_C[i]);
        MSB_C = EEPROM.read(store_bank_MSB_C[i]);
        Preset = preset;
        // Envia o comando MIDI, escreve no display e controla o LED
        midiCtrlChange(0, MSB_C);
        midiProgChange(preset);
        imprimirLetra(myStrings[2][i], ICE_WHITE);
        apagaLed();
        setPixelColor(i, cores[2]);
        ultimo_preset = Preset;
        updateEeprom(store_ultimo_preset, ultimo_preset);
      }
    }
  } else if (tapT == 2) {
  }
}

void tank_G() {
  if (foot_2 == 1) {
    currentPreset++;
    if (currentPreset > 'D') {  // Ao atingir 'D', muda para o próximo programa
      currentPreset = 'A';
      currentProgram++;
      if (currentProgram > 9) {  // Retorna ao P1 após P9-D
        currentProgram = 1;
      }
    }
    // Exibe e envia o preset atual
    savePresetToEEPROM();
    updatePresetDisplay(currentProgram, currentPreset);
    sendMidi(currentProgram, currentPreset);
  }

  if (foot_1 == 1) {
    currentPreset--;            // Diminui o preset atual
    if (currentPreset < 'A') {  // Se abaixo de 'A', muda para o último preset do programa anterior
      currentPreset = 'D';
      currentProgram--;
      if (currentProgram < 1) {  // Se abaixo de P1, retorna ao P9
        currentProgram = 9;
      }
    }
    // Exibe e envia o preset atual
    savePresetToEEPROM();
    updatePresetDisplay(currentProgram, currentPreset);
    sendMidi(currentProgram, currentPreset);
  }
}