# Bibliotecas e ferramentas utilizadas

O projeto usa exclusivamente o framework **ESP-IDF**, com componentes nativos distribuídos junto à versão 5.4.1. Não há bibliotecas de terceiros nem dependência de Arduino. Os componentes não têm versões independentes fixadas neste projeto: a referência é a distribuição ESP-IDF indicada.

| Componente / cabeçalho | Versão de referência | Aplicação | Link oficial |
|---|---|---|---|
| ESP-IDF | 5.4.1 | Framework | [Release](https://github.com/espressif/esp-idf/releases/tag/v5.4.1) |
| GPIO (`driver/gpio.h`) | ESP-IDF 5.4.1 | Entradas e saídas digitais | [Documentação](https://docs.espressif.com/projects/esp-idf/en/v5.4.1/esp32/api-reference/peripherals/gpio.html) |
| FreeRTOS (`freertos/FreeRTOS.h`, `freertos/task.h`) | Incluído no ESP-IDF 5.4.1 | Temporização de tarefas | [Documentação](https://docs.espressif.com/projects/esp-idf/en/v5.4.1/esp32/api-reference/system/freertos.html) |
| ESP Timer (`esp_timer.h`) | ESP-IDF 5.4.1 | Medição em microssegundos | [Documentação](https://docs.espressif.com/projects/esp-idf/en/v5.4.1/esp32/api-reference/system/esp_timer.html) |
| ESP ROM (`esp_rom_sys.h`) | ESP-IDF 5.4.1 | Pulsos de microssegundos | [Código oficial](https://github.com/espressif/esp-idf/blob/v5.4.1/components/esp_rom/include/esp_rom_sys.h) |
| ESP Error (`esp_err.h`) | ESP-IDF 5.4.1 | Verificação de erros | [Documentação](https://docs.espressif.com/projects/esp-idf/en/v5.4.1/esp32/api-reference/system/esp_err.html) |
| Biblioteca padrão C (`stdio.h`, `stdbool.h`, `stdint.h`) | Toolchain fornecida pelo ESP-IDF 5.4.1 | Saída serial e tipos de dados | [Biblioteca C](https://docs.espressif.com/projects/esp-idf/en/v5.4.1/esp32/api-reference/system/libc.html) |
| PlatformIO Espressif32 | 6.11.0 | Ambiente de compilação e gravação | [Release](https://github.com/platformio/platform-espressif32/releases/tag/v6.11.0) |

O CMake integra os componentes e o sistema de build. A versão mínima declarada é 3.16.
