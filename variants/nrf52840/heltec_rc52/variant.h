/*
 Heltec RadioCore RC52 (RC52-L62 V1.0)
 nRF52840-QIAA + HT-RA62A-HF (SX1262 + FEM) + NV3001B 128x220 TFT

 Ricavato da: schematico RC52-L62_V1.0.pdf (Heltec, 2026-07-27)
              HelTecAutomation/RadioCore_Library src/boards/heltec_rc52.h

 Copyright (c) 2014-2015 Arduino LLC.  All right reserved.
 Copyright (c) 2016 Sandeep Mistry All right reserved.
 Copyright (c) 2018, Adafruit Industries (adafruit.com)

 This library is free software; you can redistribute it and/or
 modify it under the terms of the GNU Lesser General Public
 License as published by the Free Software Foundation; either
 version 2.1 of the License, or (at your option) any later version.
 This library is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 See the GNU Lesser General Public License for more details.
*/

#ifndef _VARIANT_HELTEC_RC52_
#define _VARIANT_HELTEC_RC52_

/** Master clock frequency */
#define VARIANT_MCK (64000000ul)

#define USE_LFXO // X1 = 32.768 kHz (C20/C32 15pF)

#include "WVariant.h"

#ifdef __cplusplus
extern "C" {
#endif

// Number of pins defined in PinDescription array
#define PINS_COUNT (48)
#define NUM_DIGITAL_PINS (48)
#define NUM_ANALOG_INPUTS (1)
#define NUM_ANALOG_OUTPUTS (0)

/*
 * Display: NV3001B 128x220, bus SPI1
 * P2 pin  6 -> P0.30 SCK
 * P2 pin  7 -> P0.28 DC
 * P2 pin  8 -> P1.13 ENABLE (attivo LOW)
 * P2 pin  9 -> P0.09 BACKLIGHT (attivo HIGH)  [NFC1 -> serve CONFIG_NFCT_PINS_AS_GPIO]
 * P2 pin 10 -> P0.10 RST                      [NFC2 -> serve CONFIG_NFCT_PINS_AS_GPIO]
 * P2 pin 16 -> P1.04 CS
 * P2 pin 17 -> P1.02 MOSI
 */
#define HAS_SPI_TFT 1
#define HAS_SCREEN 1

#define NV3001B_SCK (0 + 30)
#define NV3001B_MOSI (32 + 2)
// Il pannello non ha MISO. L'API SPI del core Adafruit nRF52 pretende comunque
// un pin valido: P0.23 non e' portato su nessun connettore, si usa come dummy.
#define NV3001B_MISO (0 + 23)
#define NV3001B_CS (32 + 4)
#define NV3001B_DC (0 + 28)
#define NV3001B_RESET (0 + 10)
#define NV3001B_BL (0 + 9)
#define NV3001B_ENABLE (32 + 13) // alimentazione pannello, attiva LOW

#define SPI_FREQUENCY 8000000 // valore usato da RadioCore_Library per questo pannello
#define SPI_READ_FREQUENCY 8000000

#define TFT_WIDTH 128
#define TFT_HEIGHT 220
#define TFT_OFFSET_X 0
#define TFT_OFFSET_Y 0
#define TFT_INVERT true // Arduino_NV3001B::tftInit() chiama invertDisplay(true)
#define SCREEN_ROTATE   // 220x128 landscape (rotation 3)
#define SCREEN_TRANSITION_FRAMERATE 3
#define DISPLAY_FORCE_SMALL_FONTS

// alias usati da TFTDisplay.cpp / Backlight
#define TFT_BL NV3001B_BL
#define TFT_BACKLIGHT_ON HIGH

// Su 2.7.x TFTDisplay.cpp usa TFT_BLACK, che arriva dagli header TFT_eSPI/LovyanGFX:
// col percorso Arduino_GFX va definito dal variant. Su develop non serve piu'.
#ifndef TFT_BLACK
#define TFT_BLACK 0
#endif

/*
 * Buttons
 * S2 -> P1.10, pull-up 10K + 100nF, attivo LOW
 * S1 -> P0.18 (nRESET). Diventa PIN_BUTTON2 solo se il bootloader
 *       e' configurato per usare P0.18 come GPIO.
 */
#define PIN_BUTTON1 (32 + 10)

/*
 * LED
 * La RC52 non ha LED utente sul core board. Il WS2812 su P0.09 dichiarato in
 * RadioCore_Library e' in conflitto con la retroilluminazione del display:
 * su questa scheda P0.09 e' la backlight. Nessun LED definito.
 * LED_STATE_ON serve comunque: wiring_digital.c del core lo richiede.
 */
#define LED_STATE_ON 1

/*
 * Seriale esterna (P1 pin 27/29, P2 pin 11/12) - nessun chip USB-UART a bordo
 */
// Serial1 non usata: nessuna UART dedicata sulla scheda (niente GPS)
#define PIN_SERIAL1_RX (-1)
#define PIN_SERIAL1_TX (-1)

// Serial2 = UART esterna, e' la porta usata di default dal Serial Module
#define PIN_SERIAL2_RX (0 + 7) // net nRF_RX
#define PIN_SERIAL2_TX (0 + 8) // net nRF_TX

/*
 * I2C (portata sul connettore P1 40 pin)
 */
#define WIRE_INTERFACES_COUNT 1
#define PIN_WIRE_SDA (32 + 11) // P1.11
#define PIN_WIRE_SCL (0 + 2)   // P0.02

/*
 * SPI
 * SPI0 -> HT-RA62A-HF
 * SPI1 -> NV3001B
 */
#define SPI_INTERFACES_COUNT 2

#define PIN_SPI_MISO (0 + 14) // LOAR_MISO
#define PIN_SPI_MOSI (0 + 22) // LOAR_MOSI
#define PIN_SPI_SCK (0 + 25)  // LOAR_SCK

#define PIN_SPI1_MISO NV3001B_MISO
#define PIN_SPI1_MOSI NV3001B_MOSI
#define PIN_SPI1_SCK NV3001B_SCK

/*
 * LoRa - HT-RA62A-HF (SX1262 + front-end integrato)
 */
#define USE_SX1262
#define SX126X_CS (0 + 13) // LOAR_NSS
#define LORA_CS (0 + 13)
#define SX126X_DIO1 (0 + 11)   // DIO1
#define SX126X_BUSY (0 + 24)   // LORA_BUSY
#define SX126X_RESET (32 + 0)  // LOAR_NRSET (P1.00)
#define SX126X_DIO2_AS_RF_SWITCH // DIO2 e' interno al modulo, pilota il path TX/RX del FEM
#define SX126X_DIO3_TCXO_VOLTAGE 1.8 // HT-RA62 ha TCXO interno

/*
 * Front-end RF
 * VDD_FEM e' generato da U14 (TLV75733PDBVR) abilitato da VFEM_Ctrl.
 * Struttura di controllo identica al KCT8103L della Heltec T096:
 *   LORA_PA_POWER          = VFEM_Ctrl    (LDO enable)
 *   LORA_KCT8103L_PA_CSD   = FEM_EN       (chip enable, HIGH = on)
 *   LORA_KCT8103L_PA_CTX   = FEM_LNA_Ctrl (LOW = RX con LNA, HIGH = RX bypass)
 * NON VERIFICATO: la sigla del FEM dentro l'HT-RA62A non e' documentata
 * pubblicamente. Se il comportamento CTX risultasse invertito, scambiare i
 * livelli in LoRaFEMInterface.
 */
#define USE_KCT8103L_PA
/*
 * Curva di guadagno del PA. NON MISURATA su RC52: sono i valori della
 * Heltec Mesh Node T096 (stessa famiglia di FEM, stesso SX1262 a 22 dBm).
 * Il firmware sottrae questo guadagno dalla potenza richiesta: se il guadagno
 * reale fosse piu' alto di quello dichiarato, il nodo trasmetterebbe oltre il
 * limite impostato. Da rimisurare prima di qualsiasi uso non da banco.
 */
#define NUM_PA_POINTS 22
#define TX_GAIN_LORA 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 13, 13, 13, 12, 11, 10, 9, 8, 7

#define LORA_PA_POWER (0 + 16)
#define LORA_KCT8103L_PA_CSD (0 + 26)
#define LORA_KCT8103L_PA_CTX (32 + 7)

/*
 * Batteria
 * Q3 (AO3401A) collega VBAT al partitore R17 390K / R18 100K solo quando
 * ADC_Ctrl e' HIGH (Q2 S9013 tira il gate di Q3 a massa).
 * ADC_IN = P0.31 = AIN7.
 * Rapporto partitore = (390 + 100) / 100 = 4.90
 */
#define ADC_CTRL (0 + 4)
#define ADC_CTRL_ENABLED HIGH
#define BATTERY_PIN (0 + 31)
#define ADC_RESOLUTION 14

#define BATTERY_SENSE_RESOLUTION_BITS 12
#define BATTERY_SENSE_RESOLUTION 4096.0
#undef AREF_VOLTAGE
#define AREF_VOLTAGE 3.0
#define VBAT_AR_INTERNAL AR_INTERNAL_3_0
#define ADC_MULTIPLIER (4.90F) // da tarare sul pezzo reale

// P0.31 = LPCOMP AIN7
#define BATTERY_LPCOMP_INPUT NRF_LPCOMP_INPUT_7
#define BATTERY_LPCOMP_THRESHOLD NRF_LPCOMP_REF_SUPPLY_2_8

#define HAS_RTC 0
#define HAS_GPS 0

#ifdef __cplusplus
}
#endif

#endif // _VARIANT_HELTEC_RC52_
