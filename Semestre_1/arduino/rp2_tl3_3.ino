int valADC = 0;
float tensao = 0.0;
int dc = 0;

void setup()
{
  pinMode(9, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  valADC = analogRead(A0);
  tensao = valADC * (5.0 / 1023.0);
  dc = (int)(tensao * 51); 
  analogWrite(9, dc);   
  Serial.print("Tensao: ");
  Serial.print(tensao);
  Serial.print(" V | DC: ");
  Serial.println(dc);
  delay(50);
}