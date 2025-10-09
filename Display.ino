#define SCREEN_WIDTH 170
#define SCREEN_HEIGHT 320


// Versão do software
#define VERSAO "2.5 S3 ZERO HX"

// Função para obter o número de compilação
String obterNumeroCompilacao() {
  return String(__DATE__) + "\n" + String(__TIME__);
}

void compilacao_num() {
  // Limpa a tela
  tft.setFont(&FreeMonoBoldOblique12pt7b);
  tft.fillScreen(ST77XX_BLUE);
  // Imprime o logotipo do fabricante "W&R MIDI" na tela
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(30, 25);
  tft.println("W&R MIDI");

  // Imprime a versão na tela
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(0, 90);
  tft.println("Versao: " + String(VERSAO));
  tft.println("Data de Compilacao: ");
  tft.println(obterNumeroCompilacao());
  delay(5000);  // aumenta o tempo para 5000 ms
  // Limpa a tela
  tft.fillScreen(ST77XX_BLUE);
}

// Função para mostrar texto no display TFT
void showOnDisplay(int message) {
  tft.fillRoundRect(3, 3, 225, 73, 5, ST77XX_BLUE);

  tft.setFont(&FreeMonoBoldOblique18pt7b);
  // tft.fillScreen(TFT_BLUE);     // Limpa a tela com a cor azul
  tft.setTextColor(ST77XX_WHITE);  // Define a cor do texto como branco
  tft.setTextSize(1);
  tft.setCursor(10, 25);   // Define a posição do cursor
  tft.println("PRESET ");  // Define o tamanho do texto
  tft.setCursor(160, 25);  // Define a posição do cursor
  tft.println(message);
  tft.setCursor(10, 70);  // Define a posição do cursor
  tft.println("MSB ");
  tft.setCursor(90, 75);  // Define a posição do cursor
  tft.println(msb);       // Imprime a mensagem no display
}

void colorEfxOnOff(uint16_t x, uint16_t y, uint16_t color1) {
  tft.fillCircle(x, y, 6, color1);
}

void desenhaUSBC(int centerX, int centerY) {
  int width = 50;              // Largura menor para o retângulo externo
  int height = 20;             // Altura menor para o retângulo externo
  int radius = 8;              // Raio menor para os cantos arredondados
  int barWidth = width * 0.6;  // Barra central proporcional ao retângulo externo
  int barHeight = 4;           // Altura da barra central

  // Desenha o contorno externo do símbolo USB-C
  tft.fillRoundRect(centerX - width / 2, centerY - height / 2, width, height, radius, ST77XX_BLACK);

  // Desenha a barra central (linha horizontal no meio)
  tft.fillRect(centerX - barWidth / 2, centerY - barHeight / 2, barWidth, barHeight, ST77XX_WHITE);
}

void desenharCadeado(int x, int y, int largura, int altura, uint16_t corContorno, uint16_t corPreenchimento) {
  // Corpo do cadeado
  tft.drawRect(x, y + altura / 4, largura, altura * 3 / 4, corContorno);
  tft.fillRect(x + 1, y + altura / 4 + 1, largura - 2, altura * 3 / 4 - 2, corPreenchimento);

  // Arco superior (Shackle)
  tft.drawCircle(x + largura / 2, y + altura / 4, largura / 3, corContorno);
  tft.fillCircle(x + largura / 2, y + altura / 4, largura / 3 - 1, corPreenchimento);

  // Abrir o arco na parte inferior
  tft.fillRect(x + largura / 2 - largura / 6, y, largura / 3, altura / 4, corPreenchimento);
}


// Função para escrever "PRESET" em tamanho específico e posição específica
void escreverPreset(int tamanho, int x, int y) {
  // Desenha a linha azul separando "PST" das letras
  tft.fillRect(0, 45, SCREEN_HEIGHT, 5, ST77XX_WHITE);
  // Limpa a área onde "PRESET" será escrito
  tft.fillRect(145, 0, 75, 35, ST77XX_BLUE);
  // Define o tamanho do texto para "PRESET"
  tft.setTextSize(tamanho);  // Tamanho do texto
  // Define a cor do texto para "PRESET"
  tft.setTextColor(ST77XX_WHITE);

  // Define a fonte para "PRESET"
  tft.setFont(&FreeMonoBoldOblique18pt7b);

  // Escreve "PST" na parte superior da tela
  tft.setCursor(x, y + 7);  // Ajuste vertical
  tft.println("PRESET");

  // Escreve o valor do preset no canto direito da tela
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(150, 30);  // Ajuste de posição para o valor do preset
  tft.setTextSize(1);
  tft.print(Preset);  // Variável que contém o número do preset
}

// Função para imprimir uma letra no centro da tela
void imprimirLetra(const char *letra, uint16_t corTexto) {
  escreverPreset(1, 3, 20);

  // Limpa apenas a área onde as letras serão escritas
  tft.fillRect(0, 60, 320, 80, ST77XX_BLUE);
  // Define o tamanho do texto
  tft.setTextSize(3);  // Ajuste conforme necessário para o tamanho desejado

  // Define a cor do texto
  tft.setTextColor(corTexto);

  // Define a fonte
  tft.setFont(&FreeMonoBoldOblique18pt7b);

  // Calcula a posição central aproximada
  int textWidth = strlen(letra) * 18;  // Largura aproximada de cada caractere na fonte 4
  int x = (SCREEN_WIDTH - textWidth) / 2;
  int y = (SCREEN_HEIGHT - 60) / 2;  // Altura central abaixo da linha de separação

  // Imprime a letra no centro da tela
  tft.setCursor(x, y);
  tft.println(letra);
}


void updateDisplay(const char *message) {
  // Atualiza área do display com mensagem de status
  tft.fillRect(10, 60, SCREEN_WIDTH, 55, ST77XX_BLUE);  // Limpa área
  tft.setCursor(10, 100);                               // Ajuste a posição conforme necessário
  tft.setFont(&FreeMonoBoldOblique18pt7b);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.print(message);
}

void updatePresetDisplay(uint8_t program, char preset) {
  // Atualiza apenas a área do display com o programa e preset
  tft.fillRect(10, 60, SCREEN_WIDTH, 55, ST77XX_BLUE);  // Limpa área
  tft.setCursor(10, 100);                               // Ajuste a posição conforme necessário
  tft.setFont(&FreeMonoBoldOblique18pt7b);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.printf("P%d-%c", program, preset);  // Exemplo: P1-A
}
void print_scan_name_BLE(const char *deviceName) {
  // Configura texto e exibe o título
  tft.setCursor(10, 15);  // Ajuste a posição conforme necessário
  tft.setFont(&FreeMonoBoldOblique12pt7b);
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.println(deviceName);
}

// Desenhar retângulos arredondados e divisórias
void screnn_preset_Edit() {
  // Borda ao redor do retângulo principal
  tft.drawRoundRect(10, 10, 305, 150, 10, ST77XX_WHITE);

  // Linha vertical no meio
  tft.drawFastVLine(175, 13, 30, ST77XX_WHITE);

  // Linha horizontal inferior
  tft.drawFastHLine(10, 45, 305, ST77XX_WHITE);
  // Linha horizontal inferior
  tft.drawFastHLine(10, 85, 305, ST77XX_WHITE);
  // Linha horizontal inferior
  tft.drawFastHLine(10, 125, 305, ST77XX_WHITE);
}


void screnPreset_Edit(char *text, uint16_t valor) {

  tft.fillRect(125, 15, 60, 30, ST77XX_BLUE);

  tft.setFont();
  //tft.fillScreen(ST77XX_BLACK);
  tft.setTextWrap(true);
  tft.setTextColor(ST77XX_WHITE);
  //tft.setFont(&FreeMonoBoldOblique18pt7b);
  tft.setFont();
  tft.setCursor(15, 20);
  tft.setTextSize(2);
  tft.print(F(text));
  tft.setCursor(130, 20);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.print(valor);

  tft.setCursor(200, 20);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.print(F("CC#"));
  tft.setCursor(250, 20);
  tft.print("0 - ");
  tft.setTextSize(2);
  //tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  tft.setCursor(295, 20);
  tft.print(msb);

  screnn_preset_Edit();
}

void print_bank() {
  tft.setFont();
  tft.setTextSize(2);
  tft.setTextColor(colorPalette[1]);
  tft.setCursor(15, 55);
  tft.print(F("BANCO A >"));

  tft.setCursor(15, 100);
  tft.print(F("BANCO B >"));

  tft.setCursor(15, 135);
  tft.print(F("BANCO C >"));
}

void print_bank_color(char *text1, char *text2, char *text3, uint16_t cor1, uint16_t cor2, uint16_t cor3) {
  tft.setFont();
  tft.setTextSize(2);
  tft.setTextColor(colorPalette[cor1]);
  tft.setCursor(15, 55);
  tft.print(F(text1));

  tft.setTextColor(colorPalette[cor2]);
  tft.setCursor(15, 100);
  tft.print(F(text2));

  tft.setTextColor(colorPalette[cor3]);
  tft.setCursor(15, 135);
  tft.print(F(text3));
}


/*/Retangulos nos nomes
void screnn_preset_Edit() {
  tft.drawRoundRect(3, 5, 155, 60, 10, colorPalette[8]);
  tft.drawFastVLine(110, 5, 60, colorPalette[8]);
  tft.drawFastHLine(4, 30, 155, colorPalette[8]);
  //tft.drawRoundRect(3, 70, 155, 50, 10, ST7735_RED);
}*/

void screenEFX_edit(char *text, uint16_t valor) {
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  tft.setTextSize(2);

  tft.setCursor(180, 20);
  tft.print("C ");
  tft.print(text);  // Exibe o texto fornecido

  tft.setCursor(245, 20);
  tft.print("V ");
  tft.print(valor);  // Exibe o valor fornecid
  screnn_preset_Edit();
}
void screen_edit_blocos() {
  //tft.fillScreen(ST77XX_BLACK);
  tft.setTextWrap(true);
  tft.setTextColor(ST77XX_WHITE);
  tft.setFont();
  //tft.setFont(&FreeMonoBoldOblique18pt7b);
  tft.setCursor(250, 20);
  tft.setTextSize(1);
  tft.print(F("BLOCO"));
  tft.setCursor(115, 13);
  tft.setTextColor(ST77XX_WHITE);
  tft.print(F("CC#"));
  tft.setCursor(10, 100);
  tft.setTextColor(ST77XX_YELLOW);
  tft.setTextSize(2);
  tft.print(F("TESTE"));
}

void screen_efx_edit() {
  tft.setFont();
  tft.setTextColor(ST77XX_RED);
  tft.setFont();
  tft.setCursor(15, 55);
  tft.setTextSize(2);
  tft.print(F("BANCO"));

  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(15, 100);
  tft.setTextSize(2);
  tft.print("PRESET");

  tft.setTextColor(ST77XX_YELLOW);
  tft.setCursor(15, 135);
  tft.setTextSize(2);
  tft.print(F("TESTE"));
}

void drawLogo() {
  int centerX = 85;  // Centro do display (170px de largura)
  int centerY = 40;  // Altura para posicionar o logotipo na parte superior

  // Desenhar o círculo principal do conector MIDI
  tft.drawCircle(centerX, centerY, 25, ST77XX_WHITE);

  // Desenhar os 5 pinos (circulinhos menores) do conector
  tft.fillCircle(centerX - 16, centerY - 8, 2, ST77XX_WHITE);  // Esquerdo externo
  tft.fillCircle(centerX - 8, centerY + 8, 2, ST77XX_WHITE);   // Esquerdo interno
  tft.fillCircle(centerX, centerY + 11, 2, ST77XX_WHITE);      // Centro
  tft.fillCircle(centerX + 8, centerY + 8, 2, ST77XX_WHITE);   // Direito interno
  tft.fillCircle(centerX + 16, centerY - 8, 2, ST77XX_WHITE);  // Direito externo

  // Texto centralizado logo abaixo do círculo
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);         // Tamanho grande
  int textWidth = 7 * 6 * 2;  // Aproximadamente (7 letras, fonte 6px de base, tamanho 2)
  tft.setCursor(centerX - textWidth / 2, centerY + 30);
  tft.print("W&R MIDI");

  delay(3000);
}
