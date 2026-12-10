/*
 * comunicacao.h
 * Modulo de comunicacao com o celular pela Serial. Um modulo Bluetooth
 * (como o HC-05) transmite exatamente o que passa pela Serial; no
 * Tinkercad, o Monitor Serial faz o papel do celular: as mensagens
 * aparecem nele e os comandos sao digitados nele.
 */

#ifndef COMUNICACAO_H
#define COMUNICACAO_H

#include <Arduino.h>

// Inicia a comunicacao serial.
void iniciarComunicacao();

// Envia um texto sem pular linha.
void enviar(String texto);

// Envia um texto e pula linha.
void enviarLinha(String texto);

// Le um comando de uma letra. Devolve a letra em maiuscula ou 0 se nada chegou.
char lerComando();

// Mostra a lista de comandos aceitos.
void mostrarAjuda();

#endif
