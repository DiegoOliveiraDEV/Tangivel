#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// Pinos do DFPlayer Mini (RX do Arduino = 10, TX do Arduino = 11)
SoftwareSerial mySerial(10, 11);
DFRobotDFPlayerMini myDFPlayer;

// Pinos do Sensor Ultrassônico
const int PIN_TRIG = 9;
const int PIN_ECHO = 8;

// Configurações do projeto
const int DISTANCIA_GATILHO = 100; // Distância em cm (100 cm = 1 metro)
const int DISTANCIA_RESET = 120;   // Distância para rearmar o sensor
const int TOTAL_SONS = 2;          // Altere para a quantidade de MP3 no seu cartão SD
const int VOLUME = 25;             // Volume de 0 a 30

bool pessoaDetectada = false;
int ultimoSom = 0;

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  // Gera uma semente aleatória usando o ruído de uma porta analógica vazia
  randomSeed(analogRead(A0));

  Serial.println(F("Inicializando DFPlayer..."));
  if (!myDFPlayer.begin(mySerial)) {
    Serial.println(F("Erro ao iniciar o DFPlayer. Verifique as conexoes e o cartao SD."));
    while (true); // Trava o código se houver erro de hardware
  }

  myDFPlayer.volume(VOLUME);
  Serial.println(F("Sistema pronto!"));
}

void loop() {
  long distancia = medirDistancia();

  // Ignora leituras inválidas (0 cm)
  if (distancia > 0) {
    // Dispara apenas quando alguém entra no raio de 1 metro
    if (distancia <= DISTANCIA_GATILHO && !pessoaDetectada) {
      pessoaDetectada = true;
      tocarSomAleatorio();
    }
    // Rearma o sensor quando a pessoa se afasta para além de 1,20 m
    else if (distancia > DISTANCIA_RESET && pessoaDetectada) {
      pessoaDetectada = false;
      Serial.println(F("Area livre. Sensor rearmado."));
    }
  }

  delay(100); // Pequena pausa para estabilidade das leituras
}

long medirDistancia() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  // Timeout de 30ms (evita travar o código se não houver obstáculo)
  long duracao = pulseIn(PIN_ECHO, HIGH, 30000);
  long distanciaCm = duracao * 0.034 / 2;

  return distanciaCm;
}

void tocarSomAleatorio() {
  int somSorteado;

  // Evita repetir o mesmo áudio duas vezes seguidas (se houver mais de 1 arquivo)
  do {
    somSorteado = random(1, TOTAL_SONS + 1);
  } while (somSorteado == ultimoSom && TOTAL_SONS > 1);

  ultimoSom = somSorteado;

  Serial.print(F("Alguem chegou perto! Tocando faixa: "));
  Serial.println(somSorteado);

  myDFPlayer.play(somSorteado);
}
