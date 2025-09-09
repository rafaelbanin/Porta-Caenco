#include "matrix_button.h"


// Map de teclas estilo celular antigo
String keyMap[10] = {
    "0",    // '0'
    "1",    // '1'
    "ABC",  // '2'
    "DEF",  // '3'
    "GHI",  // '4' 
    "JKL",  // '5'
    "MNO",  // '6'
    "PQRS", // '7'
    "TUV",  // '8'
    "WXYZ"  // '9'
};

const unsigned long timeout = 1000; // 1 segundo

// Função para entrar com as informações do estudante (nome, sobrenome, RA, admin) para cadastrar no servidor
String Enter_Student_Info(Keypad keypad, LiquidCrystal_I2C lcd) { 
  String resultado = "";
  unsigned int number_of_informations = 3; // Nome, Sobrenome, RA

  // variáveis locais (antes estavam globais)
  unsigned long lastPressTime = 0;
  char lastKey = '\0';
  int charIndex = 0;
  String lineText = "";

  Show_Student_Info(number_of_informations, lineText, lcd);

  while (number_of_informations != 0) {
    char key = keypad.getKey();
    unsigned long currentTime = millis();

    if (key) {
      if (key >= '0' && key <= '9') {
        if (number_of_informations != 1) { 
          // Nome e Sobrenome → letras
          if (key == lastKey && (currentTime - lastPressTime) < timeout) {
            // Próxima letra do mesmo botão
            charIndex++;
            if (charIndex >= keyMap[key - '0'].length()) charIndex = 0;
          } else {
            // Finaliza a tecla anterior
            if (lastKey != '\0' && (currentTime - lastPressTime) < timeout) {
              lineText += keyMap[lastKey - '0'][charIndex];
              Show_Student_Info(number_of_informations, lineText, lcd);
            }
            lastKey = key;
            charIndex = 0;
          }
          lastPressTime = currentTime;
        } else {
          // RA → só números
          lineText += key;
          Show_Student_Info(number_of_informations, lineText, lcd);
        }
      }
      else if (key == '*') { // Apagar último caractere
        if (lineText.length() > 0) {
          lineText.remove(lineText.length() - 1);
          Show_Student_Info(number_of_informations, lineText, lcd);
        }
        lastKey = '\0';
      }
      else if (key == '#') { // Confirmar entrada
        if (lastKey != '\0' && (currentTime - lastPressTime) < timeout && number_of_informations != 1) {
          lineText += keyMap[lastKey - '0'][charIndex];
        }
        if (number_of_informations == 2)
          resultado += " " + lineText; // Espaço entre nome e sobrenome
      
        else
          resultado += ";" + lineText;

        lineText = "";
        number_of_informations--;
        lastKey = '\0';
        charIndex = 0;
        Show_Student_Info(number_of_informations, lineText, lcd);
      }
    }

    // Timeout → confirma tecla automaticamente
    if (lastKey != '\0' && (currentTime - lastPressTime) > timeout) {
      if (number_of_informations != 1) {
        lineText += keyMap[lastKey - '0'][charIndex];
        Show_Student_Info(number_of_informations, lineText, lcd);
      }
      lastKey = '\0';
      charIndex = 0;
    }
  }

  // Pergunta se é administrador
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Administrador:");
  lcd.setCursor(0, 1);
  lcd.print("0:N 1:S");
  char key_autorizado = keypad.getKey();
  while (key_autorizado != '0' & key_autorizado != '1'){ // Espera soltar a tecla
  key_autorizado = keypad.getKey();
  delay(10);
  }
  resultado += ";" + String(key_autorizado);


  return resultado;
}



// Função para mostrar os horários marcados em um dia específico
String Check_Day(Keypad keypad, LiquidCrystal_I2C lcd) {
  String resultado = "";
  unsigned int number_of_informations = 3; // Dia, Mes, Ano

  // variáveis locais (antes estavam globais)
  unsigned long lastPressTime = 0;
  char lastKey = '\0';
  int charIndex = 0;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Escolha o dia:");
  char key = '\0';
  String day = "";  
  while ((key != '#') || (day.toInt() > 31)) { 
    key = keypad.getKey();
    if (key) {
      if (key >= '0' && key <= '9') {
        if (day.length() < 2) {
          day += key;
          lcd.setCursor(0, 1);
          lcd.print(day);
        }
      }
      else if (key == '*') { // Apagar último caractere
        if (day.length() > 0) {
          day.remove(day.length() - 1);
          lcd.setCursor(0, 1);
          lcd.print("  "); // Limpa a linha
          lcd.setCursor(0, 1);
          lcd.print(day);
        }
      }
    }
    delay(10);
  }
  delay(300);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Escolha o mes:");
  key = '\0';
  String month = "";  
  while ((key != '#') || (month.toInt() > 12)) { 
    key = keypad.getKey();
    if (key) {
      if (key >= '0' && key <= '9') {
        if (month.length() < 2) {
          month += key;
          lcd.setCursor(0, 1);
          lcd.print(month);
        }
      }
      else if (key == '*') { // Apagar último caractere
        if (month.length() > 0) {
          month.remove(month.length() - 1);
          lcd.setCursor(0, 1);
          lcd.print("  "); // Limpa a linha
          lcd.setCursor(0, 1);
          lcd.print(month);
        }
      }
    }
    delay(10);
  }
  delay(300);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Ano: (aaaa)");
  key = '\0';
  String year = "";  
  while ((key != '#') || (year.toInt() < 2024 )) {
    key = keypad.getKey();
    if (key) {
      if (key >= '0' && key <= '9') {
        if (year.length() < 4) {
          year += key;
          lcd.setCursor(0, 1);
          lcd.print(year);
        }
      }
      else if (key == '*') { // Apagar último caractere
        if (year.length() > 0) {
          year.remove(year.length() - 1);
          lcd.setCursor(0, 1);
          lcd.print("    "); // Limpa a linha
          lcd.setCursor(0, 1);
          lcd.print(year);
        }
      }
    }
    delay(10);
  }
  resultado += year + "/" + month + "/" + day;

  String command = "CHECAR_HORARIO;" + resultado + "\n";
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Horarios marcado");
  lcd.setCursor(0, 1);
  lcd.print("nesse esse dia:");
  enviarComando(command , lcd);
  return resultado;
}

// Função para escolher a hora para marcar o horário
String Choose_Hour(Keypad keypad, LiquidCrystal_I2C lcd) {
  unsigned int number_of_informations = 1; // Hora

  // variáveis locais (antes estavam globais)
  unsigned long lastPressTime = 0;
  char lastKey = '\0';
  int charIndex = 0;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Escolha a hora:");
  char key = '\0';
  String hour = "";  
  while ((key != '#') || (hour.toInt() > 23 )) { 
    key = keypad.getKey();
    if (key) {
      if (key >= '0' && key <= '9') {
        if (hour.length() < 2) {
          hour += key;
          lcd.setCursor(0, 1);
          lcd.print(hour);
        }
      }
      else if (key == '*') { // Apagar último caractere
        if (hour.length() > 0) {
          hour.remove(hour.length() - 1);
          lcd.setCursor(0, 1);
          lcd.print("  "); // Limpa a linha
          lcd.setCursor(0, 1);
          lcd.print(hour);
        }
      }
    }
    delay(10);
  }
  
  return hour;
}
