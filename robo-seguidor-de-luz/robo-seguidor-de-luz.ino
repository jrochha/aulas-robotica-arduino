/* Código do Robô Seguidor de Luz com Sensibilidade Reduzida.
   Feito por: Flávio Babos
   Para: MakerHero
*/

// Inclua a biblioteca do Servo Motor
#include <Servo.h>

// Dê um nome ao objeto Servo
Servo servoMG;

// Declare suas primeiras variáveis
int sensor1;
int sensor2;
int diferenca;

float pot;
float potconvertido;

// Valor usado para setar o ângulo incial no SERVO
int val = 90;

// Valor de leitura usado para comparar os valores dos sensores (aumente este valor para diminuir a sensibilidade)
const int valorpadrao = 50; // Ajuste este valor conforme necessário

void setup() {

  // Declare os pinos dos sensores e do potenciômetro como entrada
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  pinMode(A2, INPUT);

  // Declare o pino que o servo está e rotacione para ele em val (90º)
  servoMG.attach(11);
  servoMG.write(val);

  // Inicie a comunicação serial com o Arduino à 9600 bps
  Serial.begin(9600);
}
void loop() {

  // Colete os dados dos dois sensores e tire a diferença entre eles
  sensor1 = analogRead(A0);
  sensor2 = analogRead(A2);
  diferenca = abs(sensor1 - sensor2);

  // Leia o potenciômetro e converta o valor lido (ajuste conforme necessário)
  pot = analogRead(A1);
  potconvertido = pot / 300.0; // Reduza o divisor para aumentar a sensibilidade

  // Printando na tela os valores dos sensores e a diferença entre eles
  Serial.print("Sensor 1: ");
  Serial.print(sensor1);
  Serial.print(" Sensor 2: ");
  Serial.print(sensor2);
  Serial.print(" Diferença: ");
  Serial.print(diferenca);

  // Aqui a diferença precisa ser maior que o padrão que você colocou lá no começo "valorpadrao"
  // Também, o valor lido no sensor2 precisa ser maior que sensor1
  if ((sensor2 > sensor1) && (diferenca > valorpadrao))
  {
    if (val < 180)
    {

      // Incrementa no valor do ângulo o valor convertido do potenciometro
      val = val + potconvertido;
      servoMG.write(val);
    }
  }

  // Aqui a diferença precisa ser maior que o valor padrão incial
  // Também, o valor lido no sensor1 precisa ser maior que sensor2
  if ((sensor1 > sensor2) && (diferenca > valorpadrao))
  {
    if (val > 0)
    {

      // Decresce no valor do ângulo o valor convertido do potenciometro
      val = val - potconvertido;
      servoMG.write(val);
    }
  }

  // Printa o valor do ângulo que o servo está rotacionando
  Serial.print(" Ângulo: ");
  Serial.println(val);

  // Espera por 50 milisegundos
  delay(50);
}
