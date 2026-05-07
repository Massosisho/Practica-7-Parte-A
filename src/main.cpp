#include <Arduino.h>
#include "AudioGeneratorAAC.h"
#include "AudioOutputI2S.h"
#include "AudioFileSourcePROGMEM.h"
#include "sampleaac.h"

AudioFileSourcePROGMEM *in = nullptr;
AudioGeneratorAAC *aac = nullptr;
AudioOutputI2S *out = nullptr;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Iniciando reproduccion AAC desde memoria interna...");

  in = new AudioFileSourcePROGMEM(sampleaac, sizeof(sampleaac));
  aac = new AudioGeneratorAAC();
  out = new AudioOutputI2S();

  out->SetGain(0.5);
  out->SetPinout(26, 25, 22);   // BCLK, LRC, DIN

  if (aac->begin(in, out)) {
    Serial.println("Reproduccion iniciada correctamente");
  } else {
    Serial.println("Error al iniciar el generador AAC");
  }
}

void loop() {
  if (aac && aac->isRunning()) {
    if (!aac->loop()) {
      aac->stop();
      Serial.println("Reproduccion finalizada");
    }
  } else {
    Serial.println("Sound Generator");
    delay(1000);
  }
}