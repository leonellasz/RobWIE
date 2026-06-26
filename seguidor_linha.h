#pragma once

// ============================================================
//  seguidor_linha.h — Robô Seguidor de Linha · RobWIE 2025
//  Equipe de Programação · WIE UFPB
// ============================================================
//
//  PINAGEM (ajuste conforme o Wiring Diagram da equipe elétrica)
//    Sensor IR Esquerdo  → pino analógico (ex: 34)
//    Sensor IR Direito   → pino analógico (ex: 35)
//    Motor Esq - ENA     → pino PWM  (ex: 25)
//    Motor Esq - IN1/IN2 → pinos digitais (ex: 26, 27)
//    Motor Dir - ENB     → pino PWM  (ex: 14)
//    Motor Dir - IN3/IN4 → pinos digitais (ex: 12, 13)
//
//  CALIBRAÇÃO
//    Com DEBUG ativo, abra o Serial Monitor (115200 baud) e passe
//    o robô sobre superfície branca e preta para obter os valores
//    reais de THRESHOLD_SL antes da competição.
// ============================================================

// ---------- Pinagem ----------
#define SL_PIN_SENSOR_ESQ  34   // IR esquerdo (analógico)
#define SL_PIN_SENSOR_DIR  35   // IR direito  (analógico)

#define SL_PIN_ENA         25   // PWM motor esquerdo
#define SL_PIN_IN1         26
#define SL_PIN_IN2         27

#define SL_PIN_ENB         14   // PWM motor direito
#define SL_PIN_IN3         12
#define SL_PIN_IN4         13

// ---------- Canais LEDC (PWM do ESP32) ----------
#define SL_CANAL_ESQ       0
#define SL_CANAL_DIR       1
#define SL_PWM_FREQ        5000
#define SL_PWM_BITS        8    // resolução 8 bits → 0-255

// ---------- Parâmetros de movimento ----------
#define SL_VEL_BASE        180  // velocidade de cruzeiro (0-255)
#define SL_VEL_CURVA       90   // velocidade da roda interna na curva
#define SL_VEL_PERDIDO     130  // velocidade de busca quando perde a linha

// ---------- Calibração de sensor ----------
// Ajuste THRESHOLD_SL após medir com DEBUG ligado:
//   threshold = (valor_branco + valor_preto) / 2
#define SL_THRESHOLD       500  // valor abaixo = preto, acima = branco

// ---------- Controle PID ----------
// Ki=0 até o robô estar estável; então adicione Ki pequeno (ex: 0.001)
#define SL_KP              0.5f
#define SL_KI              0.0f
#define SL_KD              0.1f

// ---------- Estados ----------
enum EstadoSL {
  SL_RETO,
  SL_CURVA_ESQ,
  SL_CURVA_DIR,
  SL_PERDIDO
};

// ============================================================
//  Funções públicas — chamadas pela main
// ============================================================
void seguidor_setup();
void seguidor_loop();
EstadoSL seguidor_getEstado();
