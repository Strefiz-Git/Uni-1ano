// Ganho = R1/R2 +1 = 5
#define GANHO 5
#define PIN_TMP A0

void setup()
{
  Serial.begin(9600);
}

void loop()
{
  int tmpN = analogRead(PIN_TMP);
  float v1 = tmpN * 5.0 / 1023.0;
  float vTmp = v1 / GANHO;
  float TemperaturaAtual = (vTmp - 0.5) / 0.01;
  Serial.print("Temperatura : ");
  Serial.print(TemperaturaAtual, 2);
  Serial.println(" Celsius");
  delay(300);
  
}