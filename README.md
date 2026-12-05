# LONOTag

_Hello everyone!_

<img width="529" height="475" alt="image" src="https://github.com/user-attachments/assets/7b8d5f6f-0840-43e7-be0f-dd1460a47819" />

So **LonoTag** is a spin off of the Kodak Slidetag but without the tracking features. Built around a **Seeed Studio XIAO nRF52840** and a **1.54-inch E Ink display by Waveshare**, it holds crisp color photos with zero standby screen power and lets you upload new pictures wirelessly from any phone or computer using the app.


## Features

* **6-Color E Ink Display:** Uses a bare `240 × 240` pixel **Waveshare 1.54" E-Paper (E) Spectra 6** panel (Black, White, Yellow, Red, Blue, Green) that shows images without drawing power.
* **Ultra-Low-Power Hardware Design:** Incorporates a high-side MOSFET load switch (`SI2301` + `BSS138`) that completely cuts `3.3V` power to the E Ink boost converter during deep sleep (`~5 µA` standby draw), giving months of battery life on a tiny 200 mah LiPo cell.
* **8-Slot Onboard Flash Gallery:** Stores up to 8 compressed `28.8 KB` images in the XIAO nRF52840's built-in 2MB QSPI flash memory.
* **Single-Button Control:**
  * **Short Press:** Wakes from deep sleep, cycles to the next saved photo slot, refreshes the screen, and powers back down.
  * **Long Press (2 seconds):** Wakes Bluetooth Low Energy (`LonoTag`) for 2 minutes to accept new photo uploads.
* **Web Bluetooth Uploader :** Single-file HTML/JS web app that crops, pans, zooms and streams images over BLE.
* **Interchangeable Magnetic Slide Bezels:** Uses siz `3 × 1 mm` N52 neodymium magnets in the corners so you can snap on different 3D-printed retro slide frames.

## Getting Started

### 1. Flashing the Firmware (`Firmware/LonoTag.ino`)
1. Open **Arduino IDE** and install the **`Seeed nRF52 Boards`** board package (select **Seeed XIAO nRF52840**).
2. Install **`Adafruit SPIFlash`** and **`SdFat - Adafruit Fork`** via the Arduino Library Manager.
3. Connect the XIAO nRF52840 via USB-C and upload **`Firmware/LonoTag.ino`**.

### 2. Uploading Photos (`index.html`)
1. Open **`index.html`** in your web browser.
2. Click **1. Choose Photo**, drag to pan, and adjust the **Zoom** slider to preview the live 6-color dithered result.
3. Hold the physical button on your **LonoTag** for **2 seconds** until the blue LED turns on, click **2. Connect LonoTag (BLE)**, and click **3. Send to Keychain**.

## Assembly Guide

1. **Top-Side SMD Assembly:** Assemble all `0402`/`0603`/`0805` passives, `MBR0530` diodes, `SOT-23` MOSFETs, `47 µH` inductor, and the 24-pin `0.5 mm` FPC connector (`J1`).
2. **Bottom-Side Hand Soldering:** Align the standard **Seeed Studio XIAO nRF52840** flat on the `U1` footprint (USB-C facing outward), tack the castellated edge pads and underside `VBAT`/`GND` pads, and solder `SW1` and the `3.7V` LiPo leads (`TP1 = VBAT+`, `TP2 = GND-`).
3. **Display Mounting:** Adhere the bare 1.54" Spectra 6 glass flat onto the back side of the PCB using thin `0.15 mm` double-sided acrylic tape, wrap the 24-pin flex ribbon cleanly around the board edge, and lock it into `J1`.
4. **Magnetic Enclosure:** Press-fit four `3 × 1 mm` N52 neodymium magnets into the corners of the main 3D-printed housing and four matching-polarity magnets into the removable front slide bezel.

## CAD
https://cad.onshape.com/documents/476e58f6717b243f6d71725b/w/42ee648657f337d7388eb206/e/a104dc3db7aa731619ad3a1a?renderMode=0&uiState=6b140c42db94dc7119d79c3f

## Bill of Materials (BOM)

| Part | Type | Quantity | Unit price (USD) | Line total (USD) | Link | Vendor | Funding | Notes | Designator |
| :--- | :--- | :---: | :---: | :---: | :--- | :--- | :--- | :--- | :--- |
| 10uF 25V 0603 Capacitor | Part | 1 | 0.28 | 0.28 | https://digikey.my | | Grant | | C1 |
| 100nF 50V 0603 Capacitor | Part | 1 | 0.14 | 0.14 | https://digikey.my | | Grant | | C2 |
| 1uF 50V 0603 Capacitor | Part | 4 | 0.34 | 1.36 | https://digikey.my | | Grant | | C3, C4, C5, C6 |
| 1uF 25V 0402 Capacitor | Part | 9 | 0.19 | 1.71 | https://digikey.my | | Grant | | C7, C8, C9, C10, C11, C12, C13, C14, C15 |
| MBR0530 Schottky Diode (SOD-123) | Part | 3 | 0.31 | 0.93 | https://digikey.my | | Grant | | D1, D2, D3 |
| 24-Pin 0.5mm FPC Connector | Part | 1 | 2.41 | 2.41 | https://digikey.my | | Grant | | J1 |
| 47uH 4018 Shielded Power Inductor | Part | 1 | 0.37 | 0.37 | https://digikey.my | | Grant | | L1 |
| BSS138 N-Channel MOSFET (SOT-23) | Part | 1 | 0.35 | 0.35 | https://digikey.my | | Grant | | Q1 |
| SI2301 P-Channel MOSFET (SOT-23) | Part | 1 | 0.76 | 0.76 | https://digikey.my | | Grant | | Q2 |
| AO3400A N-Channel MOSFET (SOT-23) | Part | 1 | 0.52 | 0.52 | https://digikey.my | | Grant | | Q3 |
| 10kOhm 0603 Resistor | Part | 1 | 0.10 | 0.10 | https://digikey.my | | Grant | | R1 |
| 100kOhm 0603 Resistor | Part | 2 | 0.10 | 0.20 | https://digikey.my | | Grant | | R2, R3 |
| 1MOhm 0603 Resistor | Part | 1 | 0.10 | 0.10 | https://digikey.my | | Grant | | R4 |
| 2.2Ohm 0805 Resistor | Part | 1 | 0.13 | 0.13 | https://digikey.my | | Grant | | R5 |
| SMD Tactile Pushbutton Switch | Part | 1 | 0.58 | 0.58 | https://digikey.my | | Grant | | SW1 |
| Seeed Studio XIAO nRF52840 | Part | 1 | 9.90 | 9.90 | https://shopee.com.my | | Grant | | U1 |
| 1.54-inch 6-Color E-Paper Raw Display | Part | 1 | 7.49 | 7.49 | https://waveshare.com | | Grant | | Display |
| 3.7V 120mAh 601230 LiPo Battery | Part | 1 | 2.50 | 2.50 | https://shopee.com.my | | Paying myself | | Battery |
| 3x1mm N52 Neodymium Disc Magnets | Part | 16 | 0.115 | 1.84 | https://shopee.com.my | | Paying myself | | Magnets |
| PCB | PCB | 1 | 4.00 | 4.00 | https://jlcpcb.com | | Grant | | |
| PCB Assembly Fee | Tax or fee | 1 | 63.41 | 63.41 | https://jlcpcb.com | | Grant | | |
| PCB Shipping Fee (UPS Worldwide Express Saver) | Shipping | 1 | 9.10 | 9.10 | https://jlcpcb.com | | Grant | | |
| 3D printing | 3D printed | 1 | 5.00 | 5.00 | https://hackclub.com | | Grant | | |
| **Total** | | | | **113.18** | | | | | |
| **Grant total** | | | | **108.84** | | | | | |

## Schematics

<img width="880" height="388" alt="image" src="https://github.com/user-attachments/assets/fd9ddab1-1e31-480c-930f-699ab68b2a42" />

<img width="713" height="464" alt="image" src="https://github.com/user-attachments/assets/722e1f9f-2e94-475a-98d6-483c833d6b24" />

## PCB

<img width="410" height="401" alt="image" src="https://github.com/user-attachments/assets/b1acdc2e-87de-439b-ae18-0201486953eb" />

<img width="632" height="591" alt="image" src="https://github.com/user-attachments/assets/75a3be26-fa34-42f0-83e5-7c5568a11c6f" />

<img width="606" height="562" alt="image" src="https://github.com/user-attachments/assets/e26c3057-a11c-4a69-ac51-e21bf0bce1c5" />

## CAD

<img width="529" height="475" alt="image" src="https://github.com/user-attachments/assets/c1d7a70b-c6ec-4f37-924f-d0ac2ee6ffe8" />

<img width="433" height="449" alt="image" src="https://github.com/user-attachments/assets/5b359a8b-afed-4ad6-bf86-7c7f3d648dad" />

<img width="447" height="433" alt="image" src="https://github.com/user-attachments/assets/93865c83-aa81-42b0-aa92-50bdc850aca4" />
