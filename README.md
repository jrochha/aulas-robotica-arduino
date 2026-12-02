# Aulas de Robótica com Arduino

Projetos usados nas minhas aulas de robótica educacional. Os códigos foram adaptados de materiais didáticos e tutoriais existentes, com créditos às fontes originais mantidos nos arquivos.

## Projetos

### Chat via rádio (`chat-via-rf`)

Dois Arduinos trocam mensagens de texto sem fio usando módulos nRF24L01, como um chat pelo Monitor Serial. Cada dupla de estudantes configura um identificador (1 ou 2) para que os protótipos da turma não interfiram uns nos outros.

| Componente | Pino |
| --- | --- |
| nRF24L01 – CE | D9 |
| nRF24L01 – CSN | D10 |

Biblioteca: [RF24](https://github.com/nRF24/RF24).

### Robô ultrassônico (`robo-ultrassonico`)

Robô que anda para frente e, ao detectar um obstáculo a 40 cm ou menos, gira para um lado sorteado e desvia.

| Componente | Pino |
| --- | --- |
| Sensor ultrassônico – Trig | D11 |
| Sensor ultrassônico – Echo | D12 |
| Ponte H – IN1, IN2, IN3, IN4 (PWM) | D10, D9, D6, D5 |

Biblioteca: [Ultrasonic, de Erick Simões](https://github.com/ErickSimoes/Ultrasonic).

### Robô seguidor de luz (`robo-seguidor-de-luz`)

Dois LDRs comparam a luz dos lados esquerdo e direito, e um servo motor gira na direção da luz mais forte. Um potenciômetro ajusta a velocidade de resposta.

| Componente | Pino |
| --- | --- |
| LDR 1 | A0 |
| Potenciômetro | A1 |
| LDR 2 | A2 |
| Servo motor | D11 |

Código original de Flávio Babos, publicado pela MakerHero.

## Créditos

- `chat-via-rf` e `robo-ultrassonico`: adaptados de roteiros de aula de robótica educacional (Aulas 34 e 10).
- `robo-seguidor-de-luz`: adaptado do código de Flávio Babos para a MakerHero.

## Autor da adaptação

Thiago José da Rocha · [LinkedIn](https://www.linkedin.com/in/thiago-rocha-14a917125)
