/*
 * ============================================================
 *  QUIZ SPRINT - Treino de tabuada gamificado (versao Tinkercad)
 *  TI I - Trabalho Final (P4) - PUC Minas - 2026/2
 * ============================================================
 *
 *  Versao em um unico arquivo para colar no Tinkercad (que nao aceita
 *  varios arquivos). A logica e a mesma da versao modular em src/.
 *
 *  ODS 4 - Educacao de Qualidade: treino de tabuada com pontos, niveis,
 *  bonus de tempo, meta, recorde e placar entre 2 jogadores.
 *
 *  Celular / Bluetooth: a comunicacao passa pela Serial. O Tinkercad nao
 *  tem modulo Bluetooth, entao o Monitor Serial faz o papel do celular:
 *  as mensagens aparecem nele e os comandos sao digitados nele.
 *
 *  Comandos: I = iniciar, A/B/C = responder, P = pular, S = status, H = ajuda
 */

// ===================== PINOS =====================
const int BOTAO_TROCA = 2;     // entrada fisica: troca a alternativa
const int BOTAO_OK = 4;        // entrada fisica: confirma / inicia
const int PIR = 7;             // entrada digital: sensor de presenca
const int BUZZER = 8;          // saida digital: sons
const int LED_TEMPO = 9;       // saida analogica (PWM): tempo de bonus
const int LED_VERDE = 12;      // saida digital: acerto
const int LED_VERMELHO = 13;   // saida digital: erro
const int LDR = A0;            // entrada analogica: sensor de luz (pular)
const int POT = A1;            // entrada analogica: potenciometro (nivel)
const int PINO_SEMENTE = A2;   // desconectado: ruido para o random

// ===================== REGRAS DO JOGO =====================
const unsigned long DURACAO_RODADA = 60000;      // 60 s por jogador
const unsigned long JANELA_BONUS = 10000;        // bonus nos primeiros 10 s
const unsigned long ESPERA_NOVA_PARTIDA = 5000;  // pausa entre partidas
const int MAX_PULOS = 2;
const int META_PONTOS = 150;
const int PONTOS_BASE = 10;
const int BONUS_MAXIMO = 10;

// ===================== FILTRO E CALIBRACAO =====================
const int AMOSTRAS_FILTRO = 5;       // media de 5 leituras
const int AMOSTRAS_CALIBRACAO = 10;  // leituras para a linha de base
const int HISTERESE = 4;             // folga para "rearmar" o sensor
const int DEBOUNCE_MS = 40;          // anti-trepidacao dos botoes

// Sensores com limiar: guardados em vetores para usar as mesmas funcoes.
const int SENSOR_LUZ = 0;
const int QTD_SENSORES = 1;
const int pinoSensor[QTD_SENSORES] = {LDR};
const int limiteSensor[QTD_SENSORES] = {8};  // % acima da base
int baseSensor[QTD_SENSORES];
boolean sensorAtivo[QTD_SENSORES];

// ===================== ESTADOS =====================
const int ESPERA_PIR = 0;  // esperando alguem chegar perto
const int ESPERA_OK = 1;   // esperando o jogador comecar
const int JOGANDO = 2;     // rodada em andamento

int estado = ESPERA_PIR;
int jogador = 0;           // 0 = jogador 1, 1 = jogador 2
int pontos[2];
int recorde = 0;
int pulos, certa, posCerta, escolha;
int nivel = 1, nivelPergunta = 1;
boolean perguntaAtiva = false;
boolean metaBatida = false;
unsigned long inicioRodada, inicioPergunta, fimPartida;

// ============================================================
//  COMUNICACAO (Serial / celular)
// ============================================================

void enviar(String texto) {
  Serial.print(texto);
}

void enviarLinha(String texto) {
  Serial.println(texto);
}

// Le uma letra enviada pelo celular / Monitor Serial (0 se nada chegou).
char lerComando() {
  char c = 0;
  if (Serial.available()) c = Serial.read();
  return toupper(c);  // aceita minuscula e maiuscula
}

void mostrarAjuda() {
  enviarLinha("Comandos: I=iniciar A/B/C=responder P=pular S=status H=ajuda");
}

// ============================================================
//  SENSORES: FILTRO, CALIBRACAO E DETECCAO
// ============================================================

// Filtro: media de varias leituras para reduzir o ruido.
int media(int pino, int amostras) {
  long soma = 0;
  for (int i = 0; i < amostras; i++) soma += analogRead(pino);
  return soma / amostras;
}

// Leitura filtrada convertida para 0 a 100 %.
int lerPercentual(int pino) {
  return map(media(pino, AMOSTRAS_FILTRO), 0, 1023, 0, 100);
}

// Calibracao: mede o sensor em repouso e guarda como linha de base.
void calibrarSensor(int id) {
  long soma = 0;
  for (int i = 0; i < AMOSTRAS_CALIBRACAO; i++) soma += lerPercentual(pinoSensor[id]);
  baseSensor[id] = soma / AMOSTRAS_CALIBRACAO;
  sensorAtivo[id] = false;
}

void calibrarSensores() {
  enviarLinha("Calibrando sensores, nao cubra o LDR...");
  for (int id = 0; id < QTD_SENSORES; id++) calibrarSensor(id);
}

// true so no instante em que passa do limite; rearma abaixo de limite - histerese.
boolean disparou(int id) {
  int atual = lerPercentual(pinoSensor[id]);
  int limite = baseSensor[id] + limiteSensor[id];
  if (!sensorAtivo[id] && atual > limite) {
    sensorAtivo[id] = true;
    return true;
  }
  if (sensorAtivo[id] && atual < limite - HISTERESE) sensorAtivo[id] = false;
  return false;
}

// Botao com debounce: true so no momento em que e apertado.
boolean apertou(int pino) {
  static unsigned long ultimo[14];   // static: guarda o valor entre chamadas
  static boolean anterior[14];
  boolean agora = (digitalRead(pino) == LOW);  // INPUT_PULLUP: apertado = LOW
  if (agora == anterior[pino] || millis() - ultimo[pino] < DEBOUNCE_MS) return false;
  ultimo[pino] = millis();
  anterior[pino] = agora;
  return agora;
}

// Potenciometro escolhe o nivel (3 faixas de ~341), com histerese de 30.
void atualizarNivel() {
  int valor = media(POT, AMOSTRAS_FILTRO);
  int antes = nivel;
  if (nivel < 3 && valor > nivel * 341 + 30) nivel++;
  if (nivel > 1 && valor < (nivel - 1) * 341 - 30) nivel--;
  if (nivel != antes) enviarLinha("Nivel alterado para " + String(nivel) + " (vale na proxima pergunta)");
}

// ============================================================
//  SAIDAS
// ============================================================

// LED_TEMPO apaga aos poucos durante a janela de bonus (PWM 255 -> 0).
void atualizarLedTempo() {
  long brilho = map(millis() - inicioPergunta, 0, JANELA_BONUS, 255, 0);
  analogWrite(LED_TEMPO, constrain(brilho, 0, 255));
}

// Verde + som agudo = acerto; vermelho + som grave = erro.
void mostrarResultadoLeds(boolean acertou) {
  digitalWrite(LED_VERDE, acertou);
  digitalWrite(LED_VERMELHO, !acertou);
  tone(BUZZER, acertou ? 1500 : 300, 300);
}

void apagarLeds() {
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_VERMELHO, LOW);
  analogWrite(LED_TEMPO, 0);
}

// ============================================================
//  LOGICA DO QUIZ
// ============================================================

// Sorteia a multiplicacao e mostra 3 alternativas, uma delas certa.
void novaPergunta() {
  nivelPergunta = nivel;
  int a = random(3, 5 + nivelPergunta * 5);   // numeros maiores em niveis altos
  int b = random(3, 5 + nivelPergunta * 5);
  int passo = random(1, 4);                   // distancia entre alternativas
  certa = a * b;
  posCerta = random(3);                       // 0 = A, 1 = B, 2 = C
  escolha = 0;
  inicioPergunta = millis();
  perguntaAtiva = true;
  enviarLinha("");
  enviarLinha("[Nivel " + String(nivelPergunta) + "] Quanto e " + String(a) + " x " + String(b) + "?");
  for (int i = 0; i < 3; i++) {
    // na posicao certa, (i - posCerta) = 0 e aparece o resultado correto
    enviarLinha(String(char('A' + i)) + ") " + String(certa + (i - posCerta) * passo));
  }
}

// Pontos = (base + segundos de bonus restantes) x nivel.
int calcularGanho() {
  long restante = (long)JANELA_BONUS - (long)(millis() - inicioPergunta);
  int ganho = (PONTOS_BASE + constrain(restante / 1000, 0, BONUS_MAXIMO)) * nivelPergunta;
  return ganho;
}

// Avisa uma vez por rodada quando o jogador bate a meta.
void verificarMeta() {
  if (!metaBatida && pontos[jogador] >= META_PONTOS) {
    metaBatida = true;
    tone(BUZZER, 2000, 400);
    enviarLinha("*** META DE " + String(META_PONTOS) + " PONTOS ATINGIDA! ***");
  }
}

// Confere a resposta (botao OK ou comandos A/B/C).
void responder(int alternativa) {
  boolean acertou = (alternativa == posCerta);
  mostrarResultadoLeds(acertou);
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
  perguntaAtiva = false;
}

// Pula a pergunta (LDR coberto ou comando P), no maximo MAX_PULOS vezes.
void pular() {
  if (pulos >= MAX_PULOS) {
    enviarLinha("Sem pulos restantes!");
    return;
  }
  pulos++;
  tone(BUZZER, 600, 150);
  enviarLinha("Pulou! Pulos restantes: " + String(MAX_PULOS - pulos));
  perguntaAtiva = false;
}

void mostrarStatus() {
  long restante = ((long)DURACAO_RODADA - (long)(millis() - inicioRodada)) / 1000;
  enviarLinha("Jogador " + String(jogador + 1) + " | Pontos: " + String(pontos[jogador]) +
              " | Nivel: " + String(nivel) + " | Tempo: " + String(restante) + " s" +
              " | Recorde: " + String(recorde));
}

// ============================================================
//  CONTROLE DAS RODADAS
// ============================================================

void pedirOk() {
  enviarLinha("Jogador " + String(jogador + 1) + ": aperte OK (ou envie I) para comecar (60 s)");
  estado = ESPERA_OK;
}

// Zera a rodada, calibra o LDR e le o nivel inicial.
void iniciarRodada() {
  pontos[jogador] = 0;
  pulos = 0;
  metaBatida = false;
  calibrarSensores();
  nivel = constrain(map(media(POT, AMOSTRAS_FILTRO), 0, 1023, 1, 4), 1, 3);
  apagarLeds();
  perguntaAtiva = false;
  inicioRodada = millis();
  estado = JOGANDO;
  enviarLinha("VAI! Meta da rodada: " + String(META_PONTOS) + " pontos");
}

void mostrarPlacar() {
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

// Fim dos 60 s: atualiza o recorde e passa a vez ou mostra o placar.
void terminarRodada() {
  apagarLeds();
  tone(BUZZER, 500, 600);
  perguntaAtiva = false;
  enviarLinha("");
  enviarLinha("TEMPO ESGOTADO! Jogador " + String(jogador + 1) + " fez " + String(pontos[jogador]) + " pontos");
  if (pontos[jogador] > recorde) {
    recorde = pontos[jogador];
    enviarLinha("NOVO RECORDE!");
  }
  if (jogador == 0) {
    jogador = 1;
    pedirOk();
  } else {
    mostrarPlacar();
  }
}

// Botoes e LDR durante a pergunta.
void lerEntradasFisicas() {
  if (apertou(BOTAO_TROCA)) {
    escolha = (escolha + 1) % 3;   // A -> B -> C -> A
    enviarLinha(String(char('A' + escolha)));
  }
  if (apertou(BOTAO_OK)) {
    responder(escolha);
    return;
  }
  if (disparou(SENSOR_LUZ)) pular();
}

// Comandos do celular durante a pergunta.
void tratarComandoJogo(char c) {
  if (c >= 'A' && c <= 'C') responder(c - 'A');   // 'A' -> 0, 'B' -> 1, 'C' -> 2
  else if (c == 'P') pular();
  else if (c == 'S') mostrarStatus();
  else if (c == 'H') mostrarAjuda();
}

// Estado JOGANDO: roda varias vezes por segundo.
void jogarRodada() {
  if (millis() - inicioRodada >= DURACAO_RODADA) {
    terminarRodada();
    return;
  }
  if (!perguntaAtiva) novaPergunta();
  atualizarNivel();
  atualizarLedTempo();
  lerEntradasFisicas();
  if (perguntaAtiva) tratarComandoJogo(lerComando());
}

// Estado ESPERA_PIR: comeca quando o PIR detecta alguem.
void esperarJogador() {
  if (digitalRead(PIR) == HIGH && millis() - fimPartida > ESPERA_NOVA_PARTIDA) {
    pontos[0] = 0;
    pontos[1] = 0;
    jogador = 0;
    tone(BUZZER, 1000, 200);
    enviarLinha("Jogador detectado!");
    pedirOk();
  }
}

// Estado ESPERA_OK: botao OK ou comando I iniciam a rodada.
void esperarInicio() {
  char c = lerComando();
  if (apertou(BOTAO_OK) || c == 'I') iniciarRodada();
  else if (c == 'H') mostrarAjuda();
}

// ============================================================
//  SETUP E LOOP
// ============================================================

void setup() {
  Serial.begin(9600);                  // comunicacao com o celular / Monitor Serial
  pinMode(BOTAO_TROCA, INPUT_PULLUP);  // solto = HIGH, apertado = LOW
  pinMode(BOTAO_OK, INPUT_PULLUP);
  pinMode(PIR, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED_TEMPO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  randomSeed(analogRead(PINO_SEMENTE));
  enviarLinha("=== QUIZ SPRINT - ODS 4: Educacao de Qualidade ===");
  mostrarAjuda();
  enviarLinha("Chegue perto do sensor PIR para comecar");
}

// Maquina de estados: chama a funcao do estado atual.
void loop() {
  if (estado == ESPERA_PIR) esperarJogador();
  else if (estado == ESPERA_OK) esperarInicio();
  else jogarRodada();
}
