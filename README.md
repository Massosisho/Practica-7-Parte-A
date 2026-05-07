

## Overview

This project demonstrates how to reproduce digital audio stored in the internal memory of an ESP32 using the I2S communication protocol. The ESP32 sends the audio data to a MAX98357 I2S amplifier, which converts the digital signal into analog audio and amplifies it for playback through a speaker.

## Objective

The objective of this part of the practice is to understand how the ESP32 can be used as an I2S audio source and how an external I2S amplifier can be used to reproduce digital audio without using an SD card or external storage.

## Hardware Used

* ESP32 Espressif Dev Module
* MAX98357 I2S audio amplifier
* Speaker
* Jumper wires
* USB cable
* Visual Studio Code with PlatformIO

## Wiring

| ESP32 Pin | MAX98357 Pin | Function           |
| --------- | ------------ | ------------------ |
| GPIO 26   | BCLK         | Bit clock          |
| GPIO 25   | LRC / LRCLK  | Left-right clock   |
| GPIO 22   | DIN          | Digital audio data |
| 3V3 / 5V  | VIN          | Power supply       |
| GND       | GND          | Common ground      |
| 3V3 / VIN | SD           | Amplifier enable   |

The SD pin on the MAX98357 must be connected to a HIGH level. If this pin is left floating or connected to GND, the amplifier may remain disabled and no sound will be produced.

## Software Configuration

The project was developed using PlatformIO with the Arduino framework for ESP32. The ESP8266Audio library is used to read and decode the audio data stored in memory.

The audio sample is included in the project as a header file called sampleaac.h. This file contains the audio data as an array, allowing the ESP32 to play the sound directly from internal memory.

## Operation

When the program starts, the ESP32 initializes the serial monitor, loads the audio data from sampleaac.h, creates the AAC decoder, and configures the I2S output pins.

The ESP32 then sends the decoded audio samples through the I2S bus using three signals: BCLK, LRC and DIN. The MAX98357 receives these digital signals, converts them into an analog signal and amplifies the output for the connected speaker.

Once the audio playback has finished, the program prints the message “Sound Generator” through the serial monitor.

## Serial Monitor Output

Expected output:

Starting audio from internal memory
Sound Generator
Sound Generator
Sound Generator

The message “Sound Generator” indicates that the audio playback has finished and the program has entered the waiting state.

## Troubleshooting

During the development of the project, the main issues were related to missing audio data, library compatibility and amplifier wiring. The sampleaac.h file must be placed correctly in the include folder. The MAX98357 must share GND with the ESP32, and its SD pin must be connected to a HIGH level. The output gain was also increased to obtain a clear sound level from the speaker.

## Conclusion

This first part of the practice successfully demonstrates audio playback from the ESP32 internal memory using the I2S protocol. The MAX98357 module simplifies the audio output stage by handling digital-to-analog conversion and amplification. This setup confirms that the ESP32 is suitable for basic digital audio applications using I2S communication.
