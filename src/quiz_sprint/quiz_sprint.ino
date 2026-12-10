/*
 * ============================================================
 *  QUIZ SPRINT - Treino de tabuada gamificado
 *  TI I - Trabalho Final (P4) - PUC Minas - 2026/2
 * ============================================================
 *
 *  ODS 4 - Educacao de Qualidade: transforma o treino de tabuada em
 *  uma disputa rapida entre 2 jogadores, com pontos, niveis, bonus de
 *  tempo, meta e recorde, e envia tudo para o celular pela Serial
 *  (simulado no Tinkercad pelo Monitor Serial).
 *
 *  Organizacao (um arquivo por responsabilidade):
 *   config.h          pinos, regras do jogo e parametros de filtro
 *   comunicacao.h/cpp Serial / celular (envio e comandos)
 *   sensores.h/cpp    filtro, calibracao, histerese, debounce, nivel
 *   saidas.h/cpp      LEDs, LED de tempo (PWM) e buzzer
 *   quiz.h/cpp        maquina de estados e regras do jogo
 *
 *  Este arquivo so inicia os modulos e chama a funcao do estado atual.
 */

#include "config.h"
#include "comunicacao.h"
#include "saidas.h"
#include "quiz.h"

void setup() {
  iniciarComunicacao();
  iniciarSaidas();
  iniciarQuiz();
}

void loop() {
  // Maquina de estados: cada estado tem a sua funcao.
  int estado = estadoAtual();
  if (estado == ESPERA_PIR) esperarJogador();
  else if (estado == ESPERA_OK) esperarInicio();
  else jogarRodada();
}
