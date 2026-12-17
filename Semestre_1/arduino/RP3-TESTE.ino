// Ganho = R1/R2 +1 = 5
#define GANHO 5
#define PIN_TMP A0
#define TD_t 8 //trigger
#define TD_e 7 //echo
#define P_m 5
#define H 3

void setup()
{
    Serial.begin(9600);
    pinMode(TD_t, OUTPUT);
    pinMode(TD_e, INPUT);
  	pinMode(P_m, OUTPUT);
}

void loop()
{
    int tmpN = analogRead(PIN_TMP);
    float v1 = tmpN * 5.0 / 1023.0;
    float vTmp = v1 / GANHO;
    float TemperaturaAtual = (vTmp - 0.5) / 0.01;

    float distancia = 0.0;
    digitalWrite(TD_t, LOW);
    delayMicroseconds(2);
    digitalWrite(TD_t, HIGH);
    delayMicroseconds(10);
    digitalWrite(TD_t, LOW);

    long duracao = pulseIn(TD_e, HIGH, 30000UL); // em microsegundos
  	if (duracao == 0){
  		distancia = -1.0;
    }else{
    	distancia = duracao * 0.01715;
    }
  	float NivelAgua = (H*100) - distancia;
  
  	float DutyCycle = 0.0;
    if (NivelAgua < 100.0) {
        DutyCycle = 100.0;
    } else if (NivelAgua <= 250.0) {
        DutyCycle = (250.0 - NivelAgua) * 100.0 / 150.0;
    } else {
        DutyCycle = 0.0;
    }
    analogWrite(P_m, DutyCycle * 255 / 100);
  	analogWrite(P_m, DutyCycle);

    Serial.print("Temperatura : ");
    Serial.print(TemperaturaAtual, 2);
    Serial.println(" Celsius");
  	Serial.print("Nivel da agua : ");
  	Serial.print(NivelAgua, 2);
  	Serial.println(" cm");
    Serial.print("Duty Cycle : ");
    Serial.print(DutyCycle, 2);
    Serial.println(" %");
  	Serial.println("-----------");
    delay(300);
}