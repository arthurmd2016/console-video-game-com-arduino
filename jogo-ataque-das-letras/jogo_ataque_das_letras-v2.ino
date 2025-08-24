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

// Controle de rodada
unsigned long ultimaRodada = 0;
const unsigned long intervaloRodada = 500; // 500ms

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

  // Leitura dos botões
  if (digitalRead(botaoA) == HIGH) {
    clicksA++;
    delay(50); // menor atraso para leitura fluida
  }

  if (digitalRead(botaoB) == HIGH) {
    clicksB++;
    delay(50);
  }

  // Verifica se é hora de processar a rodada
  if (millis() - ultimaRodada >= intervaloRodada) {
    ultimaRodada = millis();

    // Compara cliques e movimenta
    if (clicksA > clicksB && posicao < 14) {
      posicao++;
    } else if (clicksB > clicksA && posicao > 0) {
      posicao--;
    }

    // Zera contadores para próxima rodada
    clicksA = 0;
    clicksB = 0;

    atualizarDisplay();

    // Verifica fim de jogo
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
  // Linha de cima: tempo + debug
  unsigned long tempoAtual = (millis() - tempoInicio) / 1000;
  lcd.setCursor(0, 0);
  lcd.print("T:");
  if (tempoAtual < 10000) {
    lcd.print(tempoAtual);
    lcd.print("s ");
  } else {
    lcd.print("9999s ");
  }

  // Debug de cliques
  lcd.print("A:");
  if (clicksA < 10) lcd.print("00");
  else if (clicksA < 100) lcd.print("0");
  lcd.print(clicksA);

  lcd.print(" B:");
  if (clicksB < 10) lcd.print("00");
  else if (clicksB < 100) lcd.print("0");
  lcd.print(clicksB);

  // Linha de baixo: jogadores
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(posicao, 1);
  lcd.print("A");
  lcd.setCursor(posicao + 1, 1);
  lcd.print("B");
}
