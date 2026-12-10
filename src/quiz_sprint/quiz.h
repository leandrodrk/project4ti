/*
 * quiz.h
 * Modulo da logica do jogo: maquina de estados, perguntas, pontuacao,
 * pulos, meta, recorde e placar.
 */

#ifndef QUIZ_H
#define QUIZ_H

#include <Arduino.h>

// Estados da partida.
const int ESPERA_PIR = 0;  // esperando alguem chegar perto
const int ESPERA_OK  = 1;  // esperando o jogador comecar
const int JOGANDO    = 2;  // rodada em andamento

// Prepara o jogo (semente aleatoria e mensagem inicial).
void iniciarQuiz();

// Estado atual da partida.
int estadoAtual();

// Uma funcao por estado, chamadas pelo loop().
void esperarJogador();
void esperarInicio();
void jogarRodada();

#endif
