/* RoboStronda - UNIVAP - Projeto em Sistemas Embarcados
 * Firmware de sumo autonomo em C / ESP-IDF 5.4.1.
 * Equipe: Diogo Gil de Oliveira, Eduardo Peron, Gustavo Albano Nunes.
 */
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"
#include "esp_err.h"

#define AIN1 GPIO_NUM_25
#define AIN2 GPIO_NUM_26
#define PWMA GPIO_NUM_33
#define BIN1 GPIO_NUM_16
#define BIN2 GPIO_NUM_17
#define PWMB GPIO_NUM_18
#define STBY GPIO_NUM_27
#define TRIG GPIO_NUM_23
#define ECHO GPIO_NUM_22
#define TCRT_FRONT GPIO_NUM_34
#define TCRT_BACK GPIO_NUM_36

// 0: sumo; 1: teste dos motores; 2: teste dos sensores de linha;
// 3: teste do ultrassonico. Ajustar antes de compilar.
#define MODO 0
#define NIVEL_BRANCO_FRONT 1
#define NIVEL_BRANCO_BACK 1
#define SENTIDO_A 1
#define SENTIDO_B 1
#define DISTANCIA_ATAQUE_CM 40.0f
#define TIMEOUT_ECHO_US 25000
#define TEMPO_INICIAL_MS 5000

static void esperar_ms(uint32_t ms) { vTaskDelay(pdMS_TO_TICKS(ms)); }

static void desligar_movimento(void)
{
    gpio_set_level(STBY, 0);
    gpio_set_level(PWMA, 0);
    gpio_set_level(PWMB, 0);
    gpio_set_level(AIN1, 0); gpio_set_level(AIN2, 0);
    gpio_set_level(BIN1, 0); gpio_set_level(BIN2, 0);
}

// Sentido: -1 = re, 0 = parado, 1 = frente.
static void mover(int a, int b)
{
    a *= SENTIDO_A; b *= SENTIDO_B;
    // Desabilita a ponte antes de mudar o sentido.
    desligar_movimento();
    gpio_set_level(AIN1, a > 0); gpio_set_level(AIN2, a < 0);
    gpio_set_level(BIN1, b > 0); gpio_set_level(BIN2, b < 0);
    gpio_set_level(PWMA, a != 0); gpio_set_level(PWMB, b != 0);
    gpio_set_level(STBY, a != 0 || b != 0);
}

static void mover_frente(void) { mover(1, 1); }
static void mover_tras(void) { mover(-1, -1); }
static void virar_esquerda(void) { mover(-1, 1); }
static bool borda_front(void) { return gpio_get_level(TCRT_FRONT) == NIVEL_BRANCO_FRONT; }
static bool borda_back(void) { return gpio_get_level(TCRT_BACK) == NIVEL_BRANCO_BACK; }

// Mede o pulso ECHO, com limite de espera para evitar bloqueio permanente.
// Retorna -1 quando nao existe uma leitura valida.
static float ler_distancia_cm(void)
{
    int64_t limite = esp_timer_get_time() + TIMEOUT_ECHO_US;
    while (gpio_get_level(ECHO)) {
        if (esp_timer_get_time() >= limite) return -1.0f;
    }
    gpio_set_level(TRIG, 0); esp_rom_delay_us(2);
    gpio_set_level(TRIG, 1); esp_rom_delay_us(10);
    gpio_set_level(TRIG, 0);
    limite = esp_timer_get_time() + TIMEOUT_ECHO_US;
    while (!gpio_get_level(ECHO)) {
        if (esp_timer_get_time() >= limite) return -1.0f;
    }
    int64_t inicio = esp_timer_get_time();
    while (gpio_get_level(ECHO)) {
        if (esp_timer_get_time() - inicio >= TIMEOUT_ECHO_US) return -1.0f;
    }
    float cm = (float)(esp_timer_get_time() - inicio) * 0.0343f / 2.0f;
    return (cm >= 2.0f && cm <= 400.0f) ? cm : -1.0f;
}

// Interrompe a manobra se a borda oposta for atingida.
static bool manobra_segura(uint32_t tempo_ms, bool vigiar_front, bool vigiar_back)
{
    for (uint32_t t = 0; t < tempo_ms; t += 10) {
        if ((vigiar_front && borda_front()) || (vigiar_back && borda_back())) {
            desligar_movimento(); return false;
        }
        esperar_ms(10);
    }
    return true;
}

static void evasao_front(void)
{
    printf("Borda frontal: evasao\n");
    desligar_movimento(); esperar_ms(100);
    if (borda_back()) return;
    mover_tras();
    if (manobra_segura(400, false, true)) {
        virar_esquerda();
        if (manobra_segura(450, true, true)) {
            mover_frente(); manobra_segura(300, true, false);
        }
    }
    desligar_movimento();
}

static void evasao_back(void)
{
    printf("Borda traseira: evasao\n");
    desligar_movimento(); esperar_ms(100);
    if (borda_front()) return;
    mover_frente();
    if (manobra_segura(400, true, false)) {
        virar_esquerda();
        if (manobra_segura(450, true, true)) {
            mover_frente(); manobra_segura(300, true, false);
        }
    }
    desligar_movimento();
}

static void setup(void)
{
    gpio_config_t saidas = {
        .pin_bit_mask = (1ULL << AIN1) | (1ULL << AIN2) | (1ULL << PWMA) |
                        (1ULL << BIN1) | (1ULL << BIN2) | (1ULL << PWMB) |
                        (1ULL << STBY) | (1ULL << TRIG),
        .mode = GPIO_MODE_OUTPUT, .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE, .intr_type = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&saidas));
    desligar_movimento(); gpio_set_level(TRIG, 0);
    gpio_config_t entradas = {
        .pin_bit_mask = (1ULL << ECHO) | (1ULL << TCRT_FRONT) | (1ULL << TCRT_BACK),
        .mode = GPIO_MODE_INPUT, .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE, .intr_type = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&entradas));
    printf("RoboStronda | Modo %d | Espera inicial de 5 s\n", MODO);
    esperar_ms(TEMPO_INICIAL_MS);
}

static void loop(void)
{
    static int64_t ultima_medicao = 0;
    static float distancia = -1.0f;
    // Prioridade maxima: sensores de borda.
    bool frente = borda_front(), tras = borda_back();
    if (frente && tras) { desligar_movimento(); esperar_ms(20); return; }
    if (frente) { evasao_front(); distancia = -1; return; }
    if (tras) { evasao_back(); distancia = -1; return; }

    // O HC-SR04 precisa de intervalo entre disparos.
    if (esp_timer_get_time() - ultima_medicao >= 65000) {
        distancia = ler_distancia_cm();
        ultima_medicao = esp_timer_get_time();
        if (borda_front() || borda_back()) { desligar_movimento(); return; }
    }
    if (distancia > 0 && distancia <= DISTANCIA_ATAQUE_CM) mover_frente();
    else virar_esquerda();
    esperar_ms(10);
}

void app_main(void)
{
    setup();
    while (true) {
        switch (MODO) {
            case 1: // Testar com as rodas suspensas.
                mover(1, 0); esperar_ms(500); desligar_movimento(); esperar_ms(500);
                mover(0, 1); esperar_ms(500); desligar_movimento(); esperar_ms(500);
                mover_frente(); esperar_ms(500); desligar_movimento();
                while (true) esperar_ms(1000);
                break;
            case 2:
                printf("TCRT frente=%d traseira=%d\n", gpio_get_level(TCRT_FRONT), gpio_get_level(TCRT_BACK));
                esperar_ms(200); break;
            case 3:
                printf("Distancia: %.1f cm\n", ler_distancia_cm());
                esperar_ms(200); break;
            default: loop(); break;
        }
    }
}
