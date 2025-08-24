#include <LiquidCrystal.h>

// LCD: RS, EN, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Botões
const int botaoA = 8;
const int botaoB = 9;

// Estado dos jogadores
int posicao = 7; // A em posicao, B em posicao+1

int clicksA = 0;
int clicksB = 0;

bool jogoRodando = false;
unsigned long tempoInicio = 0;
unsigned long tempoFim = 0;

void setup() {
  lcd.begin(16, 2);
  pinMode(botaoA, INPUT);
  pinMode(botaoB, INPUT);
  iniciarJogo();
}

void loop() {
  if (!jogoRodando) {
    // Espera 10 segundos e reinicia
    if (millis() - tempoFim > 10000) {
      iniciarJogo();
    }
    return;
  }

  // Atualiza tempo
  unsigned long tempoAtual = (millis() - tempoInicio) / 1000;
  lcd.setCursor(0, 0);
  lcd.print("Tempo: ");
  lcd.print(tempoAtual);
  lcd.print("s     ");

  // Leitura dos botões
  if (digitalRead(botaoA) == HIGH) {
    clicksA++;
    delay(150);
  }

  if (digitalRead(botaoB) == HIGH) {
    clicksB++;
    delay(150);
  }

  // Empurrar
  int diff = clicksA - clicksB;

  if (diff >= 2 && posicao > 0) {
    posicao--;
    clicksA = 0;
    clicksB = 0;
    atualizarDisplay();
  } else if (diff <= -2 && posicao < 14) {
    posicao++;
    clicksA = 0;
    clicksB = 0;
    atualizarDisplay();
  }

  // Verificar fim de jogo
  if (posicao == 0 || posicao == 14) {
    lcd.setCursor(0, 0);
    lcd.print("Fim de Jogo!     ");
    lcd.setCursor(0, 1);
    if (posicao == 0) {
      lcd.print("B venceu!        ");
    } else {
      lcd.print("A venceu!        ");
    }
    jogoRodando = false;
    tempoFim = millis();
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
  jogoRodando = true;
  tempoInicio = millis();
  atualizarDisplay();
}

void atualizarDisplay() {
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(posicao, 1);
  lcd.print("A");
  lcd.setCursor(posicao + 1, 1);
  lcd.print("B");
}
