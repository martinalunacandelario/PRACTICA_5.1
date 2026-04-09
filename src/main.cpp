#include <Arduino.h>      // Incluye la librería principal de Arduino para funciones como Serial, delay, etc.
#include <Wire.h>         // Incluye la librería Wire para comunicación I2C

void setup()              // Función de configuración que se ejecuta una vez al inicio
{ 
  Wire.begin();           // Inicializa la librería Wire como maestro I2C
  Serial.begin(115200);   // Inicia la comunicación serial a 115200 baudios
  while (!Serial);        // Espera hasta que se abra el monitor serie (necesario en Leonardo)
  Serial.println("\nI2C Scanner");  // Imprime un mensaje de inicio en el monitor serie
} 

void loop()               // Función principal que se repite indefinidamente
{ 
  byte error, address;    // Declara variables: error (código de error I2C) y address (dirección I2C a probar)
  int nDevices;           // Declara variable entera para contar cuántos dispositivos I2C se encontraron

  Serial.println("Scanning...");  // Imprime mensaje indicando que comienza el escaneo

  nDevices = 0;           // Inicializa el contador de dispositivos encontrados en 0

  for(address = 1; address < 127; address++ )  // Bucle para probar direcciones I2C de 1 a 126 (0 es broadcast, 127 reservado)
  { 
    // El i2c_scanner usa el valor de retorno de Wire.endTransmission() para ver
    // si algún dispositivo respondió a la dirección probada.

    Wire.beginTransmission(address);  // Inicia una transmisión I2C hacia la dirección actual
    error = Wire.endTransmission();   // Finaliza la transmisión y devuelve: 0=éxito, 1=buffer lleno, 2=NACK en dirección, 3=NACK en datos, 4=otro error

    if (error == 0)                   // Si no hubo error (dispositivo respondió)
    { 
      Serial.print("I2C device found at address 0x");  // Imprime mensaje de dispositivo encontrado
      if (address<16)                 // Si la dirección es menor a 16 (hexadecimal)
        Serial.print("0");            // Imprime un cero para que el número siempre tenga dos dígitos
      Serial.print(address,HEX);      // Imprime la dirección en formato hexadecimal
      Serial.println("  !");          // Imprime signos de exclamación al final
      nDevices++;                     // Incrementa el contador de dispositivos encontrados
    } 
    else if (error==4)                // Si el error es tipo 4 (error desconocido)
    { 
      Serial.print("Unknown error at address 0x");  // Imprime mensaje de error desconocido
      if (address<16)                 // Si la dirección es menor a 16
        Serial.print("0");            // Imprime un cero para formato de dos dígitos
      Serial.println(address,HEX);    // Imprime la dirección que causó el error
    }     
  } 

  if (nDevices == 0)                  // Si no se encontró ningún dispositivo I2C
    Serial.println("No I2C devices found\n");  // Imprime mensaje indicando que no hay dispositivos
  else                                // Si se encontró al menos un dispositivo
    Serial.println("done\n");         // Imprime mensaje de escaneo completado

  delay(5000);                        // Espera 5000 milisegundos (5 segundos) antes de realizar el próximo escaneo
}