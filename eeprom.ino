// Função para salvar uma string na EEPROM
void saveStringToEEPROM(const char *str) {
  for (int i = 0; i < MAX_NAME_LENGTH; i++) {
    if (i < strlen(str)) {
      EEPROM.write(DEVICE_NAME_ADDR + i, str[i]);
    } else {
      EEPROM.write(DEVICE_NAME_ADDR + i, 0);  // Preenche com nulo
    }
  }
  EEPROM.commit();  // Salva os dados na EEPROM
}

// Função para ler uma string da EEPROM
String readStringFromEEPROM() {
  char buffer[MAX_NAME_LENGTH];
  for (int i = 0; i < MAX_NAME_LENGTH; i++) {
    buffer[i] = EEPROM.read(DEVICE_NAME_ADDR + i);
  }
  return String(buffer);
}


