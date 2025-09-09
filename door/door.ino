/*
File        : door.ino
Authors     : Rafa Baninho && Gustavo (guga)
Description : This code has the intention to open the front
only door, located in the Computer Departament of University of São Carlos 
Simulation  : https://wokwi.com/projects/429666233774245889
*/

#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>


#include "guaxinin.h"
#include "LCD.h"
#include "matrix_button.h"
#include "motor.h"
#include "RFID.h"
#include "server.h"


// Control the door motor
#define IN1 17// white wire17
#define IN2 16 // purple wire 16
#define ENABLE_PIN 35 // control pin (green wire)

LiquidCrystal_I2C lcd(0x27, 16, 2); 

//RFID RC522
#define SS_PIN 5
#define RST_PIN 4
MFRC522 rfid(SS_PIN, RST_PIN);

// Button matrix 4x3
const byte ROWS = 4;
const byte COLS = 3;
char keys[ROWS][COLS] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

// The pins for the ESP32
byte rowPins[ROWS] = {27, 26, 25, 33}; 
byte colPins[COLS] = {32, 15, 4};  // 

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);


bool firstPress = false; 
bool lcdLigado = false;
unsigned long tempoUltimaTecla = 0;
const unsigned long tempoDesligar = 30000;

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENABLE_PIN, INPUT); 

  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.createChar(0, Guaxinin_0);
  lcd.createChar(1, Guaxinin_1);
  lcd.createChar(2, Guaxinin_2);
  lcd.createChar(3, Guaxinin_3);
  lcd.createChar(4, Guaxinin_4);
  lcd.createChar(5, Guaxinin_5);
  lcd.createChar(6, Guaxinin_6);
  
  SPI.begin();
  rfid.PCD_Init();

}



void abrirPorta() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Aproxime o cartao");
  
  // Espera até cartão ser lido
  String uid = "";
  char exit;

  while ((uid == "")&(exit != '#')) {
      exit = keypad.getKey();
      uid = ReadUID(rfid);
  }

 if (uid != ""){
    
    String command = "ACESSO;" + uid + "\n";
    if (enviarComando(command , lcd) == "OK: Abrir porta") 
      Open();
   }
  else
    lcd.print("Cancelado");
  
  delay(2000);
  mostrarMenu(lcd);
}



void marcarHorario() {
  String dia = Check_Day(keypad, lcd);
  String hora = Choose_Hour(keypad, lcd);

  String uid = "";
  char exit;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Aproxime o cartao");
  while ((uid == "")&(exit != '#')) {
      exit = keypad.getKey();
      uid = ReadUID(rfid);
  }
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Processando");

 if (uid != ""){
    String command = "MARCAR;" + uid + ";" + dia + ";" + hora + "\n";
    enviarComando(command, lcd);
 }
  
  else
    lcd.print("Cancelado");  

  tempoUltimaTecla = millis();
  delay(2000);
  mostrarMenu(lcd);
}



void checarCadastro() { // Check if a user is registered
  lcd.clear();
  lcd.print("Aproxime o cartao");
  String uid = "";
  char exit;

  while ((uid == "")&(exit != '#')) {
      exit = keypad.getKey();
      uid = ReadUID(rfid);
  }
  String command = "CHECAR_CADASTRO;" + uid + "\n";
  enviarComando(command, lcd);

  mostrarMenu(lcd);
}



void criarCadastro() { // Register a new user: first it reads the RFID, then it asks for the info, then it reads an admin RFID to confirm and then it sends to the server
  String command = "ADICIONAR;";
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Aproxime o cartao");
  
  // Espera até cartão ser lido
  String uid = "";
  String res = "";
  char exit;

  while ((uid == "")&(exit != '#')) {
      exit = keypad.getKey();
      uid = ReadUID(rfid);
  }
  lcd.clear();

  if (exit == '#'){
    lcd.print("Cancelado");
    delay(2000);
    mostrarMenu(lcd);
    return;
  }

  res = Enter_Student_Info(keypad, lcd);
  command += uid + res + "\n";

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Aprox carta ADM");
  
  // Espera até cartão ser lido
  String uid_admin = "";

  while ((uid_admin == "")&(exit != '#')) {
      exit = keypad.getKey();
      uid_admin = ReadUID(rfid);
  }
  lcd.clear();

  if (exit == '#'){
    lcd.print("Cancelado");
    delay(2000);
    mostrarMenu(lcd);
    return;
  }

  tempoUltimaTecla = millis();
  String command_admin = "AUTORIZADO;" + uid_admin + "\n";
  if (enviarComando(command_admin, lcd) == "OK: Usuario autorizado")
    enviarComando(command, lcd);
  
  delay(1000);
  mostrarMenu(lcd);
}



void pedirSenha() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Digite a senha:");
  lcd.setCursor(0, 1);

  String senhaDigitada = "";
  String senhaMostrada = "";

  while (true) {
    char tecla = keypad.getKey();
    if (tecla) {
      if (tecla == '*') {
        break; // Confirma a senha
      } else{ if (tecla == '#') {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Digite a senha:");
        lcd.setCursor(0, 1);
        senhaDigitada = ""; // Limpa a entrada
        senhaMostrada = "";
      } else{ if (isDigit(tecla) && senhaDigitada.length() < 10) {
        senhaDigitada += tecla;
        senhaMostrada += '*';
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Digite a senha:");
        lcd.setCursor(0, 1);
        lcd.print(senhaMostrada);
      }
      }
    }
    }
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  

  if (senhaDigitada == "314142") {
    lcd.print("Abrindo :)");
    Open();
  } else {
    lcd.print("Senha Incorreta");
  }

  delay(2000);
  mostrarMenu(lcd);
}



void checarHorario() {
  String dia = Check_Day(keypad, lcd);
  delay(1000);
  mostrarMenu(lcd);
}



void loop() {
  CloseAutomatcaly();
  char tecla = keypad.getKey();

  if (tecla) {
    tempoUltimaTecla = millis(); // Reinicia contagem de tempo de inatividade
    
    if (!lcdLigado) { // Tira o sistema do modo desligado e liga o LCD
      ligarLCD(lcd);
      lcdLigado = true;
      firstPress = true;
    }
    

    
    if(!firstPress){
      switch (tecla) { // Escolhe a funcao de acordo com a tecla pressionada
        case '1': abrirPorta(); break;
        case '2': marcarHorario(); break;
        case '3': checarCadastro(); break;
        case '4': criarCadastro(); break;
        case '5': checarHorario(); break;
        case '9': for(int i=0; i<150; i++){ // Função secreta para pedir senha (caso de emergência)
          char tecla1 = keypad.getKey();
          if(tecla1 == '3'){
            for(int j=0; j<150; j++){
              tecla1 = keypad.getKey();
              if(tecla1 == '7')
                pedirSenha();
              delay(10);
            }
          }
          delay(10);
            
            } break;
        default: break; // ignora outras teclas
      }
    }
    firstPress = false;
    tempoUltimaTecla = millis();
  }
  
  // Desliga o LCD após 10 segundos de inatividade
  if (lcdLigado && (millis() - tempoUltimaTecla > tempoDesligar)) {
    desligarLCD(lcd);
    lcdLigado = false;
  }
  
}



