#include <Servo.h>

// ===== PINOS =====
const int TRIG = 4;
const int ECHO = 3;
const int SERVO_PIN = 2;
const int LDR_PIN = A0;
const int LED_PIN = 5;
const int LED_ALARME = 8;
const int BUZZER = 9;

const int TRIG2 = 7;
const int ECHO2 = 6;

const int DISTANCIA_ALARME = 100;

// ===== OBJETOS =====
Servo portao;

// ===== CONFIGURAÇÕES =====
const int DISTANCIA_ABRIR = 150;
const int DISTANCIA_FECHAR = 200;

const int LUZ_ESCURO = 450;
const int LUZ_CLARO = 550;

bool portaoAberto = false;
bool ledAceso = false;

void setup() {
  Serial.begin(9600);

  pinMode(LED_ALARME, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(LED_ALARME, LOW);
  noTone(BUZZER);

  // Primeiro sensor
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // Segundo sensor
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);

  pinMode(LED_PIN, OUTPUT);

  portao.attach(SERVO_PIN);
  portao.write(0);

  digitalWrite(LED_PIN, LOW);

  Serial.println("Casa inteligente iniciada!");
}

void loop() {

  // ===== PRIMEIRO SENSOR - CONTROLE DO PORTAO =====

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duracao = pulseIn(ECHO, HIGH, 30000);

  float distancia = duracao * 0.0343 / 2;

  // ===== CONTROLE DO PORTAO =====

  if (duracao > 0) {

    if (distancia <= DISTANCIA_ABRIR && !portaoAberto) {
      portao.write(90);
      portaoAberto = true;

      Serial.println("Veiculo detectado! Abrindo portao.");
    }

    else if (distancia >= DISTANCIA_FECHAR && portaoAberto) {
      portao.write(0);
      portaoAberto = false;

      Serial.println("Veiculo afastado! Fechando portao.");
    }
  }

  // ===== SEGUNDO SENSOR - DETECCAO DE MOVIMENTO =====

  digitalWrite(TRIG2, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG2, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG2, LOW);

  long duracao2 = pulseIn(ECHO2, HIGH, 30000);

  float distancia2 = duracao2 * 0.0343 / 2;

  // ===== ACIONAMENTO DO ALARME =====

  if (duracao2 > 0 && distancia2 <= DISTANCIA_ALARME) {

    digitalWrite(LED_ALARME, HIGH);
    tone(BUZZER, 1000);

    Serial.println("MOVIMENTO DETECTADO!");
    Serial.println("ALARME ATIVADO!");

  } else {

    digitalWrite(LED_ALARME, LOW);
    noTone(BUZZER);

  }

  // ===== SENSOR DE LUMINOSIDADE =====

  int luminosidade = analogRead(LDR_PIN);

  if (luminosidade <= LUZ_ESCURO && !ledAceso) {
    digitalWrite(LED_PIN, HIGH);
    ledAceso = true;

    Serial.println("Ambiente escuro! Acendendo luz.");
  }

  else if (luminosidade >= LUZ_CLARO && ledAceso) {
    digitalWrite(LED_PIN, LOW);
    ledAceso = false;

    Serial.println("Ambiente claro! Apagando luz.");
  }

  // ===== MONITORAMENTO =====

  Serial.print("Portao - Distancia: ");
  Serial.print(distancia);
  Serial.print(" cm | Alarme - Distancia: ");
  Serial.print(distancia2);
  Serial.print(" cm | Luminosidade: ");
  Serial.println(luminosidade);

  delay(200);
}