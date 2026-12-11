#include <Servo.h>
const int PIN_SENSOR = A0;
const int PIN_TRIG   = 3;
const int PIN_ECHO   = 4;
const int PIN_FAN    = 5;
const int PIN_SERVO  = 9;
const int PIN_LED_R  = 11;
const int PIN_LED_G  = 12;

const float GANHO         = 3.0;     // 1 + R1/R2 (r1 = 2 | r2 = 1)
const float T_ALARME      = 35.0;
const float DIST_ABRIR    = 50.0;
const unsigned long T_PORTA_ABERTA = 3000;
const unsigned long T_LEITURA      = 100;
const unsigned long T_SERIE        = 500;

Servo porta;
int portaAberta = 0;
unsigned long fimPorta = 0;
unsigned long ultimaLeitura = 0;
unsigned long ultimoPrint = 0;

float lerDistanciaCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  unsigned long duracao = pulseIn(PIN_ECHO, HIGH, 30000UL); // us
  if (duracao == 0) return -1.0;   // sem eco
  return duracao * 0.01715;        // d(cm) = 0,01715 * t(us)
}

void setup() {
  Serial.begin(9600);

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_FAN, OUTPUT);
  pinMode(PIN_LED_R, OUTPUT);
  pinMode(PIN_LED_G, OUTPUT);

  porta.attach(PIN_SERVO);
  porta.write(0);                  // porta fechada
}

void loop() {
  unsigned long agora = millis();

  if (agora - ultimaLeitura >= T_LEITURA) {
    ultimaLeitura = agora;

    // ---- RP1: temperatura ----
    int n = analogRead(PIN_SENSOR);
    float V1 = n * 5.0 / 1023.0;
    float Vtmp = V1 / GANHO;
    float T = (Vtmp - 0.5) / 0.01;

    // ---- RP2: LEDs e ventoinha ----
    if (T >= T_ALARME) {
      digitalWrite(PIN_LED_R, HIGH);
      digitalWrite(PIN_LED_G, LOW);
    } else {
      digitalWrite(PIN_LED_R, LOW);
      digitalWrite(PIN_LED_G, HIGH);
    }

    int dc = (int)round(17.0 * (T - 25.0));
    dc = constrain(dc, 0, 255);
    analogWrite(PIN_FAN, dc);

    // ---- RP3: porta automatica ----
    float dist = lerDistanciaCm();

    if (dist > 0 && dist < DIST_ABRIR) {
      if (!portaAberta) {
        porta.write(90);
        portaAberta = true;
      }
      fimPorta = agora + T_PORTA_ABERTA;   // renova enquanto houver pessoa
    }

    if (portaAberta && (long)(agora - fimPorta) >= 0) {
      porta.write(0);
      portaAberta = false;
    }

    // ---- Monitor serie (de 500 em 500 ms) ----
    if (agora - ultimoPrint >= T_SERIE) {
      ultimoPrint = agora;
      Serial.print("n = ");
      Serial.print(n);
      Serial.print("; V1 = ");
      Serial.print(V1, 2);
      Serial.print(" V; T = ");
      Serial.print(T, 1);
      Serial.print(" °C; dist = ");
      if (dist < 0) Serial.print("---");
      else          Serial.print(dist, 1);
      Serial.print(" cm; DC = ");
      Serial.println(dc);
    }
  }
}