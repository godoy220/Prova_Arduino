#include <DHT.h>

// ------ CONFIGURAÇÃO DO DHT11 ------
#define DHTPIN A1      // Pino DATA do DHT11
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ------ PINAGEM ------
const int pinPOT = A0;   // Potenciômetro
const int pinBTN = 2;    // Botão (desliga alarme)

const int ledR = 11;
const int ledG = 10;
const int ledB =  9;

const int buzzer = A2;   // Buzzer como saída digital

bool alarmeAtivo = false;


void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(pinBTN, INPUT_PULLUP);

  pinMode(ledR, OUTPUT);
  pinMode(ledG, OUTPUT);
  pinMode(ledB, OUTPUT);
  pinMode(buzzer, OUTPUT);

   noTone (buzzer);
  apagarRGB();
}


void apagarRGB() {
  digitalWrite(ledR, LOW);
  digitalWrite(ledG, LOW);
  digitalWrite(ledB, LOW);
}

void corRGB(bool r, bool g, bool b) {
  digitalWrite(ledR, r);
  digitalWrite(ledG, g);
  digitalWrite(ledB, b);
}


void loop() {
  
  // ===== LER TEMPERATURA DO DHT11 =====
  float temperatura = dht.readTemperature();

  // Verificar erro de leitura
  if (isnan(temperatura)) {
    Serial.println("Erro ao ler DHT11!");
    return;
  }

  // ===== LER POTENCIÔMETRO (LIMITE) =====
  int pot = analogRead(pinPOT);
  int limite = map(pot, 0, 1023, 20, 40);  
  // DHT11 só mede até ~50°C, por isso limite menor


  // ===== MONITOR SERIAL =====
  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.print(" °C  |  Limite: ");
  Serial.println(limite);


  // ===== ATIVAR ALARME SE PASSAR LIMITE =====
  if (temperatura >= limite) {
    alarmeAtivo = true;
  }

  // ===== BOTÃO DESLIGA ALARME =====
  Serial.println(digitalRead(pinBTN));
  if (digitalRead(pinBTN) == LOW) {
    alarmeAtivo = false;
    noTone (buzzer);
    
  }


  // ===== AÇÕES DO ALARME =====
  if (alarmeAtivo) {
    corRGB(HIGH, LOW, LOW); // Vermelho
    tone(buzzer, 256, 50);
  } else {
    corRGB(LOW, HIGH, LOW); // Verde
     noTone (buzzer);
  }

  delay(300);
}
