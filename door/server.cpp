#include "server.h"

// Função para enviar comandos ao servidor, receber a resposta e mostra-la no LCD
String enviarComando(String cmd, LiquidCrystal_I2C lcd) {
  cmd.trim();
  Serial.println(cmd);
  delay(500);

  String resposta = "";
  unsigned long start = millis();
  while (millis() - start < 1500) {
    while (Serial.available()) {
      char c = (char)Serial.read();
      resposta += c;
    }
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  if (resposta.length() > 16) {
    lcd.print(resposta.substring(0, 16));
  } else {
    lcd.print(resposta);
  }

  if (resposta.length() > 16) {
    lcd.setCursor(0, 1);
    lcd.print(resposta.substring(16, std::min((int)resposta.length(), 32)));
  }

  delay(1000);
  return resposta;
}
