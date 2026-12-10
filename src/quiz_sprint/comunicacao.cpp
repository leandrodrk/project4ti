/*
 * comunicacao.cpp
 * Implementacao do modulo de comunicacao.
 */

#include "comunicacao.h"
#include "config.h"

void iniciarComunicacao() {
  Serial.begin(VELOCIDADE_SERIAL);
}

void enviar(String texto) {
  Serial.print(texto);
}

void enviarLinha(String texto) {
  Serial.println(texto);
}

char lerComando() {
  char c = 0;
  if (Serial.available()) c = Serial.read();
  // toupper: aceita tanto 'a' quanto 'A'
  return toupper(c);
}

void mostrarAjuda() {
  enviarLinha("Comandos: I=iniciar A/B/C=responder P=pular S=status H=ajuda");
}
