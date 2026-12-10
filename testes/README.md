# Testes automáticos da lógica

Estes testes rodam o firmware do Quiz Sprint no computador, com as funções do Arduino simuladas (`Arduino.h` e `stubs.cpp`): tempo (`millis`), pinos digitais e analógicos, PWM, buzzer e Serial. O arquivo `testes.cpp` simula o jogador (PIR, botões, LDR, potenciômetro e comandos do celular) e confere as mensagens e as saídas.

## Como rodar (Linux / WSL / macOS com g++)

Na raiz do repositório:

```bash
S=src/quiz_sprint
cp $S/quiz_sprint.ino testes/ino.cpp
g++ -Itestes -I$S testes/testes.cpp testes/stubs.cpp testes/ino.cpp \
    $S/comunicacao.cpp $S/sensores.cpp $S/saidas.cpp $S/quiz.cpp -o testes/quiz_testes
./testes/quiz_testes
```

Resultado: 16 de 16 testes passaram, tanto na versão modular (código de `src/quiz_sprint/`, dividido em vários arquivos) quanto na versão do Tinkercad (o mesmo código em arquivo único, em `tinkercad/`).

Os testes verificam só a lógica do código, sem avaliar o circuito do Tinkercad.
