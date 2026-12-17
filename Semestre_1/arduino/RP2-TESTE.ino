// Ganho = R1/R2 +1 = 5
#define GANHO 5
#define PIN_TMP A0
#define TD_t 8 //trigger
#define TD_e 7 //echo
#define H 3

void setup()
{
    Serial.begin(9600);
    pinMode(TD_t, OUTPUT);
    pinMode(TD_e, INPUT);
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

    Serial.print("Temperatura : ");
    Serial.print(TemperaturaAtual, 2);
    Serial.println(" Celsius");
  	Serial.print("Nivel da agua : ");
  	Serial.print(NivelAgua, 2);
  	Serial.println(" cm");
    delay(300);
}