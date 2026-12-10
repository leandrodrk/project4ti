# Roteiro do pitch (até 3 minutos)

## 0:00 – 0:25 · Gancho
"Quanto é 7 vezes 8? ... Se você travou, saiba que não está sozinho. No PISA 2022, 73% dos estudantes brasileiros de 15 anos ficaram abaixo do nível básico em matemática."

## 0:25 – 0:50 · Problema e ODS
"A tabuada é a base de frações, porcentagem e álgebra. Mas treinar com lista de exercício é chato, e o aluno desiste antes de ganhar velocidade. O nosso projeto se liga à ODS 4, Educação de Qualidade."

## 0:50 – 1:30 · Solução
"Esse é o Quiz Sprint: um jogo de multiplicação para dois jogadores. Você chega perto, o sensor de presença acorda o jogo. Aperta OK e tem 60 segundos para acertar o máximo de contas. Escolhe a resposta com um botão, confirma com o outro. Ficou na dúvida? Cobre o sensor de luz e pula a pergunta, mas só duas vezes."

## 1:30 – 2:10 · Gamificação e celular
"Quanto mais rápido você responde, mais pontos ganha: esse LED vai apagando enquanto o bônus acaba. Tem três níveis, uma meta de 150 pontos, recorde e placar no final. E tudo vai para o celular pela Serial: as perguntas, os pontos e o placar. Dá até para jogar pelo celular. No Tinkercad, o Monitor Serial faz o papel do celular."

## 2:10 – 2:40 · Diferencial
"É competitivo e barato: só componentes de um kit básico de Arduino. O professor ajusta a dificuldade girando o potenciômetro, e o placar no celular pode ir para o projetor da sala."

## 2:40 – 3:00 · Fechamento
"Quiz Sprint: transformar treino em jogo, uma tabuada de cada vez. Obrigado!"

---

### Resumo da comunicação com o celular (se perguntarem)
A comunicação passa pela Serial do Arduino, a 9600 baud, que é por onde um módulo Bluetooth transmite. No Tinkercad, o Monitor Serial simula o celular. Tudo o que o jogo envia com `enviarLinha()` aparece no Monitor Serial e no celular. As letras digitadas no celular chegam pela mesma Serial e são lidas por `lerComando()`: I inicia, A/B/C respondem, P pula, S mostra o status e H a ajuda. Para responder, `c - 'A'` transforma a letra em 0, 1 ou 2, e esse número vai para a mesma função do botão OK.
