#ifndef SERVER_H
#define SERVER_H

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Arduino.h>  // precisa disso para usar Serial
#include <SPI.h>

String enviarComando(String cmd, LiquidCrystal_I2C lcd);


#endif