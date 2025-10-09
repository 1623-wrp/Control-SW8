//Menu
char *texto[] = { "BANCO A", "BANCO B", "BANCO C", "BANCO", "PRESET", "TESTE", " " };

// Variáveis para controle de programas e presets
uint8_t currentProgram = 1;  // Programa atual (P1, P2, ..., P9)
char currentPreset = 'A';    // Preset atual no programa (A, B, C, D)

//EFX TANK G
uint8_t ccEfx_Tank_G[] = { 0, 1, 2, 3 };
uint8_t cc_bank_up_down[] = { 20, 21 };
uint8_t cc_pre_live = 22;
uint8_t cc_Tuner = 23;

//PRESETS
int AS2_A[] = { 100, 101, 102, 103, 104, 105, 106, 107, 108, 109 };
int AS2_B[] = { 110, 111, 112, 113, 114, 115, 117, 118, 119, 120 };
int AS2_C[] = { 121, 122, 123, 124, 125, 126, 127, 128, 129, 130 };

//EFX AMPERO
int on = 127;
int off = 0;
/*uint8_t ccEfx[] = { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57 };
char *blocosEfx[] = { "FX1", "FX2", "AMP", "NR", "CAB", "EQ", "FX3", "DLY", "RVB", "TUNER" };  // AMPERO MINI

char *blocosEfx_AS2[] = { "A1", "A2", "A3", "A4", "A5", "A6", "B1", "B2", "B3", "B4", "B5", "B6" };
int ccEfx_AS2[] = { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59 };  // Versão 8 SW Ampero*/

char *blocosEfx_AS2[] = { "B1", "B2", "B3", "B4", "B5", "B6", "B7", "B8" };
int ccEfx_AS2[] = { 90, 91, 92, 93, 94, 95, 96, 97 };  // Versão 8 SW HX Stomp

int efxClasse = 0;
int estado_efx[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
int ccEfx_AS2_state[] = { 90, 91, 91, 93, 94, 95, 96, 97, 98 };

int store_efx_3[] = { 125, 126, 127 };
int store_efx_8[] = { 130, 131, 132, 133, 134, 135, 136, 137 };
int store_efx_8_Banco[] = { 138, 139, 140, 141, 142, 143, 144, 145 };


uint8_t tuner = 57;
int Modo = 0;



int MODO_BANCO = 0;
int MODO_PRESET = 1;
int MODO_TANK_G = 2;
int MODO_EFX = 3;
int MODO_MENU = 4;
int MODO_GLOBAL = 5;

unsigned int Modos[] = { MODO_BANCO, MODO_PRESET };

//DISPLAY
int storedisplay = 1010;
int posi_display[] = { 0, 1, 3, 4 };
int disp_rotation;
char *disp[] = { "DIREITA", "NORMAL", "ESQUERDA", "INVERT" };

//LED
int brilho_led;
int store_brilho = 1009;
int brilho_total = 150;


// variaveis Globais
int midi_channel;
int midiCh = 1;
int midiCh_user = 24;
int midiCh_Efx = 0;
int store_midiCh_Global = 23;

int Preset;
int snp = 0;
int storeBp1 = 27;
int ultimo_preset;
int menu_global = 0;
int Tuner = 0;
int storeModo = 1001;
uint16_t storeEfOnOff = 990;
int Tap = 0;
int i;
int bank_Ampero = 0;
int storePT_ampero = 989;
int storeFV_ampero = 988;
int counter = 0;
int counter1 = 0;
int storeCounter = 986;
int storeCounterHX = 985;
int BankNumber = 0;
int bypass;
uint8_t canal;
//int Modo_Tap = 0;
int Stomp_tap;
int efecct;
int msb;
int bank = 0;
int store_msb_edit = 12;
int store_CC_ampero_MSB = 13;



int flag1 = 0;
int flag2 = 0;
int flag3 = 0;
int flag4 = 0;
int flag5 = 0;
int flag6 = 0;

int save = 0;
int highVal = 127;
int lowVal = 0;
int Bank = 0;
int store_ultimo_preset = 480;
int Efx_cenas;
int store_Efx_cenas = 490;
int menu_user = 0;
int modos = 0;
int storeModos = 491;
int storeUltimoBanco = 492;
int menu = 0;
int efx = 0;
int storeEF_ampero = 493;
int control_efx = 0;
int midiValue = 0;  // Valor inicial entre 0 e 127
int cc_val = 0;
int Ble_On_Off = 0;
int control = 0;
int valor = 0;
int store_control = 495;
int store_valor = 496;

int MSB_A;  //[] = { 0, 1, 2, 3, 4, 5 };
int MSB_B;
int MSB_C;
int MSB_USER;
int MSB_USER_FV;
int msb_ampero = 0;



//on/off
int CC_on = 127;
int CC_off = 0;
int tuner_cc = 68;
int Tap_HX = 64;
int FS_4 = 52;
int FS_5 = 53;

//cenas
int cena_CC = 69;
int val_cena[] = { 0, 1, 2 };

// modo Patch/Stomp
int Patch_Stomp = 28;
//Display Mode:
int Mode = 29;
//Pre-Select Menu
int preselect = 24;
int state_fs[] = { 0, 1, 2 };

// Arrays de nomes dos bancos A, B e C
const char *myStrings[3][8] = {
  { "A-1", "A-2", "A-3", "A-4", "A-5", "A-6", "A-7", "A-8" },
  { "B-1", "B-2", "B-3", "B-4", "B-5", "B-6", "B-7", "B-8" },
  { "C-1", "C-2", "C-3", "C-4", "C-5", "C-6", "C-7", "C-8" }
};

// Arrays com os valores MIDI dos bancos Ampero A, B e C
unsigned int preset_AmperoA[] = { 324, 325, 326, 327, 328, 329, 330, 331 };
unsigned int preset_AmperoB[] = { 332, 333, 334, 335, 336, 337, 338, 339 };
unsigned int preset_AmperoC[] = { 340, 341, 342, 343, 344, 345, 346, 347 };

int store_bank_MSB_A[] = { 350, 351, 352, 353, 354, 355, 356, 357 };
int store_bank_MSB_B[] = { 358, 389, 360, 361, 362, 363, 364, 365 };
int store_bank_MSB_C[] = { 366, 367, 368, 369, 370, 371, 372, 373 };



const int totalPresetsA = sizeof(preset_AmperoA) / sizeof(preset_AmperoA[0]);
const int totalPresetsB = sizeof(preset_AmperoB) / sizeof(preset_AmperoB[0]);
const int totalPresetsC = sizeof(preset_AmperoC) / sizeof(preset_AmperoC[0]);

char *favorito[] = { "F-1", "F-2", "F-3", "F-4", "F-5", "F-6" };
char *user[] = { "U-1", "U-2", "U-3", "U-4" };
char *alfaBt[] = { "A", "B", "C", "D" };
const char *alfa[]{ "A", "B" };


uint32_t cores[] = {
  pixels.Color(255, 0, 0),      // Vermelho
  pixels.Color(0, 255, 0),      // Verde
  pixels.Color(0, 0, 255),      // Azul
  pixels.Color(255, 255, 0),    // Amarelo
  pixels.Color(255, 0, 255),    // Magenta
  pixels.Color(0, 255, 255),    // Ciano
  pixels.Color(255, 165, 0),    // Laranja
  pixels.Color(255, 255, 255),  // Branco
  pixels.Color(0, 0, 0),        // Apagado
  pixels.Color(255, 102, 102),  // Vermelho Claro
  pixels.Color(128, 0, 0),      // Vinho
  pixels.Color(128, 0, 128)     // Roxo
};

// Cores display
#define GRAY_COLOR 0x7BEF    // Cinza
#define LIGHT_BLUE 0x03EF    // Azul claro
#define CYAN_COLOR 0x07FF    // Ciano
#define PURPLE_COLOR 0xF81F  // Roxo
#define BEIGE_COLOR 0xF7BB   // Bege
#define OLIVE_GREEN 0x5AA5   // Verde oliva
#define ICE_WHITE 0xFFFD     // Branco gelo
#define LIGHT_RED 0xFBE8     // Vermelho claro
#define ORANGE_COLOR 0xFD60  // Laranja
#define YELLOW_COLOR 0xFFE0  // Amarelo


// Paleta de cores (RGB565)
uint16_t colorPalette[] = {
  ST77XX_BLACK,                // Preto
  ST77XX_WHITE,                // Branco
  ST77XX_RED,                  // Vermelho
  ST77XX_GREEN,                // Verde
  ST77XX_BLUE,                 // Azul
  ST77XX_CYAN,                 // Ciano
  ST77XX_MAGENTA,              // Magenta
  ST77XX_YELLOW,               // Amarelo
  tft.color565(255, 165, 0),   // Laranja
  tft.color565(128, 0, 128),   // Roxo
  tft.color565(255, 20, 147),  // Rosa
  tft.color565(0, 255, 127)    // Verde-limão
};


// Variáveis para controle de estado USB
bool usbConnected = false;

/*//cenas
int cena_CC = 25;
int val_cena[] = { 1, 2, 3 };*/

// Define variáveis para armazenar o estado do modo
int modoAtual = 1;  // Inicializa no modo 1
bool foot_1State = HIGH;
bool foot_2State = HIGH;


//tap tempo
int tapT = 0;
int storeTap = 14;
int Modo_Tap = 0;
int store_Modo_Tap = 15;

int efx_cenas_bank = 0;
int store_efx_cenas_bank = 1007;
// Variáveis para os valores MIDI
int currentCC = 0;
int currentPC = 0;
static bool stompState = LOW;

//int store_currentPC = 751;

// Endereços na EEPROM para armazenar currentPC e currentCC
const int EEPROM_PC_ADDRESS = 750;
const int EEPROM_CC_ADDRESS = 751;

// Endereço na EEPROM onde o BPM será salvo para TAP GLOBAL e TAP SINGLE
#define EEPROM_ADDR_GLOBAL 960
#define EEPROM_ADDR_SINGLE 964  // Endereço após o endereço do BPM global

// Limites de BPM
#define MIN_BPM 40
#define MAX_BPM 280

unsigned long tapTimes[3] = { 0, 0, 0 };
unsigned int tapIndex = 0;
unsigned int bpmGlobal = 0;
unsigned int bpmSingle = 0;
unsigned long ledBlinkInterval = 0;
unsigned long lastLEDUpdateTime = 0;
bool ledState = false;
unsigned long lastTapTime = 0;
const unsigned long TAP_TIMEOUT = 3000;  // Tempo limite para redefinir os toques (3 segundos)
bool tapMode = true;                     // true para TAP GLOBAL, false para TAP SINGLE

unsigned long lastMIDISendTime = 0;             // Último tempo de envio do MIDI
const unsigned long MIDI_SEND_INTERVAL = 1000;  // Intervalo de envio MIDI em modo GLOBAL (1 segundo)


// Definição de endereços na EEPROM
#define EEPROM_PROGRAM_ADDR 965
#define EEPROM_PRESET_ADDR 970
#define DEVICE_NAME_ADDR 900  // Endereço inicial para salvar a string
#define MAX_NAME_LENGTH 32    // Tamanho máximo da string a ser armazenada

uint8_t updateFlag = 0;
#define UPDATE_FLAG_ADDR 515


// Controle de conexão
bool isConnecting = false;
unsigned long connectionRetryTime = 0;

void print_scan_name_BLE(const char *deviceName);
void saveStringToEEPROM(const char *str);
