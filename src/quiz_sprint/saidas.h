/*
 * saidas.h
 * Modulo das saidas: LEDs, LED de tempo (PWM) e buzzer.
 */

#ifndef SAIDAS_H
#define SAIDAS_H

#include <Arduino.h>

// Configura os pinos de saida.
void iniciarSaidas();

// LED_TEMPO apaga aos poucos conforme a janela de bonus acaba.
void atualizarLedTempo(unsigned long tempoPassado);

// Acende verde (acerto) ou vermelho (erro) e toca o som correspondente.
void mostrarResultado(boolean acertou);

// Apaga todos os LEDs.
void apagarLeds();

// Sons do jogo.
void somJogadorDetectado();
void somPulo();
void somMeta();
void somFimRodada();

#endif
