# Diagrama e ligações elétricas — RoboStronda

![Diagrama de pinos](diagrama_pinos.svg)

| Origem | Destino |
|---|---|
| GPIO25 | TB6612FNG AIN1 |
| GPIO26 | TB6612FNG AIN2 |
| GPIO33 | TB6612FNG PWMA |
| GPIO16 | TB6612FNG BIN1 |
| GPIO17 | TB6612FNG BIN2 |
| GPIO18 | TB6612FNG PWMB |
| GPIO27 | TB6612FNG STBY |
| GPIO23 | HC-SR04 TRIG |
| GPIO22 | HC-SR04 ECHO (nível de 3,3 V) |
| GPIO34 | TCRT5000 frontal DO |
| GPIO36 (SP/VP, SENSOR_VP) | TCRT5000 traseiro DO |
| AO1/AO2 da ponte H | Motor A (esquerdo) |
| BO1/BO2 da ponte H | Motor B (direito) |
| Bateria positiva após chave | VM da ponte H e IN+ LM2596 |
| Bateria negativa | IN− LM2596 e GND comum |
| LM2596 OUT+ regulado para 5 V | VIN/5V da placa ESP32 |
| LM2596 OUT− | GND comum |
| ESP32 3V3 | VCC lógico da ponte H e alimentação dos TCRT5000 |
| GND comum | ESP32, ponte H, sensores e LM2596 |

