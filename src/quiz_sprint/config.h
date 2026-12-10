/*
 * config.h
 * Todas as configuracoes do projeto em um lugar so: pinos, regras do jogo
 * e parametros de filtro. Para mudar uma ligacao ou uma regra, basta
 * alterar o valor aqui, sem mexer no resto do codigo.
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ===================== PINOS =====================
// Pinos 0 (RX) e 1 (TX): Serial, por onde passa a comunicacao com o
// celular. No Tinkercad, o Monitor Serial simula o celular.
const int BOTAO_TROCA  = 2;    // entrada fisica: troca a alternativa
const int BOTAO_OK     = 4;    // entrada fisica: confirma / inicia
const int PIR          = 7;    // entrada digital: sensor de presenca
const int BUZZER       = 8;    // saida digital: efeitos sonoros
const int LED_TEMPO    = 9;    // saida analogica (PWM): tempo de bonus
const int LED_VERDE    = 12;   // saida digital: acerto
const int LED_VERMELHO = 13;   // saida digital: erro
const int LDR          = A0;   // entrada analogica: sensor de luz (pular)
const int POT          = A1;   // entrada analogica: potenciometro (nivel)
const int PINO_SEMENTE = A2;   // desconectado: ruido gera a semente do random

// ===================== REGRAS DO JOGO =====================
const unsigned long DURACAO_RODADA      = 60000;  // 60 s por jogador
const unsigned long JANELA_BONUS        = 10000;  // bonus nos primeiros 10 s
const unsigned long ESPERA_NOVA_PARTIDA = 5000;   // pausa entre partidas
const int MAX_PULOS    = 2;     // pulos por rodada
const int META_PONTOS  = 150;   // meta da rodada
const int PONTOS_BASE  = 10;    // pontos por acerto (antes do nivel)
const int BONUS_MAXIMO = 10;    // bonus maximo por rapidez
const int NIVEL_MAXIMO = 3;

// ===================== FILTRO E CALIBRACAO =====================
const int AMOSTRAS_FILTRO     = 5;   // media de 5 leituras (filtro)
const int AMOSTRAS_CALIBRACAO = 10;  // leituras para achar a linha de base
const int LIMITE_LDR          = 8;   // % acima da base para considerar coberto
const int HISTERESE           = 4;   // % de folga para "rearmar" o sensor
const int HISTERESE_POT       = 30;  // folga na troca de nivel (0 a 1023)
const int DEBOUNCE_MS         = 40;  // tempo minimo entre mudancas do botao

// ===================== COMUNICACAO =====================
const long VELOCIDADE_SERIAL = 9600;  // velocidade padrao de modulos Bluetooth HC-05

#endif
