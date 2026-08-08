# Heltec RadioCore RC52 (HT-RA62A-HF) — Meshtastic

Porting Meshtastic per il modulo **Heltec RadioCore RC52**: nRF52840 + modulo LoRa
**HT-RA62A-HF** (SX1262 + front-end integrato) + display TFT **NV3001B 128×220**.

**Stato: funzionante e verificato su hardware** (2026-08-08).
Base firmware: `meshtastic/firmware` tag **`v2.7.26.54e0d8d`**.
Radio, BLE, display, backlight, pulsante utente e lettura batteria attivi.
RAM 40.9% (101 836 B) · Flash 87.8% (715 408 B).

---

## Contenuto della cartella

```
RC52-RA62-HF/
├── README.md                                   questo file
├── boards/
│   └── heltec_rc52.json                        board definition PlatformIO (Adafruit BSP, S140 6.1.1)
├── variants/nrf52840/heltec_rc52/
│   ├── variant.h                               pinout e feature della scheda
│   ├── variant.cpp                             init GPIO del variant
│   └── platformio.ini                          env di build `heltec-rc52`
└── patches/
    └── meshtastic-v2.7.26-heltec-rc52.patch    patch per l'albero sorgente (3 file, vedi sotto)
```

La patch modifica tre file del firmware:

| File | Perché |
|---|---|
| `src/graphics/TFTDisplay.cpp` | driver NV3001B via Arduino_GFX (fork Heltec `Quency-D/Arduino_GFX`), init pannello su SPI1, ramo `HELTEC_RC52` in tutti i punti già previsti per `HACKADAY_COMMUNICATOR` |
| `src/main.cpp` | aggiunge `HELTEC_RC52` ai due gate `#if defined(...)` che creano e avviano lo Screen per i TFT SPI (senza, lo screen esiste solo se lo scan I²C trova un OLED — sulla RC52 non c'è nulla su I²C) |
| `src/graphics/Screen.cpp` | aggiunge `HELTEC_RC52` alla selezione del driver (`dispdev = new TFTDisplay`) e al flip verticale |

---

## Prerequisiti

- **PlatformIO Core** ≥ 6.x (`pip install platformio` o installer ufficiale)
- **git**
- Facoltativo ma consigliato: **CLI Meshtastic** (`pip install meshtastic`) per configurare e verificare il nodo

Non serve alcun probe SWD: la scheda arriva con bootloader compatibile Adafruit
(enumera con VID `0x239A`) e si flasha via USB in DFU seriale o UF2.

## Compilazione

```bash
# 1. clona il firmware al tag testato
git clone --depth 1 --branch v2.7.26.54e0d8d --recurse-submodules --shallow-submodules \
    https://github.com/meshtastic/firmware.git
cd firmware

# 2. copia i file della scheda (dalla cartella RC52-RA62-HF)
cp -r ../RC52-RA62-HF/variants/nrf52840/heltec_rc52 variants/nrf52840/
cp ../RC52-RA62-HF/boards/heltec_rc52.json boards/

# 3. applica la patch
git apply ../RC52-RA62-HF/patches/meshtastic-v2.7.26-heltec-rc52.patch

# 4. compila
pio run -e heltec-rc52
```

Artefatti in `.pio/build/heltec-rc52/`: `firmware-heltec-rc52-2.7.26.54e0d8d.uf2`,
`.hex`, `.zip` (pacchetto DFU) e `-ota.zip`.

## Flash

**Via DFU seriale (consigliato, tutto automatico):**

```bash
pio run -e heltec-rc52 -t upload --upload-port /dev/cu.usbmodemXXXXXXX
```

Il touch a 1200 bps riavvia da solo la scheda in bootloader ("Device programmed" a fine flash).
Su macOS la porta è `/dev/cu.usbmodem*`; su Linux `/dev/ttyACM*`.

**Via UF2 (alternativa manuale):** doppio click sul tasto RST → si monta un drive USB →
trascinarci dentro il file `.uf2`.

## Prima configurazione

Al primo avvio la regione è UNSET e la radio non trasmette. Impostarla:

```bash
meshtastic --port /dev/cu.usbmodemXXXXXXX --set lora.region EU_868
```

(il nodo si riavvia da solo). Verifica:

```bash
meshtastic --port /dev/cu.usbmodemXXXXXXX --info
```

Attesi: `"pioEnv": "heltec-rc52"`, `"firmwareVersion": "2.7.26.54e0d8d"`, `hwModel NRF52_UNKNOWN`
(il variant usa `PRIVATE_HW`/255: va bene per build personali, per un PR upstream serve un ID
assegnato nei protobuf Meshtastic). Il nodo è visibile via BLE come "Meshtastic XXXX" (PIN 123456).

Nel log di boot seriale (115200 baud) il display deve produrre:

```
DEBUG | TFTDisplay!
INFO  | Do TFT init
INFO  | Power to TFT Backlight
DEBUG | TFT Success!
INFO  | Turn on screen
```

---

## Hardware

| Blocco | Componente | Note |
|---|---|---|
| MCU | nRF52840-QIAA | XTAL 32 MHz + 32.768 kHz → `USE_LFXO` |
| LoRa | HT-RA62A-HF | SX1262 + FEM integrato, TCXO interno (DIO3 a 1.8 V), DIO2 = RF switch |
| Display | NV3001B 128×220 IPS, SPI1 a 8 MHz | sull'hat display (connettore P2), rotation 3 → 220×128 |
| USB | USB-C nativo nRF52840 | nessun chip USB-UART |
| Batteria | LGS4056HDA charger, partitore 390K/100K su P0.31 | LED arancio CHRG/DONE |
| Debug | P4 = SWDIO/SWDCLK, P5 = nRF_RST | non necessario per il flash |

Non presenti: GPS, flash SPI esterna, LED utente, sensori I²C, touch
(le linee I²C P1.11/P0.02 stanno solo sul connettore board-to-board da 40 pin, non usato dall'hat).

### Pinout usato dal firmware

Notazione: `P0.xx = (0 + xx)`, `P1.xx = (32 + xx)`.

**LoRa (HT-RA62A-HF)**

| Segnale | GPIO | Define |
|---|---|---|
| NSS | P0.13 | `SX126X_CS` |
| MISO | P0.14 | `PIN_SPI_MISO` |
| MOSI | P0.22 | `PIN_SPI_MOSI` |
| SCK | P0.25 | `PIN_SPI_SCK` |
| DIO1 | P0.11 | `SX126X_DIO1` |
| BUSY | P0.24 | `SX126X_BUSY` |
| NRESET | P1.00 | `SX126X_RESET` |
| FEM EN | P0.26 | `LORA_KCT8103L_PA_CSD` |
| FEM LNA_Ctrl | P1.07 | `LORA_KCT8103L_PA_CTX` |
| VFEM_Ctrl (EN LDO) | P0.16 | `LORA_PA_POWER` |

**Display (NV3001B, bus SPI1)**

| Segnale | GPIO | Note |
|---|---|---|
| SCK | P0.30 | |
| MOSI | P1.02 | |
| MISO | P0.23 | dummy: il pannello non ha MISO, P0.23 non è cablato; l'API SPI del core pretende un pin valido |
| CS | P1.04 | |
| DC | P0.28 | |
| RST | P0.10 | **pin NFC2** |
| BACKLIGHT | P0.09 | **pin NFC1**, attivo HIGH |
| ENABLE | P1.13 | alimentazione pannello, attivo **LOW** |

**Altro**

| | GPIO | Note |
|---|---|---|
| Pulsante User (S2) | P1.10 | attivo LOW, `PIN_BUTTON1` |
| ADC batteria | P0.31 (AIN7) | `ADC_MULTIPLIER 4.90` teorico |
| ADC enable | P0.04 | attivo HIGH |
| UART esterna | TX P0.08 / RX P0.07 | mappata su `Serial2` |
| I²C (solo conn. 40 pin) | SDA P1.11 / SCL P0.02 | nessun dispositivo a bordo |

---

## I tre bug risolti per far partire il display

Documentati perché chi porta il variant su una versione più nuova del firmware li rincontra:

1. **`HAS_SCREEN` mancante nel variant.** In `configuration.h` il default è 0: l'intero
   blocco di creazione dello Screen in `main.cpp` viene compilato via e nel log di boot
   non compare nessuna riga di display. Il variant deve definire `HAS_SCREEN 1`.
2. **`HELTEC_RC52` assente dai gate dei TFT SPI.** `main.cpp` (creazione + `screen->setup()`)
   e `Screen.cpp` (istanza `TFTDisplay` + flip) elencano esplicitamente le board con TFT SPI;
   una board fuori lista ottiene lo screen solo se lo scan I²C trova un OLED. La patch
   aggiunge `|| defined(HELTEC_RC52)` nei 4 punti.
3. **Flag NFC scritto male.** Il core Nordic/Adafruit controlla `CONFIG_NFCT_PINS_AS_GPIOS`
   (con la S finale): con `CONFIG_NFCT_PINS_AS_GPIO` il codice che riprogramma la UICR e
   libera P0.09/P0.10 (backlight e reset display) non viene mai compilato.

## Limiti noti / da verificare

- **Curva di guadagno del PA copiata dalla Heltec T096**, non misurata sulla RC52.
  Il firmware sottrae questo guadagno dalla potenza richiesta (es. 27 dBm richiesti −
  13 dB dichiarati = 14 dBm al SX1262): se il guadagno reale differisce, la potenza
  emessa non corrisponde a quella impostata. Da misurare prima dell'uso fuori dal banco.
- **`ADC_MULTIPLIER 4.90`** è il valore teorico del partitore: la percentuale batteria
  va tarata sul pezzo.
- **Polarità di `FEM_LNA_Ctrl` non confermata**: se la sensibilità in ricezione risulta
  bassa rispetto a un altro nodo, provare a invertirla (LOW = LNA, HIGH = bypass).
- **Datasheet HT-RA62A non pubblico**: TCXO 1.8 V e struttura del FEM sono dedotti dal
  modulo base HT-RA62 e dallo schematico (identico al KCT8103L della T096).
- **S1 è il tasto reset** (P0.18): utilizzabile come secondo pulsante solo riconfigurando
  il bootloader.
- `hw_model = PRIVATE_HW (255)`: per un merge upstream serve l'ID assegnato da Meshtastic.

## Fonti

- Schematico `RC52-L62_V1.0.pdf` (cartella progetto)
- `HelTecAutomation/RadioCore_Library` → `src/boards/heltec_rc52.h`, esempio `NV3001B_Display`
- Fork display: `https://github.com/Quency-D/Arduino_GFX` (driver `Arduino_NV3001B`)
- Analisi completa del porting: `../heltec_rc52_meshtastic/RC52_meshtastic_scheda_dati.md`
  (nota: i file in quella cartella sono la versione **precedente al fix del display**;
  questa cartella li sostituisce)
