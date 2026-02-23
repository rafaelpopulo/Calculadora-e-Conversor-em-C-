// C++ code
/*ENUCIADO PROJETO FINAL
1. Função de calculadora aritmética para números inteiros: 
		a. Realizar operações aritméticas elementares (adição, subtração, multiplicação e 
			divisão) sobre dois operandos (números decimais até 12 bits); 
		b. Apresentar o resultado final em sistemas decimal, binário, octal e hexadecimal; 
		c. Não permitir resultados negativos; 
		d. Considerar e tratar os seguintes erros: 
				i. ->Operando inválido (se não for um número inteiro positivo);
                ii.->Divisão por zero;
				iii.->  Resultados negativos; 
				iv. Resultados superiores a 4096 (12 bits).
2. Função de conversão entre bases: 
		a. Realizar conversões entre bases (números positivos até 12 bits); 
		b. Selecionar a base de origem (decimal, binária, octal, hexadecimal); 
		c. Selecionar a base de destino (decimal, binária, octal, hexadecimal); 
		d. Considerar e tratar os seguintes erros: 
			i. ->Valor inválido (se não for um número inteiro positivo até 12 bits, etc.)*/
// C++ code


//MODELO IMPORTADO DO PROFESSOR
// Libraries
#include <Adafruit_NeoPixel.h> // Reference: https://github.com/adafruit/Adafruit_NeoPixel
#include <Adafruit_LiquidCrystal.h>  
#include <Keypad.h>

// STRIP LED NeoPixel
#define PIN       13
#define NUMPIXELS 12
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

// KEYBOARD
const byte ROWS = 4; // Number of Rows
const byte COLS = 4; // Number of Cols
String keyPadValue;//Valor do Keypad
char hexaKeys[ROWS][COLS] = { // Values in Keyboard
  {'1', '2', '3', 'A'}, 
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {2, 3, 4, 5}; // Keyboard Rows Pin
byte colPins[COLS] = {6, 7, 8, 9}; // Keyboard Cols Pin
Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS); // Keypad object

// LCD
Adafruit_LiquidCrystal lcd_1(0); // LCD object

//Estados do Menu dos Requesitados--Calculadora Normal-Conversador e bases e Mostrar o Resultado
enum estadosmenu{
  menu_principal,
  calc,
  convers,
  mostrar};
//Estado das 2 opções de Menu para a Opção COnversor
enum estadosconvers{
  base_inicial,
  valor_inserido
};

//Variavel para o Estado Atual 
estadosmenu estadoatual= menu_principal;

//Variavel para o Estado do Conversor 
estadosconvers estadoatualconvers= base_inicial;

// Menu para mostrar as 2 opções Calculadora e Conversor
void ShowMenuPrincipal() {  
  lcd_1.clear();             
  lcd_1.setCursor(0,0);
  lcd_1.print("A->Calculadora");
  lcd_1.setCursor(0,1);
  lcd_1.print("B->Conversor");
}
//Menu para mostrar as 3 opções da Opção Conversor Valor Decimal,Binário,Octdecimal, Hexadecimal
void ShowMenuConvers() {
  lcd_1.print("Escolha a Base");
  delay(500);
  lcd_1.clear();             
  lcd_1.setCursor(0,0);
  lcd_1.print("A->10; B->2");
  lcd_1.setCursor(0,1);
  lcd_1.print("C->8");
  lcd_1.print("D->16)");
}
//Variaveis inicias da calculadora
int num1 = 0;// Variavel inicial do 1 operando
int num2 = 0;// Variavel inicial do 2 operando
int oper = ' ';//Variavel inicial da operação
bool resultadoMostrado = false; // Para saber se devemos limpar o ecrã

//Variaveis inicias do Conversor
int valor_baseinicial =0;

//Funções Matemáticas para Converter
long converterStringParaDecimal(String texto, int base) {
  long valorDecimal = 0;
  long potencia = 1;
  
  for (int i = texto.length() - 1; i >= 0; i--) {
    char c = texto[i];
    int valorDigito = 0;

    if (c >= '0' && c <= '9') {
      valorDigito = c - '0';
    } 
    else if (c >= 'A' && c <= 'F') {
      valorDigito = c - 'A' + 10;
    }

    if (valorDigito >= base) return -1; // Erro

    valorDecimal += valorDigito * potencia;
    potencia *= base;
  }
  return valorDecimal;
}

void converterEImprimir(long numero, int base) {
  if (numero == 0) { lcd_1.print("0"); return; }
  
  if (numero > 4096) { lcd_1.print("Erro"); return; }

  char buffer[13]; 
  int indice = 0;

  while (numero > 0) {
    int resto = numero % base;
    if (resto < 10) buffer[indice] = resto + '0';
    else buffer[indice] = (resto - 10) + 'A';
    
    numero /= base;
    indice++;
  }

  for (int i = indice - 1; i >= 0; i--) {
    lcd_1.print(buffer[i]);
  }
}
void setup()
{
  lcd_1.begin(16, 2);
  //O PROGRAMA TESTA OS LEDS
  lcd_1.print("A Ligar...");
	delay(500);
  pixels.show(); // show updated Lds
  lcd_1.clear(); // clear LCD
 lcd_1.print("Escolha o Modo...");
  delay(1000);
  //Mostra o Menu Principal
  ShowMenuPrincipal();
}

void loop()
{
  char key = customKeypad.getKey(); // input char by user, using keyboard
  if (key) { // if key...
    processKey(key); // call function processKey...
  }
  
}
void processKey(char key) {
  switch(estadoatual){
    case menu_principal:
    if (key == 'A'){//Ao pressionar a tecla A ele ativa o modo Calculadora
      estadoatual=calc;
      keyPadValue = ""; // Limpa a string que serve de Input para a calculadora
	  lcd_1.clear();
      lcd_1.print("Modo->Calculadora");
      delay(1000);
      lcd_1.clear();
    }
    else if (key =='B'){//Ao pressionar a tecla B ele ativa o modo Conversador
        estadoatual=convers;
        keyPadValue = ""; // Limpa a string que serve de Input para a calculadora
        lcd_1.clear();
        lcd_1.print("Modo-->Conversor");
        delay(1000);
        lcd_1.clear();
      ShowMenuConvers();
      }break;    
     //Caso esteja aberto na opção Calculadora 
case calc:      
      // Ao carregar na Tecla Asterisco (*) limpa a calculadora e os valores ineridos
      if (key == '*') {
        keyPadValue = "";
        num1 = 0;
        num2 = 0;
        oper = ' ';
        lcd_1.clear();
        lcd_1.print("Limpo!");
        delay(500);
        lcd_1.clear();
        return;
      }
      // Se carregarmos nas operações (A, B, C, D)
      if (key == 'A' || key == 'B' || key == 'C' || key == 'D') {
        if (keyPadValue.length() > 0) {
          num1 = keyPadValue.toInt(); // A variavel num1 recebe o valor do Key Pad
          oper = key; // Guarda qual foi a operação escolhida
          keyPadValue = ""; // Limpa o texto para receber o segundo número
          lcd_1.clear();
          lcd_1.print(num1);
          // Mostra o símbolo certo no ecrã
          if(key == 'A') lcd_1.print(" +");//Ao carregar no botão A dentro da opção Calculadora ativa-se a operação Somar
          if(key == 'B') lcd_1.print(" -");//Ao carregar no botão B dentro da opção Calculadora ativa-se a operação Subtrair
          if(key == 'C') lcd_1.print(" *");//Ao carregar no botão C dentro da opção Calculadora ativa-se a operação Multiplicar
          if(key == 'D') lcd_1.print(" /");//Ao carregar no botão D dentro da opção Calculadora ativa-se a operação dividir
        }
      }
      else if (key == '#') {// Ao carregar no '#' apresenta o resultado
        if (keyPadValue.length() > 0 && oper != ' ') {
          num2 = keyPadValue.toInt(); // A variavel num1 recebe o valor do Key Pad
          long resultado = 0;
          // Realiza a operação 
          if (oper == 'A') resultado = num1 + num2;
          if (oper == 'B') resultado = num1 - num2;
          if (oper == 'C') resultado = num1 * num2;
          if (oper == 'D') {
             if (num2 == 0) {// Caso o 2 operando seja 0 dá erro, tal como ta requisitado no Enuciado
               lcd_1.clear();
               lcd_1.print("Erro:Div Zero");
               return;
             }
             resultado = num1 / num2;
          }
          if (resultado < 0) {// Se o Resultado for menor que 0 aponta erro tal como foi requirido no enuciado
             lcd_1.clear();
             lcd_1.print("Erro:Num Negativo");
          } 
          else if (resultado > 4096) {//Limite de 12 Bits que é o numero 4096.
             lcd_1.clear();
             lcd_1.print("Erro: > 4096");
          } 
          else {
             // Mostra o resultado final
             lcd_1.clear();
             lcd_1.print("Res: ");
             lcd_1.print(resultado); 
          }
          // Prepara para uma nova operação
          keyPadValue = "";//Volta a tornar o valor do Keypad vazio
          oper = ' ';//Volta a tornar o valor da Operação vazio
        }
        
      }
      // Se for um número (0-9), continua a escrever
      else {
        keyPadValue += key;
        lcd_1.setCursor(0, 1);
        lcd_1.print(keyPadValue);
      }
      break;
     //Caso esteja aberto na opção Conversor
//Lógica do Sistema
    //Abre a Opção de Conversor->Escolhe a opção de Base de Origem em que A é decimal, B é Binário e C é Octal e D Hexadecimal->Insere-se o Numero->Carregando na Opção A converte para Decimal->Carrgando na Opção B converte para Binário, C para Octal , D para Hexadecimal
      case convers:
    if (estadoatualconvers==base_inicial){
         if (key == 'A') valor_baseinicial = 10;//Ao carrgar o Botão A escolhe a Opção Decimal
         else if (key == 'B') valor_baseinicial = 2;//Ao carrgar o Botão B escolhe a Opção Binário
         else if (key == 'C') valor_baseinicial = 8;//Ao carrgar o Botão C escolhe a Opção Octal
         else if (key == 'D') valor_baseinicial = 16;//Ao carrgar o Botão C escolhe a Opção Hexadecimal
         else return;  
    // Passa para a fase de escrever
         estadoatualconvers = valor_inserido;
         keyPadValue = "";
         lcd_1.clear();
         lcd_1.print("Insira o Num:");
      }
    	else if (estadoatualconvers == valor_inserido) {
        if (key == '*') { // Ao carrgar no Asterisco volta atrás no menu
             estadoatualconvers = base_inicial;
             keyPadValue = "";
             lcd_1.clear();
             ShowMenuConvers();
             return;
        }
      if (key == 'A' || key == 'B' || key == 'C'|| key == 'D') {
           if (keyPadValue.length() > 0) {
             
             // 1. Converter o que escreveste para Decimal (usando a função auxiliar)
             long valorEmDecimal = converterStringParaDecimal(keyPadValue, valor_baseinicial);
             lcd_1.clear();
             //Se o valor em Decimal for negativo
             if (valorEmDecimal <=-1) {
               lcd_1.print("Erro: Val Inv."); 
             }//Se o valor em Decimal "estourar" o numero de 12 bits 
             else if (valorEmDecimal > 4096) {
               lcd_1.print("Erro: > 12Bits");
             }
             else {
               // 2. Converter para a base de Destino pedida
               lcd_1.print("Res ");
               if (key == 'A') { // Destino Decimal
                 lcd_1.print("Dec: ");
                 lcd_1.print(valorEmDecimal);
               }
               else if (key == 'B') { // Destino Binário
                 lcd_1.print("Bin: ");
                 converterEImprimir(valorEmDecimal, 2);
               }
               else if (key == 'C') { // Destino Octal
                 lcd_1.print("Oct: ");
                 converterEImprimir(valorEmDecimal, 8);
               }
               else if (key == 'D') { // Destino Hexadecimal
               lcd_1.print("Hex: "); 
               converterEImprimir(valorDecimal, 16); 
               }
             }
           }
        }
        
        // SE FOR UM NÚMERO OU LETRA PARA ESCREVER
        else {
           // Só deixa escrever letras (A,B,C) se a Origem for Hexadecimal (16)
           if (valor_baseinicial != 16 && (key == 'A' || key == 'B' || key == 'C')) {
             // Ignora letras se estivermos em Decimal ou Binário
           } 
           else {
             keyPadValue += key;
             lcd_1.setCursor(0, 1);
             lcd_1.print(keyPadValue);
           }
        }
      }
      break;
  }
  delay(100); // wait 100ms
}
