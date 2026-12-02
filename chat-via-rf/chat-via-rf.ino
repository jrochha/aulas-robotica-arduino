
/************************************************************/
/* Aula 34 – Projeto Chat via RF                            */
/* Programação do Módulo nRF24L01.                          */
/* Nessa programação criaremos um chat via RF.              */
/* IMPORTANTE: Para que não ocorra interferência entre      */
/* os protótipos das outras duplas, vocês deverão informar  */
/* nas linhas 32, 33, 35 e 36 deste código, os mesmos       */
/* endereços de comunicação (Até 6 caractes em cada canal). */
/* Link para obtenção da biblioteca.                        */
/* https://github.com/nRF24/RF24/                           */
/************************************************************/
/* As equipes deverão utilizar identificadores diferentes em*/
/* em seus protótipos: 1 ou 2.                              */
#define IDENTIFICADOR 2
/************************************************************/
/* Inclui a biblioteca de controle do módulo NRF24L01.      */
#include <RF24.h>
/* Define os pinos de comunicação do módulo.                */
#define PINO_CE 9
#define PINO_CSN 10
/* Cria o objeto de controle do módulo para a biblioteca.   */
RF24 radio(PINO_CE, PINO_CSN);
/* Variáveis auxiliares.                                    */
String seunome = "";
String MSG_digitada;
char MSG_para_ENVIAR[32];
char MSG_RECEBIDA[32];
/* Bloco condicional para inverter os endereços de          */
/* comunicação entre os protótipos de acordo com o          */
/* identificador acima.                                     */
#if IDENTIFICADOR == 1
const byte enderecoTransmissao[6] = "00001";
const byte enderecoRecepcao[6] = "00002";
#else
const byte enderecoTransmissao[6] = "00002";
const byte enderecoRecepcao[6] = "00001";
#endif

void setup() {
  /* Inicia a comunicação serial com velocidade de 9600.    */
  Serial.begin(9600);
  /* Inicia o objeto de controle do módulo rádio.           */
  radio.begin();
  /* Abre um canal para o envio de mensagens com endereço   */
  /* definido no início do sketch.                          */
  radio.openWritingPipe(enderecoTransmissao);
  /* Configura o canal 1 de recepção (0 a 6). Restringe que */
  /* o canal só receberá dados deste endereço.              */
  radio.openReadingPipe(1, enderecoRecepcao);
  /* Configura o nível de potência do módulo rádio.         */
  /* RF24_PA_MIN: Nível mínimo de potência.                 */
  /* RF24_PA_LOW: Nível de potência baixo.                  */
  /* RF24_PA_HIGH: Nível de potência alto.                  */
  /* RF24_PA_MAX: Nível máximo de potência.                 */
  radio.setPALevel(RF24_PA_MIN);
  /* Coloca o módulo no modo de escuta, ou seja, no         */
  /* modo de recepção de dados.                             */
  radio.startListening();

  /* Inicia o chat solicitando o nome do usuário.           */
  Serial.println("Informe seu nome...");
  /* Aguarda o usuário informar o seu nome.                 */
  while (seunome == "") {
    /* Se um nome for enviado no monitor serial, faça...    */
    if ( Serial.available() ) {
      /* Armazene na variável o nome recebido.              */
      seunome = Serial.readStringUntil('\n');
      /* Imprima a saudação personalizada com o nome do     */
      /* usuário.                                           */
      Serial.println("Bem-vindo, " + String(seunome) + "!");
    }
  }
}

void loop() {
  /**********************************************************/
  /* Programação para o recebimento de mensagens.           */
  /**********************************************************/
  /* Coloca o módulo rádio na escuta. (recebendo dados).    */
  radio.startListening();
  /* Se o módulo reveber dados, faça...                     */
  if ( radio.available() ) {
    /* Leia os dados e armazene na variável MSG_RECEBIDA.   */
    radio.read( &MSG_RECEBIDA, sizeof(MSG_RECEBIDA) );
    /* Imprima na tela a mensagem recebida.                 */
    Serial.println(MSG_RECEBIDA);
  }
  /**********************************************************/

  /**********************************************************/
  /* Programação para o envio de mensagens.                 */
  /**********************************************************/
  /* Se possuir dados disponíveis na serial, faça...        */
  if ( Serial.available() ) {
    /* Pare a escuta do rádio.                              */
    radio.stopListening();
    /* Armazene na variavel a mensagem a ser enviada        */
    /* personalizada com o nome do remetente.               */
    MSG_digitada = "[" + seunome + "] " + Serial.readStringUntil('\n');
    /* Imprima na tela a mensagem a ser enviada.            */
    Serial.println(MSG_digitada);
    /* Converte a mensagem a ser enviada para o formato     */
    /* CharArray para que possa ser enviada pelo rádio.     */
    MSG_digitada.toCharArray(MSG_para_ENVIAR, 32);
    /* Envia a mensagem através do rádio.                   */
    radio.write( &MSG_para_ENVIAR, sizeof(MSG_para_ENVIAR) );
  }
  /**********************************************************/
}
