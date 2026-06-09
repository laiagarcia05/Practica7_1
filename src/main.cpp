#include <Arduino.h>
#include "AudioGeneratorAAC.h"
#include "AudioOutputI2S.h"
#include "AudioFileSourcePROGMEM.h"
#include "sampleaac.h"

AudioFileSourcePROGMEM *in;
AudioGeneratorAAC *aac;
AudioOutputI2S *out;

void setup() {
  Serial.begin(115200);
  delay(1000); // Pausa para que el monitor serie cargue bien
  Serial.println("Iniciando reproductor AAC...");

  // 1. Fuente de audio: usamos el array 'sampleaac' definido en el .h
  in = new AudioFileSourcePROGMEM(sampleaac, sizeof(sampleaac));

  // 2. Generador/Decodificador AAC
  aac = new AudioGeneratorAAC();

  // 3. Salida I2S
  out = new AudioOutputI2S();

  // Ajustes de salida para ESP32-S3
  out->SetGain(0.125);             // Volumen (0.0 a 4.0)
  out->SetPinout(16, 17, 18);      // BCLK=16, LRC=17, DIN=18

  // Iniciamos la reproducción
  if (!aac->begin(in, out)) {
    Serial.println("Error: No se pudo iniciar el decodificador AAC");
  }
}

void loop() {
  // Si el audio se está reproduciendo, ejecutamos el loop del decodificador
  if (aac->isRunning()) {
    if (!aac->loop()) {
      aac->stop();
      Serial.println("Reproducción finalizada.");
    }
  } else {
    // Cuando termina, imprime el mensaje de la práctica cada segundo
    Serial.printf("Sound Generator\n");
    delay(1000);
  }
}