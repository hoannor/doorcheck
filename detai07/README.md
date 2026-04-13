# RFID Library Access System

## Hardware
- Arduino Uno
- RC522
- HC-05
- buzzer

## Arduino pins
RC522:
- SDA -> D10
- SCK -> D13
- MOSI -> D11
- MISO -> D12
- RST -> D9
- 3.3V -> 3.3V

HC-05:
- TX -> D2
- RX -> D3

Buzzer:
- + -> D7
- - -> GND

## Run desktop monitor
```bash
pip install -r requirements.txt
python main.py
``` 