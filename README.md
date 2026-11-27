## 🔗 Repositório oficial do projeto

**Link do projeto:** https://github.com/diogogil01/RoboStronda

# RoboStronda — Robô de sumô autônomo

**Universidade do Vale do Paraíba (UNIVAP)**  
Engenharia da Computação — Projeto em Sistemas Embarcados — 2º semestre de 2026

**Equipe:** Diogo Gil de Oliveira (02320513), Eduardo Peron (02320356) e Gustavo Albano Nunes (02320067).

## Objetivo

Implementar um robô de sumô autônomo utilizando o ESP32, com reconhecimento de adversários, detecção da borda da arena e controle independente dos motores. O firmware é desenvolvido em C com o ESP-IDF, sem dependências do Arduino.

## Arquitetura

- ESP32-WROOM-32: processamento e controle.
- TB6612FNG: acionamento de dois motores DC N20 de 12 V.
- HC-SR04 frontal: medição de distância.
- Dois TCRT5000: detecção digital das bordas, na frente e atrás.
- Bateria LiPo 3S (11,1 V nominal), chave liga/desliga e conversor LM2596 (5 V para a placa ESP32).

## Estratégia de controle

O firmware configura os GPIOs, mantém os motores desligados por cinco segundos e inicia o modo autônomo. Os sensores infravermelhos têm prioridade: quando uma borda é detectada, o robô executa uma manobra de evasão. Se ambas forem detectadas, interrompe o movimento. Com a arena livre, o HC-SR04 mede a distância; um alvo a até 40 cm aciona o avanço. Na ausência de alvo válido, o robô gira para buscar o adversário. A leitura ultrassônica tem timeout e intervalo entre disparos.

## Pinagem

| Componente | Sinal | ESP32 |
|---|---|---|
| TB6612FNG | AIN1 / AIN2 / PWMA | GPIO25 / GPIO26 / GPIO33 |
| TB6612FNG | BIN1 / BIN2 / PWMB | GPIO16 / GPIO17 / GPIO18 |
| TB6612FNG | STBY | GPIO27 |
| HC-SR04 frontal | TRIG / ECHO | GPIO23 / GPIO22 |
| TCRT5000 frontal | DO | GPIO34 |
| TCRT5000 traseiro | DO | GPIO36 (SP/VP) |

As saídas AO dos TCRT5000 não são utilizadas. Os motores são conectados a AO1/AO2 e BO1/BO2 da ponte H. O GPIO27 controla o STBY; não deve ser ligado diretamente a 3,3 V ao mesmo tempo. Todos os módulos compartilham GND. Consulte [diagrama de pinos](docs/diagrama_pinos.svg) e [ligações elétricas](docs/PINAGEM.md).

## Bibliotecas e versões

ESP-IDF 5.4.1, plataforma Espressif32 6.11.0. Todas as bibliotecas do firmware são componentes do próprio ESP-IDF. Consulte [BIBLIOTECAS.md](docs/BIBLIOTECAS.md) para versões e links oficiais.

## Compilação e gravação — VS Code + PlatformIO

1. Instale o [VS Code](https://code.visualstudio.com/) e a extensão [PlatformIO IDE](https://platformio.org/install/ide?install=vscode).
2. Extraia o ZIP e abra a pasta `RoboStronda` (a pasta que contém `platformio.ini`).
3. Conecte o ESP32 via cabo USB de dados e mantenha as rodas suspensas e a alimentação dos motores desligada durante a gravação.
4. No menu PlatformIO, selecione **Project Tasks > esp32dev > General > Build**.
5. Selecione **Upload**. Se necessário, configure a porta COM detectada no `platformio.ini` (ex.: `upload_port = COM5`). Se houver dificuldade para entrar no bootloader, mantenha BOOT pressionado no início da conexão e solte quando iniciar a gravação.
6. Selecione **Monitor** (115200 baud). Feche o monitor antes de gravar novamente.

Com o terminal do PlatformIO aberto, os comandos equivalentes são:

```powershell
pio run -e esp32dev
pio run -e esp32dev -t upload
pio device monitor -b 115200
```

## Alternativa — ESP-IDF nativo

Instale o ESP-IDF **v5.4.1** pelo [guia oficial](https://docs.espressif.com/projects/esp-idf/en/v5.4.1/esp32/get-started/index.html), abra seu terminal configurado e execute na raiz do projeto:

```powershell
idf.py set-target esp32
idf.py build
idf.py -p COM5 flash monitor
```

Substitua COM5 pela porta da placa. No Linux, use a porta correspondente, por exemplo `/dev/ttyUSB0`. Para encerrar o monitor IDF use Ctrl+].

## Configuração e testes individuais

Em `src/main.c`, a constante `MODO` seleciona o modo de execução antes da compilação.

| Modo | Função |
|---|---|
| 0 | Sumô autônomo (padrão) |
| 1 | Teste de motores (rodas suspensas) |
| 2 | Leitura digital dos sensores TCRT5000 |
| 3 | Leitura de distância do HC-SR04 |

Use o modo 2 para identificar os níveis de preto e branco de cada módulo e ajuste `NIVEL_BRANCO_FRONT` e `NIVEL_BRANCO_BACK` (valor inicial: 1). Ajuste os potenciômetros dos módulos conforme a altura de montagem. Use o modo 1 para conferir o sentido de cada motor; ajuste `SENTIDO_A` e `SENTIDO_B` para 1 ou -1. Retorne ao modo 0 para operação autônoma. Os tempos de evasão e a distância de ataque são parâmetros do firmware.

## Estrutura do projeto

```text
RoboStronda/
├── src/
│   ├── main.c
│   └── CMakeLists.txt
├── docs/
│   ├── BIBLIOTECAS.md
│   ├── PINAGEM.md
│   └── diagrama_pinos.svg
├── CMakeLists.txt
├── platformio.ini
├── sdkconfig.defaults
├── .gitignore
└── README.md
```

## Repositório

https://github.com/diogogil01/RoboStronda
