// Testes automaticos da logica do Quiz Sprint, rodando no computador
// com as funcoes do Arduino simuladas (tempo, pinos, Serial).
#include "Arduino.h"
#include <cstdio>
#include <regex>
#include <vector>

void setup();
void loop();

const int TROCA = 2, OK = 4, PIR = 7, LED_TEMPO = 9, LDR = A0, POT = A1;
size_t marca = 0;
int passou = 0, falhou = 0;
std::vector<std::string> linhasRelatorio;

void run(int ms) { for (int i = 0; i < ms; i++) { fakeMillis++; loop(); } }
void press(int pin) { pinDigital[pin] = LOW; run(60); pinDigital[pin] = HIGH; run(60); }
void send(char c) { Serial.in.push_back(c); run(5); }
void mark() { marca = Serial.out.size(); }
std::string novo() { return Serial.out.substr(marca); }
bool tem(const std::string& s) { return novo().find(s) != std::string::npos; }
int conta(const std::string& s) { int n = 0; size_t p = 0; std::string t = novo(); while ((p = t.find(s, p)) != std::string::npos) { n++; p += s.size(); } return n; }
void check(int id, const char* desc, bool ok, std::string obs = "") {
  printf("%-4s T%02d %s %s\n", ok ? "OK" : "FAIL", id, desc, obs.c_str());
  ok ? passou++ : falhou++;
}

// Descobre a letra certa da ultima pergunta impressa.
char letraCerta() {
  std::string t = Serial.out;
  size_t p = t.rfind("Quanto e ");
  int a, b; sscanf(t.c_str() + p, "Quanto e %d x %d?", &a, &b);
  for (int i = 0; i < 3; i++) {
    std::string chave = std::string(1, char('A' + i)) + ") " + std::to_string(a * b) + "\n";
    if (t.find(chave, p) != std::string::npos) return 'A' + i;
  }
  return '?';
}
char letraErrada() { char c = letraCerta(); return c == 'A' ? 'B' : 'A'; }

int main() {
  for (int i = 0; i < 20; i++) pinDigital[i] = HIGH;  // botoes soltos (pull-up)
  pinDigital[PIR] = LOW;
  pinAnalog[LDR] = 300;  // luz ambiente
  pinAnalog[POT] = 0;    // nivel 1
  pinAnalog[A2] = 123;
  setup();

  // T01 PIR
  run(6000); mark();
  pinDigital[PIR] = HIGH; run(10); pinDigital[PIR] = LOW;
  check(1, "PIR detecta o jogador", tem("Jogador detectado!") && lastTone == 1000 && tem("Jogador 1: aperte OK"));

  // T02 Inicio pelo botao OK
  mark(); press(OK);
  check(2, "Botao OK inicia a rodada", tem("Calibrando") && tem("VAI!") && tem("[Nivel 1] Quanto e"));
  unsigned long inicioRodada = fakeMillis - 120;

  // T03 Botao TROCA
  mark(); press(TROCA); press(TROCA); press(TROCA);
  check(3, "TROCA percorre A -> B -> C -> A", novo() == "B\nC\nA\n");

  // T04 Acerto rapido pelo celular
  mark(); send(letraCerta());
  { std::smatch m; std::string t = novo(); bool ok = std::regex_search(t, m, std::regex("ACERTOU! \\+(\\d+)"));
    check(4, "Acerto (comando A/B/C) soma pontos", ok && pinDigital[12] == HIGH && pinDigital[13] == LOW && lastTone == 1500,
          ok ? std::string("(+") + m[1].str() + " em menos de 1 s, nivel 1)" : ""); }

  // T05 Erro pelo botao OK
  run(10);
  if (letraCerta() == 'A') press(TROCA);  // garante alternativa errada
  mark(); press(OK);
  check(5, "Erro mostra a resposta certa", tem("ERROU! A certa era") && pinDigital[13] == HIGH && pinDigital[12] == LOW && lastTone == 300);

  // T06 Comando em minuscula
  run(10); mark(); send(char(tolower(letraCerta())));
  check(6, "Comando em minuscula e aceito", tem("ACERTOU!"));

  // T07 Pulos pelo LDR
  run(10); mark();
  for (int i = 0; i < 3; i++) { pinAnalog[LDR] = 700; run(20); pinAnalog[LDR] = 300; run(20); }
  check(7, "LDR coberto pula (max. 2)", tem("Pulos restantes: 1") && tem("Pulos restantes: 0") && conta("Sem pulos restantes!") == 1);

  // T08 Histerese do LDR (oscilando perto do limite conta uma vez)
  mark();
  for (int i = 0; i < 10; i++) { pinAnalog[LDR] = 395; run(15); pinAnalog[LDR] = 360; run(15); }
  int n1 = conta("Sem pulos restantes!");
  pinAnalog[LDR] = 300; run(20); pinAnalog[LDR] = 700; run(20); pinAnalog[LDR] = 300; run(20);
  int n2 = conta("Sem pulos restantes!");
  check(8, "Histerese: oscilacao no limite dispara 1 vez", n1 == 1 && n2 == 2, "(10 oscilacoes -> 1 disparo; rearma depois de descobrir)");

  // T09 Debounce
  run(10); mark();
  pinDigital[TROCA] = LOW; run(5); pinDigital[TROCA] = HIGH; run(5); pinDigital[TROCA] = LOW; run(5);
  pinDigital[TROCA] = HIGH; run(5); pinDigital[TROCA] = LOW; run(60); pinDigital[TROCA] = HIGH; run(60);
  check(9, "Debounce: trepidacao conta 1 aperto", conta("\n") == 1);

  // T10 LED de tempo (PWM)
  send(letraCerta()); run(1);
  int b0 = pwm[LED_TEMPO]; run(5000); int b5 = pwm[LED_TEMPO]; run(5100); int b10 = pwm[LED_TEMPO];
  check(10, "LED de tempo apaga em 10 s", b0 > 240 && b5 > 110 && b5 < 145 && b10 == 0,
        "(brilho " + std::to_string(b0) + " -> " + std::to_string(b5) + " em 5 s -> " + std::to_string(b10) + " em 10 s)");

  // T11 Nivel com histerese
  mark(); pinAnalog[POT] = 360; run(20);
  bool semMudar = !tem("Nivel alterado");
  pinAnalog[POT] = 1023; run(20);
  bool subiu = tem("Nivel alterado para 2") && tem("Nivel alterado para 3");
  mark(); send(letraCerta()); run(5);
  check(11, "Potenciometro muda o nivel com folga", semMudar && subiu && tem("[Nivel 3]"), "(360 nao muda; 1023 sobe ate 3)");

  // T12 Status e ajuda
  mark(); send('S'); send('H');
  check(12, "Comandos S e H", tem("| Pontos:") && tem("| Tempo:") && tem("Comandos: I=iniciar"));

  // T13 Meta
  mark();
  for (int i = 0; i < 6; i++) { send(letraCerta()); run(5); }
  check(13, "Meta de 150 pontos avisa 1 vez", conta("META DE 150 PONTOS ATINGIDA") == 1);

  // T14 Fim da rodada do jogador 1
  mark(); run((int)(inicioRodada + 60000 - fakeMillis) + 10);
  check(14, "Fim dos 60 s passa a vez", tem("TEMPO ESGOTADO! Jogador 1") && tem("NOVO RECORDE!") && tem("Jogador 2: aperte OK") && pwm[LED_TEMPO] == 0);

  // T15 Rodada do jogador 2 (inicio pelo comando I) e placar
  mark(); send('I');
  bool iniciou = tem("VAI!");
  inicioRodada = fakeMillis - 5;
  for (int i = 0; i < 2; i++) { send(letraCerta()); run(5); }
  run((int)(inicioRodada + 60000 - fakeMillis) + 10);
  check(15, "Comando I inicia; placar e vencedor no fim", iniciou && tem("TEMPO ESGOTADO! Jogador 2") && tem("PLACAR:") && tem("Jogador 1 venceu!") && tem("Recorde da sessao"));

  // T16 Pausa de 5 s antes de nova partida
  mark(); pinDigital[PIR] = HIGH; run(1000);
  bool bloqueou = !tem("Jogador detectado!");
  run(4200);
  check(16, "Nova partida so 5 s depois do placar", bloqueou && tem("Jogador detectado!"));

  printf("\n%d de %d testes passaram\n", passou, passou + falhou);
  return falhou;
}
