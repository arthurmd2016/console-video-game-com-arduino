#include <LiquidCrystal.h>

// LCD: RS, EN, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Botões
const int botaoA = 8;
const int botaoB = 9;

// Buzzer
#define PINO_BUZZER 10

// Estado dos jogadores
int posicao = 7; // A em posicao, B em posicao+1

int clicksA = 0;
int clicksB = 0;

bool jogoRodando = false;
unsigned long tempoInicio = 0;
unsigned long tempoFim = 0;

// Controle de rodada
unsigned long ultimaRodada = 0;
const unsigned long intervaloRodada = 1000; // 1 segundo

void setup() {
  lcd.begin(16, 2);
  pinMode(botaoA, INPUT);
  pinMode(botaoB, INPUT);
  pinMode(PINO_BUZZER, OUTPUT);
  iniciarJogo();
}

void loop() {
  if (!jogoRodando) {
    if (millis() - tempoFim > 10000) {
      iniciarJogo();
    }
    return;
  }

  // Detecção de borda para cliques
  static int estadoAnteriorA = LOW;
  static int estadoAnteriorB = LOW;

  int estadoAtualA = digitalRead(botaoA);
  int estadoAtualB = digitalRead(botaoB);

  if (estadoAnteriorA == LOW && estadoAtualA == HIGH) {
    clicksA++;
  }
  estadoAnteriorA = estadoAtualA;

  if (estadoAnteriorB == LOW && estadoAtualB == HIGH) {
    clicksB++;
  }
  estadoAnteriorB = estadoAtualB;

  // Processa rodada a cada 1 segundo
  if (millis() - ultimaRodada >= intervaloRodada) {
    ultimaRodada = millis();
    atualizarDisplay();

    if (clicksA > clicksB && posicao < 14) {
      posicao++;
      tocarSomAvanco();
    } else if (clicksB > clicksA && posicao > 0) {
      posicao--;
      tocarSomAvanco();
    }

    clicksA = 0;
    clicksB = 0;

    if (posicao == 0 || posicao == 14) {
      lcd.setCursor(0, 0);
      lcd.print("Fim de Jogo!     ");
      lcd.setCursor(0, 1);
      lcd.print(posicao == 0 ? "B venceu!        " : "A venceu!        ");
      jogoRodando = false;
      tempoFim = millis();
    }
  }
}

void iniciarJogo() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("3...");
  delay(1000);
  lcd.setCursor(0, 0);
  lcd.print("2...           ");
  delay(1000);
  lcd.setCursor(0, 0);
  lcd.print("1...           ");
  delay(1000);
  lcd.setCursor(0, 0);
  lcd.print("GO!            ");
  delay(1000);

  lcd.clear();
  posicao = 7;
  clicksA = 0;
  clicksB = 0;
  ultimaRodada = millis();
  tempoInicio = millis();
  jogoRodando = true;
  atualizarDisplay();
}

void atualizarDisplay() {
  unsigned long tempoAtual = (millis() - tempoInicio) / 1000;
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(tempoAtual < 10000 ? tempoAtual : 9999);
  lcd.print("s A:");
  if (clicksA < 10) lcd.print("00");
  else if (clicksA < 100) lcd.print("0");
  lcd.print(clicksA);
  lcd.print("B:");
  if (clicksB < 10) lcd.print("00");
  else if (clicksB < 100) lcd.print("0");
  lcd.print(clicksB);

  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(posicao, 1);
  lcd.print("A");
  lcd.setCursor(posicao + 1, 1);
  lcd.print("B");
}

void tocarSomAvanco() {
  digitalWrite(PINO_BUZZER, HIGH);
  delay(100);
  digitalWrite(PINO_BUZZER, LOW);
}
