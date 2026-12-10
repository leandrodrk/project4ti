/*
 * saidas.cpp
 * Implementacao do modulo de saidas.
 */

#include "saidas.h"
#include "config.h"

void iniciarSaidas() {
  pinMode(BUZZER, OUTPUT);
  pinMode(LED_TEMPO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
}

void atualizarLedTempo(unsigned long tempoPassado) {
  // 0 s -> brilho 255 (aceso) ... JANELA_BONUS -> brilho 0 (apagado)
  long brilho = map(tempoPassado, 0, JANELA_BONUS, 255, 0);
  analogWrite(LED_TEMPO, constrain(brilho, 0, 255));
}

void mostrarResultado(boolean acertou) {
  digitalWrite(LED_VERDE, acertou);
  digitalWrite(LED_VERMELHO, !acertou);
  tone(BUZZER, acertou ? 1500 : 300, 300);  // agudo = acerto, grave = erro
}

void apagarLeds() {
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_VERMELHO, LOW);
  analogWrite(LED_TEMPO, 0);
}

void somJogadorDetectado() { tone(BUZZER, 1000, 200); }
void somPulo()             { tone(BUZZER, 600, 150); }
void somMeta()             { tone(BUZZER, 2000, 400); }
void somFimRodada()        { tone(BUZZER, 500, 600); }
