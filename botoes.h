/*#include <PCF8574.h>
#include <Wire.h>*/



//ESP32 S3 zero
const byte Btn1 = 1;
const byte Btn2 = 2;
const byte Btn3 = 3;
const byte Btn4 = 4;
const byte Btn5 = 5;
const byte Btn6 = 6;
const byte Btn7 = 17;
const byte Btn8 = 18;

//botoes externos
int Btn9 = 45;
int Btn10 = 42;

byte pinBtn1();
byte pinBtn2();
byte pinBtn3();
byte pinBtn4();
byte pinBtn5();
byte pinBtn6();
byte pinBtn7();
byte pinBtn8();
byte pinBtn9();
byte pinBtn10();

//Current reading from the input pins
int button1;
int button2;
int button3;
int button4;
int button5;
int button6;
int button7;
int button8;
//Current reading from the input pins
int foot_1;
int foot_2;
int foot_3;
int foot_4;
int foot_5;
int foot_6;
int foot_7;
int foot_8;
int foot_9;
int foot_10;


void init_buttons() {
  pinMode(Btn1, INPUT_PULLUP);
  pinMode(Btn2, INPUT_PULLUP);
  pinMode(Btn3, INPUT_PULLUP);
  pinMode(Btn4, INPUT_PULLUP);
  pinMode(Btn5, INPUT_PULLUP);
  pinMode(Btn6, INPUT_PULLUP);
  pinMode(Btn7, INPUT_PULLUP);
  pinMode(Btn8, INPUT_PULLUP);

  pinMode(Btn9, INPUT_PULLUP);
  pinMode(Btn10, INPUT_PULLUP);
}

void load_buttons() {
  foot_1 = pinBtn1();
  foot_2 = pinBtn2();
  foot_3 = pinBtn3();
  foot_4 = pinBtn4();
  foot_5 = pinBtn5();
  foot_6 = pinBtn6();
  foot_7 = pinBtn7();
  foot_8 = pinBtn8();
  foot_9 = pinBtn9();
  foot_10 = pinBtn10();
}

#define tempoReset1 2000
#define tempoReset2 1000
#define tempoReset3 500
#define tempoContador 30

byte pinBtn1() {
#define tempoDebounce 50  //(tempo para eliminar o efeito Bounce EM MILISEGUNDOS)

  static bool estadoBotaoAnt;
  static unsigned long delayBotao = 0;
  static unsigned long botaoApertado;
  static byte fase = 0;

  bool estadoBotao;
  byte estadoRet;

  estadoRet = 0;
  if ((millis() - delayBotao) > tempoDebounce) {
    estadoBotao = digitalRead(Btn1);
    if (!estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();
      botaoApertado = millis();
      fase = 1;
    }

    if ((fase == 1) && ((millis() - botaoApertado) > tempoReset2)) {
      fase = 0;
      estadoRet = 2;
    }

    if (estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();

      if (fase == 1) {
        estadoRet = 1;
      }
      fase = 0;
    }

    estadoBotaoAnt = estadoBotao;
  }

  return estadoRet;
}
byte pinBtn2() {
#define tempoDebounce 50  //(tempo para eliminar o efeito Bounce EM MILISEGUNDOS)

  static bool estadoBotaoAnt;
  static unsigned long delayBotao = 0;
  static unsigned long botaoApertado;
  static byte fase = 0;

  bool estadoBotao;
  byte estadoRet;

  estadoRet = 0;
  if ((millis() - delayBotao) > tempoDebounce) {
    estadoBotao = digitalRead(Btn2);
    if (!estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();
      botaoApertado = millis();
      fase = 1;
    }

    if ((fase == 1) && ((millis() - botaoApertado) > tempoReset2)) {
      fase = 0;
      estadoRet = 2;
    }

    if (estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();

      if (fase == 1) {
        estadoRet = 1;
      }
      fase = 0;
    }

    estadoBotaoAnt = estadoBotao;
  }

  return estadoRet;
}
byte pinBtn3() {
#define tempoDebounce 50  //(tempo para eliminar o efeito Bounce EM MILISEGUNDOS)

  static bool estadoBotaoAnt;
  static unsigned long delayBotao = 0;
  static unsigned long botaoApertado;
  static byte fase = 0;

  bool estadoBotao;
  byte estadoRet;

  estadoRet = 0;
  if ((millis() - delayBotao) > tempoDebounce) {
    estadoBotao = digitalRead(Btn3);
    if (!estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();
      botaoApertado = millis();
      fase = 1;
    }

    if ((fase == 1) && ((millis() - botaoApertado) > tempoReset2)) {
      fase = 0;
      estadoRet = 2;
    }

    if (estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();

      if (fase == 1) {
        estadoRet = 1;
      }
      fase = 0;
    }

    estadoBotaoAnt = estadoBotao;
  }

  return estadoRet;
}
byte pinBtn4() {
#define tempoDebounce 50  //(tempo para eliminar o efeito Bounce EM MILISEGUNDOS)

  static bool estadoBotaoAnt;
  static unsigned long delayBotao = 0;
  static unsigned long botaoApertado;
  static byte fase = 0;

  bool estadoBotao;
  byte estadoRet;

  estadoRet = 0;
  if ((millis() - delayBotao) > tempoDebounce) {
    estadoBotao = digitalRead(Btn4);
    if (!estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();
      botaoApertado = millis();
      fase = 1;
    }

    if ((fase == 1) && ((millis() - botaoApertado) > tempoReset3)) {
      fase = 0;
      estadoRet = 2;
    }

    if (estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();

      if (fase == 1) {
        estadoRet = 1;
      }
      fase = 0;
    }

    estadoBotaoAnt = estadoBotao;
  }

  return estadoRet;
}
byte pinBtn5() {
#define tempoDebounce 50  //(tempo para eliminar o efeito Bounce EM MILISEGUNDOS)

  static bool estadoBotaoAnt;
  static unsigned long delayBotao = 0;
  static unsigned long botaoApertado;
  static byte fase = 0;

  bool estadoBotao;
  byte estadoRet;

  estadoRet = 0;
  if ((millis() - delayBotao) > tempoDebounce) {
    const byte estadoBotao = digitalRead(Btn5);
    if (!estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();
      botaoApertado = millis();
      fase = 1;
    }

    if ((fase == 1) && ((millis() - botaoApertado) > tempoReset2)) {
      fase = 0;
      estadoRet = 2;
    }

    if (estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();

      if (fase == 1) {
        estadoRet = 1;
      }
      fase = 0;
    }

    estadoBotaoAnt = estadoBotao;
  }

  return estadoRet;
}
byte pinBtn6() {
#define tempoDebounce 50  //(tempo para eliminar o efeito Bounce EM MILISEGUNDOS)

  static bool estadoBotaoAnt;
  static unsigned long delayBotao = 0;
  static unsigned long botaoApertado;
  static byte fase = 0;

  bool estadoBotao;
  byte estadoRet;

  estadoRet = 0;
  if ((millis() - delayBotao) > tempoDebounce) {
    const byte estadoBotao = digitalRead(Btn6);
    if (!estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();
      botaoApertado = millis();
      fase = 1;
    }

    if ((fase == 1) && ((millis() - botaoApertado) > tempoReset2)) {
      fase = 0;
      estadoRet = 2;
    }

    if (estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();

      if (fase == 1) {
        estadoRet = 1;
      }
      fase = 0;
    }

    estadoBotaoAnt = estadoBotao;
  }

  return estadoRet;
}
byte pinBtn7() {
#define tempoDebounce 50  //(tempo para eliminar o efeito Bounce EM MILISEGUNDOS)

  static bool estadoBotaoAnt;
  static unsigned long delayBotao = 0;
  static unsigned long botaoApertado;
  static byte fase = 0;

  bool estadoBotao;
  byte estadoRet;

  estadoRet = 0;
  if ((millis() - delayBotao) > tempoDebounce) {
    const byte estadoBotao = digitalRead(Btn7);
    if (!estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();
      botaoApertado = millis();
      fase = 1;
    }

    if ((fase == 1) && ((millis() - botaoApertado) > tempoReset2)) {
      fase = 0;
      estadoRet = 2;
    }

    if (estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();

      if (fase == 1) {
        estadoRet = 1;
      }
      fase = 0;
    }

    estadoBotaoAnt = estadoBotao;
  }

  return estadoRet;
}

byte pinBtn8() {
#define tempoDebounce 50  //(tempo para eliminar o efeito Bounce EM MILISEGUNDOS)

  static bool estadoBotaoAnt;
  static unsigned long delayBotao = 0;
  static unsigned long botaoApertado;
  static byte fase = 0;

  bool estadoBotao;
  byte estadoRet;

  estadoRet = 0;
  if ((millis() - delayBotao) > tempoDebounce) {
    const byte estadoBotao = digitalRead(Btn8);
    if (!estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();
      botaoApertado = millis();
      fase = 1;
    }

    if ((fase == 1) && ((millis() - botaoApertado) > tempoReset2)) {
      fase = 0;
      estadoRet = 2;
    }

    if (estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();

      if (fase == 1) {
        estadoRet = 1;
      }
      fase = 0;
    }

    estadoBotaoAnt = estadoBotao;
  }

  return estadoRet;
}
byte pinBtn9() {
#define tempoDebounce 50  //(tempo para eliminar o efeito Bounce EM MILISEGUNDOS)

  static bool estadoBotaoAnt;
  static unsigned long delayBotao = 0;
  static unsigned long botaoApertado;
  static byte fase = 0;

  bool estadoBotao;
  byte estadoRet;

  estadoRet = 0;
  if ((millis() - delayBotao) > tempoDebounce) {
    const byte estadoBotao = digitalRead(Btn9);
    if (!estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();
      botaoApertado = millis();
      fase = 1;
    }

    if ((fase == 1) && ((millis() - botaoApertado) > tempoReset2)) {
      fase = 0;
      estadoRet = 2;
    }

    if (estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();

      if (fase == 1) {
        estadoRet = 1;
      }
      fase = 0;
    }

    estadoBotaoAnt = estadoBotao;
  }

  return estadoRet;
}
byte pinBtn10() {
#define tempoDebounce 50  //(tempo para eliminar o efeito Bounce EM MILISEGUNDOS)

  static bool estadoBotaoAnt;
  static unsigned long delayBotao = 0;
  static unsigned long botaoApertado;
  static byte fase = 0;

  bool estadoBotao;
  byte estadoRet;

  estadoRet = 0;
  if ((millis() - delayBotao) > tempoDebounce) {
    const byte estadoBotao = digitalRead(Btn10);
    if (!estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();
      botaoApertado = millis();
      fase = 1;
    }

    if ((fase == 1) && ((millis() - botaoApertado) > tempoReset2)) {
      fase = 0;
      estadoRet = 2;
    }

    if (estadoBotao && (estadoBotao != estadoBotaoAnt)) {
      delayBotao = millis();

      if (fase == 1) {
        estadoRet = 1;
      }
      fase = 0;
    }

    estadoBotaoAnt = estadoBotao;
  }

  return estadoRet;
}

