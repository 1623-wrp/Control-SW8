void seleciona_preset() {

  if (foot_5 == 1) {
    Preset = (Preset - 1 + 128) % 128;  // Para lidar com decremento abaixo de zero
    midiProgChange(Preset);
    screnPreset_Edit("PROGRAMA", Preset);
  }

  if (foot_6 == 1) {
    Preset = (Preset + 1) % 128;
    midiProgChange(Preset);
    screnPreset_Edit("PROGRAMA", Preset);
  }
  updateEeprom(storePT_ampero, Preset);
}

void editProgram_Ampero() {
  if (foot_4 == 1) {
    bank_Ampero++;
    if (bank_Ampero > 2)
      bank_Ampero = 0;
    switch (bank_Ampero) {
      case 0:

        //  Preset = EEPROM.read(store_msb_edit);
        apagaLed();
        screnPreset_Edit("PROGRAMA", Preset);
        print_bank_color(texto[0], texto[1], texto[2], 2, 1, 1);
        tft.setCursor(15, 55);
        tft.setTextSize(2);
        tft.print(F("BANCO A"));
        break;
      case 1:

        //        Preset = EEPROM.read(store_msb_edit);
        apagaLed();
        screnPreset_Edit("PROGRAMA", Preset);
        print_bank_color(texto[0], texto[1], texto[2], 1, 2, 1);
        tft.setCursor(15, 100);
        tft.setTextSize(2);
        tft.print(F("BANCO B"));
        break;
      case 2:

        //        Preset = EEPROM.read(store_msb_edit);
        apagaLed();
        screnPreset_Edit("PROGRAMA", Preset);
        print_bank_color(texto[0], texto[1], texto[2], 1, 1, 2);
        tft.setCursor(15, 135);
        tft.setTextSize(2);
        tft.print(F("BANCO C"));
        break;
    }
  }
  if (bank_Ampero == 0) {
    print_bank_color(texto[0], texto[1], texto[2], 2, 1, 1);
    up_down_msb(Preset);
    seleciona_preset();

    if (foot_1 == 2) {
      updateEeprom(store_bank_MSB_A[0], msb);
      updateEeprom(AS2_A[0], Preset);

      ledRedOn(0, 255);
    }
    if (foot_2 == 2) {
      updateEeprom(store_bank_MSB_A[1], msb);
      updateEeprom(AS2_A[1], Preset);

      ledRedOn(1, 255);
    }
    if (foot_3 == 2) {
      updateEeprom(store_bank_MSB_A[2], msb);
      updateEeprom(AS2_A[2], Preset);

      ledRedOn(2, 255);
    }
    if (foot_4 == 2) {
      updateEeprom(store_bank_MSB_A[3], msb);
      updateEeprom(AS2_A[3], Preset);

      ledRedOn(3, 255);
    }
    if (foot_5 == 2) {
      updateEeprom(store_bank_MSB_A[4], msb);
      updateEeprom(AS2_A[4], Preset);

      ledRedOn(4, 255);
    }
    if (foot_6 == 2) {
      updateEeprom(store_bank_MSB_A[5], msb);
      updateEeprom(AS2_A[5], Preset);

      ledRedOn(5, 255);
    }
    if (foot_7 == 2) {
      updateEeprom(store_bank_MSB_A[6], msb);
      updateEeprom(AS2_A[6], Preset);

      ledRedOn(6, 255);
    }
    if (foot_8 == 2) {
      updateEeprom(store_bank_MSB_A[7], msb);
      updateEeprom(AS2_A[7], Preset);

      ledRedOn(7, 255);
    }


  } else if (bank_Ampero == 1) {
    print_bank_color(texto[0], texto[1], texto[2], 1, 2, 1);
    up_down_msb(Preset);
    seleciona_preset();

    if (foot_1 == 2) {
      updateEeprom(store_bank_MSB_B[0], msb);
      updateEeprom(AS2_B[0], Preset);
      ledGreenOn(0, 255);
    }
    if (foot_2 == 2) {
      updateEeprom(store_bank_MSB_B[1], msb);
      updateEeprom(AS2_B[1], Preset);
      ledGreenOn(1, 255);
    }
    if (foot_3 == 2) {
      updateEeprom(store_bank_MSB_B[2], msb);
      updateEeprom(AS2_B[2], Preset);
      ledGreenOn(2, 255);
    }
    if (foot_4 == 2) {
      updateEeprom(store_bank_MSB_B[3], msb);
      updateEeprom(AS2_B[3], Preset);
      ledGreenOn(3, 255);
    }
    if (foot_5 == 2) {
      updateEeprom(store_bank_MSB_B[4], msb);
      updateEeprom(AS2_B[4], Preset);
      ledGreenOn(4, 255);
    }
    if (foot_6 == 2) {
      updateEeprom(store_bank_MSB_B[5], msb);
      updateEeprom(AS2_B[5], Preset);
      ledGreenOn(5, 255);
    }
    if (foot_7 == 2) {
      updateEeprom(store_bank_MSB_B[6], msb);
      updateEeprom(AS2_B[6], Preset);
      ledGreenOn(6, 255);
    }
    if (foot_8 == 2) {
      updateEeprom(store_bank_MSB_B[7], msb);
      updateEeprom(AS2_B[7], Preset);
      ledGreenOn(7, 255);
    }

  }

  else if (bank_Ampero == 2) {
    print_bank_color(texto[0], texto[1], texto[2], 1, 1, 2);
    up_down_msb(Preset);
    seleciona_preset();

    if (foot_1 == 2) {
      updateEeprom(store_bank_MSB_C[0], msb);
      updateEeprom(AS2_C[0], Preset);
      ledBlueOn(0, 255);
    }
    if (foot_2 == 2) {
      updateEeprom(store_bank_MSB_C[1], msb);
      updateEeprom(AS2_C[1], Preset);
      ledBlueOn(1, 255);
    }
    if (foot_3 == 2) {
      updateEeprom(store_bank_MSB_C[2], msb);
      updateEeprom(AS2_C[2], Preset);
      ledBlueOn(2, 255);
    }
    if (foot_4 == 2) {
      updateEeprom(store_bank_MSB_C[3], msb);
      updateEeprom(AS2_C[3], Preset);
      ledBlueOn(3, 255);
    }
    if (foot_5 == 2) {
      updateEeprom(store_bank_MSB_C[4], msb);
      updateEeprom(AS2_C[4], Preset);
      ledBlueOn(4, 255);
    }
    if (foot_6 == 2) {
      updateEeprom(store_bank_MSB_C[5], msb);
      updateEeprom(AS2_C[5], Preset);
      ledBlueOn(5, 255);
    }
    if (foot_7 == 2) {
      updateEeprom(store_bank_MSB_C[6], msb);
      updateEeprom(AS2_C[6], Preset);
      ledBlueOn(6, 255);
    }
    if (foot_8 == 2) {
      updateEeprom(store_bank_MSB_C[7], msb);
      updateEeprom(AS2_C[7], Preset);
      ledBlueOn(7, 255);
    }
  }
}

void up_down_msb(int pst) {
  if (foot_3 == 1) {
    msb++;
    if (msb > 2) {
      msb = 0;
    }
    updateEeprom(store_CC_ampero_MSB, msb);
    midiCtrlChange(0, msb);
    midiProgChange(pst);
    tft.setTextSize(2);
    tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
    tft.setCursor(295, 20);
    tft.print(msb);
  }
}
void save_efx() {
  select_efx();
}
void select_efx() {
  int Ctrl = 0;
  /* if (foot_5 == 1) {

    {
      control_efx++;
      if (control_efx > 1) {
        control_efx = 0;
      }
    }
    switch (control_efx) {
      case 0:
        tft.setTextSize(2);
        tft.fillScreen(ST77XX_BLUE);
        tft.setCursor(15, 20);
        tft.print(F("EFX"));
        screenEFX_edit(blocosEfx_AS2[efecct], ccEfx_AS2[efecct]);
        screen_efx_edit();
        print_bank_color(texto[3], texto[4], texto[5], 2, 1, 1);
        break;
      case 1:

        tft.setTextSize(2);
        tft.fillScreen(ST77XX_BLUE);
        screnn_preset_Edit();
        tft.setCursor(15, 20);
        tft.print(F("CC#"));
        // screenEFX_edit(blocosEfx_AS2[efecct], ccEfx_AS2[efecct]);
        //screen_efx_edit();
        print_bank_color(texto[3], texto[4], texto[6], 2, 1, 1);
        control = EEPROM.read(store_control);
        valor = EEPROM.read(store_valor);
        tft.setTextColor(ST77XX_RED);
        tft.setTextSize(2);
        tft.setCursor(180, 20);
        tft.print("C ");
        tft.print(control);
        tft.fillRect(245, 15, 65, 30, ST77XX_BLUE);
        tft.setTextColor(ST77XX_WHITE);
        tft.setTextSize(2);
        tft.setCursor(250, 20);
        tft.print("V ");
        tft.print(valor);
        break;
    }
  }*/


  if (control_efx == 0) {
    if (foot_2 == 1) {
      efx++;
      if (efx > 1) {
        efx = 0;
      }
      switch (efx) {
        case 0:
          apagaLed();
          screenEFX_edit(blocosEfx_AS2[efecct], ccEfx_AS2[efecct]);
          print_bank_color(texto[3], texto[4], texto[5], 2, 1, 1);
          break;
        case 1:
          apagaLed();
          screenEFX_edit(blocosEfx_AS2[efecct], ccEfx_AS2[efecct]);
          print_bank_color(texto[3], texto[4], texto[5], 1, 2, 1);
          break;
      }
    }
    if (foot_5 == 1 && efecct <= 11) {
      efecct++;
      updateEeprom(storeEF_ampero, efecct);
      if (efecct > 7) {
        efecct = 0;
      }
      //midiCtrlChange(ccEfx[efecct], 127);
      screenEFX_edit(blocosEfx_AS2[efecct], ccEfx_AS2[efecct]);
    }

    if (foot_4 == 1) {
      efecct--;
      updateEeprom(storeEF_ampero, efecct);
      if (efecct < 0) {
        efecct = 7;
      }
      //midiCtrlChange(ccEfx[efecct], 127);
      screenEFX_edit(blocosEfx_AS2[efecct], ccEfx_AS2[efecct]);
    }

    if (foot_1 == 2) {
      updateEeprom(store_efx_8_Banco[0], ccEfx_AS2[efecct]);
      ledBlueOn(0, 255);
    }
    if (foot_2 == 2) {
      updateEeprom(store_efx_8_Banco[1], ccEfx_AS2[efecct]);
      ledBlueOn(1, 255);
    }
    if (foot_3 == 2) {
      updateEeprom(store_efx_8_Banco[2], ccEfx_AS2[efecct]);
      ledBlueOn(2, 255);
    }
    if (foot_4 == 2) {
      updateEeprom(store_efx_8_Banco[3], ccEfx_AS2[efecct]);
      ledBlueOn(3, 255);
    }
    if (foot_5 == 2) {
      updateEeprom(store_efx_8_Banco[4], ccEfx_AS2[efecct]);
      ledBlueOn(4, 255);
    }
    if (foot_6 == 2) {
      updateEeprom(store_efx_8_Banco[5], ccEfx_AS2[efecct]);
      ledBlueOn(5, 255);
    }
    if (foot_7 == 2) {
      updateEeprom(store_efx_8_Banco[6], ccEfx_AS2[efecct]);
      ledBlueOn(6, 255);
    }
    if (foot_8 == 2) {
      updateEeprom(store_efx_8_Banco[7], ccEfx_AS2[efecct]);
      ledBlueOn(7, 255);
    }

    if (foot_6 == 1) {
      estado_efx[0] = !estado_efx[0];
      if (foot_6 == 1 && estado_efx[0] == 1) {
        midiCtrlChange(ccEfx_AS2[efecct], 127);
        tft.setTextColor(ST77XX_YELLOW, ST77XX_BLUE);
        tft.setFont();
        tft.setCursor(15, 135);
        tft.setTextColor(ST77XX_GREEN);
        tft.setTextSize(2);
        tft.print(F("TESTE"));
        ledWitheOn(5, 255);
      }
      if (foot_6 == 1 && estado_efx[0] == 0) {
        midiCtrlChange(ccEfx_AS2[efecct], 0);
        tft.setTextColor(ST77XX_YELLOW, ST77XX_BLUE);
        tft.setFont();
        tft.setCursor(15, 135);
        tft.setTextColor(ST77XX_RED);
        tft.setTextSize(2);
        tft.print(F("TESTE"));
        apagaLed();
      }
    }
  } /*else if (control_efx == 1) {

    if (foot_2 == 1) {
      cc_val++;
      if (cc_val > 1) {
        cc_val = 0;
      }

      switch (cc_val) {
        case 0:
          control = EEPROM.read(store_control);
          valor = EEPROM.read(store_valor);
          tft.setTextColor(ST77XX_RED);
          tft.setTextSize(2);
          tft.setCursor(180, 20);
          tft.print("C ");
          tft.print(control);
          tft.fillRect(245, 15, 65, 30, ST77XX_BLUE);
          tft.setTextColor(ST77XX_WHITE);
          tft.setTextSize(2);
          tft.setCursor(250, 20);
          tft.print("V ");
          tft.print(valor);
          break;
        case 1:
          control = EEPROM.read(store_control);
          valor = EEPROM.read(store_valor);
          tft.setTextColor(ST77XX_RED);
          tft.setTextSize(2);
          tft.setCursor(250, 20);
          tft.print("V ");
          tft.print(valor);
          tft.fillRect(180, 15, 65, 30, ST77XX_BLUE);
          tft.setTextColor(ST77XX_WHITE);
          tft.setTextSize(2);
          tft.setCursor(180, 20);
          tft.print("C ");
          tft.print(control);
          break;
      }
    }
    if (cc_val == 0) {
      if (foot_4 == 1) {
        tft.fillRect(190, 15, 50, 30, ST77XX_BLUE);
        tft.setTextColor(ST77XX_RED);
        tft.setTextSize(2);
        tft.setCursor(180, 20);
        tft.print("C ");
        tft.print(midiValue);
        increaseMidiValue();
        updateEeprom(store_control, midiValue);
      }
      if (foot_3 == 1) {
        tft.fillRect(190, 15, 50, 30, ST77XX_BLUE);
        tft.setTextColor(ST77XX_RED);
        tft.setTextSize(2);
        tft.setCursor(180, 20);
        tft.print("C ");
        tft.print(midiValue);
        decreaseMidiValue();
        updateEeprom(store_control, midiValue);
      }
    }

    else if (cc_val == 1) {
      if (foot_4 == 1) {
        tft.fillRect(250, 15, 60, 30, ST77XX_BLUE);
        tft.setTextColor(ST77XX_RED);
        tft.setTextSize(2);
        tft.setCursor(250, 20);
        tft.print("V ");
        tft.print(midiValue);
        increaseMidiValue();
        updateEeprom(store_valor, midiValue);
      }
      if (foot_3 == 1) {
        tft.fillRect(250, 15, 60, 30, ST77XX_BLUE);
        tft.setTextColor(ST77XX_RED);
        tft.setTextSize(2);
        tft.setCursor(250, 20);
        tft.print("V ");
        tft.print(midiValue);
        decreaseMidiValue();
        updateEeprom(store_valor, midiValue);
      }
    }
  }*/
}

void update() {
  if (foot_6 == 2) {
    tft.fillScreen(ST77XX_WHITE);
    tft.setFont();
    tft.setCursor(50, 10);
    tft.setTextSize(2);
    tft.print("Conect");
    tft.setCursor(10, 50);
    tft.setTextSize(2);
    tft.print("Wifi_Manager");
    tft.setCursor(10, 100);
    tft.setTextSize(2);
    tft.print("192.168.4.1");
    blinkWhite();
    delay(5000);
    tft.fillScreen(ST77XX_BLUE);
    //tft.drawBitmap(15, 0, myWifi, 128, 160, ST77XX_WHITE);
    tft.setTextColor(ST77XX_RED);
    tft.setCursor(120, 55);
    tft.setTextSize(3);
    delay(1000);
    //Select_AP();
    enableUpdateMode();
  }
}

void reset_global() {
  if (foot_4 == 2) {
    apagaLed();
    clear_memo();
    //init_GLOBAL_MODE();
  }
}

void exit() {
  if (foot_2 == 2) {
    Modo = EEPROM.read(storeModo);

    if (Modo == MODO_BANCO) {
      load_bancos();
    }
    if (Modo == MODO_PRESET) {
      tft.fillRoundRect(3, 100, 320, 75, 5, ST77XX_BLUE);
      Preset = EEPROM.read(store_ultimo_preset);
      midiProgChange(Preset);
      showOnDisplay(Preset);
      //print_cena();
      load_modos();

      // modo_cenas_efx();
    }
  }
}