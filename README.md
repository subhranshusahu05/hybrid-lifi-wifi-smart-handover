# Hybrid LiFi–WiFi with Smart Handover

**6th Semester Product Development Project (PFPD-1) | Group-02**  
**Institution:** Parala Maharaja Engineering College (PMEC), Berhampur, Odisha  
**University:** Biju Patnaik University of Technology (BPUT), Rourkela  
**Supervisor:** Mr. Dipti Ranjan Swain

## Overview
A hybrid wireless communication prototype that pairs **Li-Fi** (optical primary link) with **Wi-Fi** (ESP8266 UDP fallback) and smart handover so data stays connected when the light path is blocked.

## Project Media


### Project Photos

<img width="696" height="530" alt="image" src="https://github.com/user-attachments/assets/38cd5cc1-b40d-4832-a9fd-4b13cf85f9e0" />
<img width="582" height="683" alt="image" src="https://github.com/user-attachments/assets/2cfb95c6-4e28-467e-86cb-26d5c635f749" />
<img width="794" height="782" alt="image" src="https://github.com/user-attachments/assets/c36fc330-bd69-40cd-9b04-bdcf62788c7e" />
<img width="800" height="732" alt="image" src="https://github.com/user-attachments/assets/78c55784-d07a-4886-8434-22b6e3060db7" />


### Demo GIF 
<img width="400" height="225" alt="Video Project 42 (2)" src="https://github.com/user-attachments/assets/7f1da3c8-20ee-4982-8416-de021e1e382a"/>


### YouTube Demonstration
* **Watch Full Demo:** [Hybrid LiFi–WiFi with Smart Handover (YouTube)](https://youtu.be/5YCFaXH14AI?si=EPsdFXx-N8qYSOQi)

## Files in This Repository (`adding files/`)
* `Transmitter — Arduino Uno.cpp` — Li-Fi LED modulation and `SoftwareSerial` link to the transmitter ESP8266
* `Transmitter — ESP8266.cpp` — Wi-Fi UDP transmitter and `ACK`/`NACK` handover coordinator
* `Receiver — Arduino Uno.cpp` — BPW34/Li-Fi decoding, I2C LCD output, and handover feedback
* `Receiver — ESP8266.cpp` — Wi-Fi UDP receiver and `ACK`/`NACK` forwarding
* `C# Windows Forms Controller.cs` — Desktop serial control and status UI
* `PFPD final.pdf` — Final PFPD-1 project report
* `PPD PPT.pptx` — Project presentation slides

## Notes
* Update Wi-Fi credentials (`ssid`, `password`) and the receiver ESP8266 `IPAddress` before flashing.
* Keep serial baud rates aligned between the desktop app and the Arduino/ESP8266 firmware, and share a common ground across the hardware.

## Group-02 Members
| Name | Registration No. |
| :--- | :--- |
| Ashishayan Pattanayak | 2301109373 |
| Chandrasekhar Nahak | 2301109384 |
| Debasish Tripathy | 2301109385 |
| Rashmi Ranjan Ojha | 2301109412 |
| Subhranshu Sekhar Sahu | 2301109434 |
| Sunidhi Choudhury | 2301109435 |
| Swadhin Roul | 2301109436 |
| Swagatika Parida | 2301109437 |
