/*
 * sensores.h
 * Modulo de leitura das entradas: filtro (media), calibracao (linha de
 * base), deteccao com histerese, debounce dos botoes e leitura do nivel
 * pelo potenciometro.
 */

#ifndef SENSORES_H
#define SENSORES_H

#include <Arduino.h>

// Filtro: media de 'amostras' leituras do pino analogico.
int media(int pino, int amostras);

// Leitura filtrada convertida para 0 a 100 %.
int lerPercentual(int pino);

// Calibracao do LDR: mede a luz do ambiente e guarda como linha de base.
void calibrarLuz();

// true somente no instante em que o LDR e coberto (borda de subida).
boolean cobriuLdr();

// true somente no instante em que o botao e apertado (com debounce).
boolean apertou(int pino);

// Nivel inicial (1 a NIVEL_MAXIMO) pela posicao do potenciometro.
int lerNivelInicial();

// Novo nivel a partir do nivel atual, com histerese para nao oscilar.
int atualizarNivel(int nivelAtual);

#endif
