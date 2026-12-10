/*
 * quiz.cpp
 * Implementacao da logica do jogo.
 *
 * Gamificacao: pontos, niveis (1 a 3), bonus por rapidez, meta da rodada,
 * pulos limitados, recorde da sessao e placar entre 2 jogadores.
 */

#include "quiz.h"
#include "config.h"
#include "comunicacao.h"
#include "sensores.h"
#include "saidas.h"

// ===================== ESTADO DO JOGO =====================
// static: variaveis visiveis so dentro deste arquivo.
static int estado = ESPERA_PIR;
static int jogador = 0;            // 0 = jogador 1, 1 = jogador 2
static int pontos[2];
static int recorde = 0;
static int pulos = 0;
static int nivel = 1;              // nivel escolhido no potenciometro
static int nivelPergunta = 1;      // nivel da pergunta atual
static int certa = 0;              // resultado da multiplicacao
static int posCerta = 0;           // posicao da resposta certa (0=A, 1=B, 2=C)
static int escolha = 0;            // alternativa selecionada pelo botao TROCA
static boolean perguntaAtiva = false;
static boolean metaBatida = false;
static unsigned long inicioRodada = 0;
static unsigned long inicioPergunta = 0;
static unsigned long fimPartida = 0;

// ===================== PERGUNTAS E PONTOS =====================

// Sorteia uma multiplicacao e mostra 3 alternativas.
static void novaPergunta() {
  nivelPergunta = nivel;
  // Numeros maiores conforme o nivel: 3..9, 3..14, 3..19
  int a = random(3, 5 + nivelPergunta * 5);
  int b = random(3, 5 + nivelPergunta * 5);
  int passo = random(1, 4);  // distancia entre as alternativas (1 a 3)
  certa = a * b;
  posCerta = random(3);
  escolha = 0;
  inicioPergunta = millis();
  perguntaAtiva = true;

  enviarLinha("");
  enviarLinha("[Nivel " + String(nivelPergunta) + "] Quanto e " + String(a) + " x " + String(b) + "?");
  // Na posicao certa (i == posCerta) o deslocamento e zero.
  for (int i = 0; i < 3; i++) {
    enviarLinha(String(char('A' + i)) + ") " + String(certa + (i - posCerta) * passo));
  }
}

// Pontos = (base + segundos de bonus restantes) x nivel.
static int calcularGanho() {
  long restante = (long)JANELA_BONUS - (long)(millis() - inicioPergunta);
  return (PONTOS_BASE + constrain(restante / 1000, 0, BONUS_MAXIMO)) * nivelPergunta;
}

// Avisa uma unica vez por rodada quando a meta e atingida.
static void verificarMeta() {
  if (!metaBatida && pontos[jogador] >= META_PONTOS) {
    metaBatida = true;
    somMeta();
    enviarLinha("*** META DE " + String(META_PONTOS) + " PONTOS ATINGIDA! ***");
  }
}

// Confere a resposta (usada pelo botao OK e pelos comandos A/B/C).
static void responder(int alternativa) {
  boolean acertou = (alternativa == posCerta);
  mostrarResultado(acertou);
  enviarLinha("Resposta: " + String(char('A' + alternativa)));
  if (acertou) {
    int ganho = calcularGanho();
    pontos[jogador] += ganho;
    enviarLinha("ACERTOU! +" + String(ganho));
    verificarMeta();
  } else {
    enviarLinha("ERROU! A certa era " + String(certa));
  }
  enviarLinha("Pontos: " + String(pontos[jogador]));
  perguntaAtiva = false;  // a proxima volta do loop cria outra pergunta
}

// Pula a pergunta atual sem ganhar nem perder pontos.
static void pular() {
  if (pulos >= MAX_PULOS) {
    enviarLinha("Sem pulos restantes!");
    return;
  }
  pulos++;
  somPulo();
  enviarLinha("Pulou! Pulos restantes: " + String(MAX_PULOS - pulos));
  perguntaAtiva = false;
}

static void mostrarStatus() {
  long restante = ((long)DURACAO_RODADA - (long)(millis() - inicioRodada)) / 1000;
  enviarLinha("Jogador " + String(jogador + 1) + " | Pontos: " + String(pontos[jogador]) +
              " | Nivel: " + String(nivel) + " | Tempo: " + String(restante) + " s" +
              " | Recorde: " + String(recorde));
}

// ===================== RODADAS =====================

static void pedirOk() {
  enviarLinha("Jogador " + String(jogador + 1) + ": aperte OK (ou envie I) para comecar (60 s)");
  estado = ESPERA_OK;
}

static void iniciarRodada() {
  pontos[jogador] = 0;
  pulos = 0;
  metaBatida = false;
  enviarLinha("Calibrando sensores, nao cubra o LDR...");
  calibrarLuz();
  nivel = lerNivelInicial();
  apagarLeds();
  perguntaAtiva = false;
  inicioRodada = millis();
  estado = JOGANDO;
  enviarLinha("VAI! Meta da rodada: " + String(META_PONTOS) + " pontos");
}

static void mostrarPlacar() {
  enviarLinha("");
  enviarLinha("PLACAR: " + String(pontos[0]) + " x " + String(pontos[1]));
  if (pontos[0] == pontos[1]) {
    enviarLinha("EMPATE!");
  } else {
    enviarLinha("Jogador " + String(pontos[1] > pontos[0] ? 2 : 1) + " venceu!");
  }
  enviarLinha("Recorde da sessao: " + String(recorde));
  enviarLinha("");
  enviarLinha("Chegue perto do sensor PIR para comecar");
  fimPartida = millis();
  estado = ESPERA_PIR;
}

static void terminarRodada() {
  apagarLeds();
  somFimRodada();
  perguntaAtiva = false;
  enviarLinha("");
  enviarLinha("TEMPO ESGOTADO! Jogador " + String(jogador + 1) + " fez " + String(pontos[jogador]) + " pontos");
  if (pontos[jogador] > recorde) {
    recorde = pontos[jogador];
    enviarLinha("NOVO RECORDE!");
  }
  if (jogador == 0) {
    jogador = 1;        // vez do jogador 2
    pedirOk();
  } else {
    mostrarPlacar();    // os dois jogaram: fim da partida
  }
}

// Atualiza o nivel e avisa quando ele muda.
static void verificarNivel() {
  int novo = atualizarNivel(nivel);
  if (novo != nivel) {
    nivel = novo;
    enviarLinha("Nivel alterado para " + String(nivel) + " (vale na proxima pergunta)");
  }
}

// Botoes e LDR durante a pergunta.
static void lerEntradasFisicas() {
  if (apertou(BOTAO_TROCA)) {
    escolha = (escolha + 1) % 3;   // A -> B -> C -> A
    enviarLinha(String(char('A' + escolha)));
  }
  if (apertou(BOTAO_OK)) {
    responder(escolha);
    return;
  }
  if (cobriuLdr()) pular();
}

// Comandos vindos do celular durante a pergunta.
static void tratarComandoJogo(char c) {
  if (c >= 'A' && c <= 'C') responder(c - 'A');  // 'A' -> 0, 'B' -> 1, 'C' -> 2
  else if (c == 'P') pular();
  else if (c == 'S') mostrarStatus();
  else if (c == 'H') mostrarAjuda();
}

// ===================== FUNCOES PUBLICAS =====================

void iniciarQuiz() {
  pinMode(BOTAO_TROCA, INPUT_PULLUP);
  pinMode(BOTAO_OK, INPUT_PULLUP);
  pinMode(PIR, INPUT);
  randomSeed(analogRead(PINO_SEMENTE));
  enviarLinha("=== QUIZ SPRINT - ODS 4: Educacao de Qualidade ===");
  mostrarAjuda();
  enviarLinha("Chegue perto do sensor PIR para comecar");
}

int estadoAtual() {
  return estado;
}

void esperarJogador() {
  // So aceita nova partida 5 s depois da anterior.
  if (digitalRead(PIR) == HIGH && millis() - fimPartida > ESPERA_NOVA_PARTIDA) {
    pontos[0] = 0;
    pontos[1] = 0;
    jogador = 0;
    somJogadorDetectado();
    enviarLinha("Jogador detectado!");
    pedirOk();
  }
}

void esperarInicio() {
  char c = lerComando();
  if (apertou(BOTAO_OK) || c == 'I') iniciarRodada();
  else if (c == 'H') mostrarAjuda();
}

void jogarRodada() {
  if (millis() - inicioRodada >= DURACAO_RODADA) {
    terminarRodada();
    return;
  }
  if (!perguntaAtiva) novaPergunta();
  verificarNivel();
  atualizarLedTempo(millis() - inicioPergunta);
  lerEntradasFisicas();
  if (perguntaAtiva) tratarComandoJogo(lerComando());
}
