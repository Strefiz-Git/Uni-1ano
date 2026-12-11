#include <Servo.h>

const int sensorTemp = A0;
const int triggerHC = 3;
const int echoHC = 4;
const int pinVentoinha = 5;
const int pinServo = 9; //porta
const int pinLedVermelha = 11;
const int pinLedVerde = 12;
Servo porta;
const int portaAberta = 90; // graus
const int portaFechada = 0; // graus

int portaEstaAberta = 0;
unsigned long inicioPorta = 0;
unsigned long ultimoPrint = 0;
unsigned long ultimaLeitura = 0;
float d = -1.0;

int formulaDC(float t) {
    int dc = 17*t;
    dc = dc-425;
    if(t < 25 || dc < 0) dc = 0;
    if(t > 40 || dc > 255) dc = 255;
    return dc;
}

float lerDistanciaCm() {
    digitalWrite(triggerHC, LOW);
    delayMicroseconds(2);
    digitalWrite(triggerHC, HIGH);
    delayMicroseconds(10);
    digitalWrite(triggerHC, LOW);

    float duracao = pulseIn(echoHC, HIGH, 30000UL); //30ms
    if (duracao == 0.0) return -1.0;
    return duracao * 0.01715;
}

void logicaPorta(float d) {
    int pessoaPerto = (d >= 0.0 && d < 50.0);
    if(!portaEstaAberta) {
        if(pessoaPerto) {
            porta.write(portaAberta);
            portaEstaAberta = 1;
            inicioPorta = millis();
        }
    } else if(millis() - inicioPorta >= 3000) {
        if(pessoaPerto) {
            inicioPorta = millis();
        } else {
            porta.write(portaFechada);
            portaEstaAberta = 0;
        }
    }
}

void setup() {
    Serial.begin(9600);
    pinMode(triggerHC, OUTPUT);
    pinMode(echoHC, INPUT);
    pinMode(pinVentoinha, OUTPUT);
    pinMode(pinLedVermelha, OUTPUT);
    pinMode(pinLedVerde, OUTPUT);
    porta.attach(pinServo);
    porta.write(portaFechada);
}

void loop() {
    int n = analogRead(sensorTemp);
    float v1 = n * 5.0 / 1023.0;
    float vtmp = v1 / 3.0;
    float t = (vtmp - 0.5) / 0.01;
    if(t >= 35.0) {
        analogWrite(pinLedVermelha, 255);
        digitalWrite(pinLedVerde, LOW);
    }else{
        analogWrite(pinLedVermelha, 0);
        digitalWrite(pinLedVerde, HIGH);
    }
    int dc = formulaDC(t);
    analogWrite(pinVentoinha, dc);

    if(millis() - ultimaLeitura >= 100) {
        ultimaLeitura = millis();
        d = lerDistanciaCm();
        logicaPorta(d);
    }

    if(millis() - ultimoPrint >= 500) {
        ultimoPrint = millis();
        Serial.print("n = ");
        Serial.print(n);
        Serial.print(" [valor] | v1 = ");
        Serial.print(v1);
        Serial.print(" [tensao] V | T = ");
        Serial.print(t);
        Serial.println(" [temperatura] C");
        Serial.print("dc = ");
        Serial.println( dc);
        Serial.print("d = ");
        Serial.print(d);
        Serial.println(" [distancia] cm");
    }
}