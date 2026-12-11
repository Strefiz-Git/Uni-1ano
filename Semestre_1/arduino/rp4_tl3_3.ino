#include <Servo.h>

// Sensor 1 aprox veículo
#define trigPin1 3
#define echoPin1 2
// Sensor 2 altura veículo
#define trigPin2 7
#define echoPin2 6
#define buzzer 8
#define servoPin 9
#define ledPin 10
#define posFechada 5
#define posAberta 95
#define ledFraco 26    // 10 % de 255
#define ledMaximo 255

Servo myservo;

float lerDistanciaM(int trigPin, int echoPin)
{
  unsigned long duracao;

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duracao = pulseIn(echoPin, HIGH, 30*1000);  // 30 ms em microsegundos

  if (duracao == 0) {
    return 999.0;
  }
  duracao = (duracao * 343) / 2.0
  return duracao;
}

void setup()
{
  Serial.begin(9600);

  myservo.attach(servoPin);
  myservo.write(posFechada);

  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(ledPin, OUTPUT);

  analogWrite(ledPin, ledFraco);
}

void loop()
{
  float dist1 = lerDistanciaM(trigPin1, echoPin1);
  float dist2 = 999.0;

  if (dist1 < 0.50) {
    analogWrite(ledPin, ledMaximo);
    dist2 = lerDistanciaM(trigPin2, echoPin2);

    if (dist2 < 0.30) {
      myservo.write(posFechada);
      tone(buzzer, 440);
    } else {
      noTone(buzzer);
      myservo.write(posAberta);
      delay(2000);
      myservo.write(posFechada);
    }
  } else {
    noTone(buzzer);
    myservo.write(posFechada);
    analogWrite(ledPin, ledFraco);
  }

  Serial.print("Distancia: ");
  Serial.print(dist1);
  Serial.print(" m | Altura: ");
  Serial.print(dist2);
  Serial.println(" m");

  delay(100);
}