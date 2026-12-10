/*
 * sensores.cpp
 * Implementacao do modulo de sensores.
 */

#include "sensores.h"
#include "config.h"

// Estado interno do LDR (so este arquivo acessa).
static int baseLuz = 0;           // linha de base medida na calibracao
static boolean ldrCoberto = false; // true enquanto o LDR estiver coberto

int media(int pino, int amostras) {
  long soma = 0;
  for (int i = 0; i < amostras; i++) soma += analogRead(pino);
  return soma / amostras;
}

int lerPercentual(int pino) {
  return map(media(pino, AMOSTRAS_FILTRO), 0, 1023, 0, 100);
}

void calibrarLuz() {
  long soma = 0;
  for (int i = 0; i < AMOSTRAS_CALIBRACAO; i++) soma += lerPercentual(LDR);
  baseLuz = soma / AMOSTRAS_CALIBRACAO;
  ldrCoberto = false;
}

boolean cobriuLdr() {
  int atual = lerPercentual(LDR);
  int limite = baseLuz + LIMITE_LDR;

  // Passou do limite agora: conta uma vez so.
  if (!ldrCoberto && atual > limite) {
    ldrCoberto = true;
    return true;
  }
  // Histerese: so "rearma" quando cai bem abaixo do limite.
  if (ldrCoberto && atual < limite - HISTERESE) ldrCoberto = false;
  return false;
}

boolean apertou(int pino) {
  // static: os valores ficam guardados entre uma chamada e outra.
  static unsigned long ultimo[14];
  static boolean anterior[14];

  // INPUT_PULLUP: o botao apertado le LOW.
  boolean agora = (digitalRead(pino) == LOW);

  // Ignora se nao mudou ou se mudou rapido demais (trepidacao).
  if (agora == anterior[pino] || millis() - ultimo[pino] < DEBOUNCE_MS) return false;

  ultimo[pino] = millis();
  anterior[pino] = agora;
  return agora;  // true so quando a mudanca foi para "apertado"
}

int lerNivelInicial() {
  int nivel = map(media(POT, AMOSTRAS_FILTRO), 0, 1023, 1, NIVEL_MAXIMO + 1);
  return constrain(nivel, 1, NIVEL_MAXIMO);
}

int atualizarNivel(int nivelAtual) {
  int valor = media(POT, AMOSTRAS_FILTRO);
  int faixa = 1024 / NIVEL_MAXIMO;  // cerca de 341 por nivel

  // So sobe ou desce quando passa um pouco da divisa entre as faixas.
  if (nivelAtual < NIVEL_MAXIMO && valor > nivelAtual * faixa + HISTERESE_POT) return nivelAtual + 1;
  if (nivelAtual > 1 && valor < (nivelAtual - 1) * faixa - HISTERESE_POT) return nivelAtual - 1;
  return nivelAtual;
}
