# Quiz Sprint: treino de multiplicação gamificado com Arduino

> TI I – Programação · Ciência da Computação · PUC Minas · 2026/2 · Trabalho Final (P4)
> **ODS 4 – Educação de Qualidade**

O Quiz Sprint é um jogo de multiplicação para 2 jogadores, feito com Arduino e simulado no Tinkercad. Cada jogador tem 60 segundos para acertar o máximo de multiplicações de múltipla escolha (A, B ou C), com pontos, níveis, bônus de tempo, meta e recorde. As perguntas e o placar são enviados ao celular pela Serial, e o celular também serve de controle. No Tinkercad, o Monitor Serial simula o celular.

## 🎬 Vídeo: pitch e demonstração

[![Assistir no YouTube](https://img.youtube.com/vi/6t7RpxNF6E0/hqdefault.jpg)](https://www.youtube.com/watch?v=6t7RpxNF6E0)

https://www.youtube.com/watch?v=6t7RpxNF6E0

## 👥 Equipe

- Leandro Wenderson
- Marcos Felipe
- Marcu Antônio
- Vinícius Bretas
- Arthur Chaib
- Enzo Guedes

**Professores:** Bernardo Guerra, Roberto Felipe e Natalia Camillo

## 🧩 O problema e a ODS

No PISA 2022, 73% dos estudantes brasileiros de 15 anos ficaram abaixo do nível básico em matemática; na média da OCDE, foram 31% ([Agência Gov / Inep](https://agenciagov.ebc.com.br/noticias/202312/divulgados-os-resultados-do-pisa-2022)). Sem fluência na tabuada, frações, porcentagem e álgebra ficam mais difíceis. O Quiz Sprint transforma o treino repetitivo em uma disputa curta, com retorno imediato e recompensa pela rapidez.

**Público:** alunos do 3º ao 9º ano do ensino fundamental e professores de matemática ou de reforço escolar.

## 🕹️ Como jogar

1. Chegue perto do sensor PIR: o jogo acorda.
2. Aperte **OK** (ou envie `I` pelo celular) para começar os 60 s.
3. **TROCA** muda a alternativa (A → B → C) e **OK** confirma. Pelo celular, envie `A`, `B` ou `C`.
4. Cubra o **LDR** (ou envie `P`) para pular a pergunta, no máximo 2 vezes.
5. Gire o **potenciômetro** para mudar o nível (1 a 3).
6. Depois do jogador 2, o jogo mostra o placar, o vencedor e o recorde.

**Comandos do celular:** `I` iniciar · `A` `B` `C` responder · `P` pular · `S` status · `H` ajuda

## 🏆 Gamificação

| Elemento | Como funciona |
| --- | --- |
| Pontos | (10 + segundos inteiros que faltam do bônus) × nível por acerto |
| Níveis | 3 níveis no potenciômetro, com números maiores em níveis altos |
| Bônus de tempo | +1 ponto por segundo que ainda falta dos 10 s; o LED amarelo apaga enquanto o bônus acaba |
| Meta | Aviso e som especial ao chegar a 150 pontos |
| Pulos | 2 por rodada |
| Recorde e placar | Maior pontuação da sessão e vencedor entre os 2 jogadores |

## 🔌 Hardware

| Pino | Componente | Requisito |
| --- | --- | --- |
| D2 | Botão TROCA (INPUT_PULLUP) | Entrada física do usuário |
| D4 | Botão OK (INPUT_PULLUP) | Entrada física do usuário |
| D7 | Sensor de presença PIR | Entrada digital |
| D8 | Buzzer | Saída digital |
| D9 | LED amarelo (tempo) | Saída analógica (PWM) |
| D12 | LED verde | Saída digital |
| D13 | LED vermelho | Saída digital |
| A0 | LDR (divisor com resistor) | Entrada analógica |
| A1 | Potenciômetro | Entrada analógica |
| USB / Serial | Monitor Serial (simula o celular) | Comunicação com o celular |
| A2 | Desconectado (semente aleatória) | — |

### Circuito no Tinkercad

![Circuito no Tinkercad](imagens/circuito_tinkercad.png)

Projeto no Tinkercad: https://www.tinkercad.com/things/gUmI2cwyd3q-jogo-projeto-3?sharecode=FnZcJk2qc-3Q7bW57e_4RDCAKuih6Xb8NSaSSItbF0Q

## 💻 Firmware

O código fica em [`src/quiz_sprint/`](src/quiz_sprint/), dividido em módulos com responsabilidade única:

| Arquivo | Responsabilidade |
| --- | --- |
| `quiz_sprint.ino` | `setup()` e `loop()`: chama a função do estado atual |
| `config.h` | Pinos, regras do jogo e parâmetros de filtro |
| `comunicacao.h/.cpp` | Mensagens e comandos pela Serial (celular) |
| `sensores.h/.cpp` | Filtro por média, calibração do LDR, histerese, debounce, nível |
| `saidas.h/.cpp` | LEDs, LED de tempo (PWM) e buzzer |
| `quiz.h/.cpp` | Máquina de estados, perguntas, pontuação, meta, recorde e placar |

A pasta [`tinkercad/`](tinkercad/) tem a mesma lógica em um arquivo único, para colar no Tinkercad (que não aceita vários arquivos).

**Filtragem e calibração:** média de 5 leituras em toda entrada analógica; linha de base do LDR medida no início de cada rodada; histerese no LDR e no potenciômetro; debounce de 40 ms nos botões.

### Como rodar no Tinkercad

1. Abra o [projeto no Tinkercad](https://www.tinkercad.com/things/gUmI2cwyd3q-jogo-projeto-3?sharecode=FnZcJk2qc-3Q7bW57e_4RDCAKuih6Xb8NSaSSItbF0Q) e clique em **Código → Texto**.
2. Cole o conteúdo de `tinkercad/quiz_sprint_tinkercad.ino` e clique em **Iniciar simulação**.
3. Abra o **Monitor Serial**: ele faz o papel do celular. Clique no PIR para simular uma pessoa e digite os comandos (`I`, `A`, `B`, `C`, `P`, `S`, `H`).

Na Arduino IDE, abra `src/quiz_sprint/quiz_sprint.ino`: os outros arquivos abrem como abas.

## ✅ Testes

A pasta [`testes/`](testes/) tem 16 testes automáticos que rodam o código no computador, com as funções do Arduino simuladas. **Os 16 passaram**, na versão modular e na do Tinkercad. Veja os detalhes no [relatório](docs/relatorio.pdf) e em [`testes/README.md`](testes/README.md).

## 📁 Estrutura do repositório

```
quiz-sprint/
├── README.md
├── src/quiz_sprint/        código modular (.ino, .h, .cpp)
├── tinkercad/              versão em arquivo único para o Tinkercad
├── testes/                 testes automáticos da lógica
├── docs/
│   ├── algoritmo.pdf       pseudocódigo
│   ├── relatorio.pdf       relatório completo
│   ├── proposta_mvp.pdf    proposta de produto (1 página)
│   ├── slides.pdf          apresentação
│   └── roteiro_pitch.md    roteiro do pitch de 3 min
└── imagens/                circuito do Tinkercad
```

## 📄 Documentação

- [Algoritmo (pseudocódigo)](docs/algoritmo.pdf)
- [Relatório](docs/relatorio.pdf)
- [Proposta de produto (MVP)](docs/proposta_mvp.pdf)
- [Slides da apresentação](docs/slides.pdf)
- [Roteiro do pitch](docs/roteiro_pitch.md)
