#pragma once

// ============================================================
//  sumo.h — Robô Lutador de Sumô · RobWIE 2025
//  Equipe de Programação · WIE UFPB
// ============================================================
//
//  PINAGEM (ajuste conforme o Wiring Diagram da equipe elétrica)
//    Sensor IR de borda (frente) → pino analógico (ex: 32)
//    Sensor IR de borda (trás)   → pino analógico (ex: 33) [opcional]
//    Sensor Ultrassônico TRIG    → pino digital (ex: 5)
//    Sensor Ultrassônico ECHO    → pino digital (ex: 18)
//    Motor Esq - ENA             → pino PWM  (ex: 19)
//    Motor Esq - IN1/IN2         → pinos digitais (ex: 21, 22)
//    Motor Dir - ENB             → pino PWM  (ex: 23)
//    Motor Dir - IN3/IN4         → pinos digitais (ex: 15, 2)
//
//  MODOS DE COMPETIÇÃO (defina em config.h)
//    SUMO_MODO 0 → Treino       (velocidades reduzidas, logs verbose)
//    SUMO_MODO 1 → Agressivo    (ataque em velocidade máxima)
//    SUMO_MODO 2 → Defensivo    (prioriza evitar borda antes de atacar)
// ============================================================

// ---------- Pinagem ----------
#define SUMO_PIN_BORDA_F   32   // IR borda frontal (analógico)
#define SUMO_PIN_TRIG      5
#define SUMO_PIN_ECHO      18

#define SUMO_PIN_ENA       19   // PWM motor esquerdo
#define SUMO_PIN_IN1       21
#define SUMO_PIN_IN2       22

#define SUMO_PIN_ENB       23   // PWM motor direito
#define SUMO_PIN_IN3       15
#define SUMO_PIN_IN4       2

// ---------- Canais LEDC ----------
#define SUMO_CANAL_ESQ     2
#define SUMO_CANAL_DIR     3
#define SUMO_PWM_FREQ      5000
#define SUMO_PWM_BITS      8

// ---------- Limiares de sensor ----------
#define SUMO_DIST_ATAQUE   30   // cm — oponente detectado abaixo deste valor
#define SUMO_BORDA_LIMIAR  800  // leitura analógica — borda detectada acima

// ---------- Velocidades por modo ----------
// Modo 0 – Treino
#define SUMO_VEL_BUSCA_T   100
#define SUMO_VEL_ATAQUE_T  180
#define SUMO_VEL_RECUO_T   180
// Modo 1 – Agressivo
#define SUMO_VEL_BUSCA_A   150
#define SUMO_VEL_ATAQUE_A  255
#define SUMO_VEL_RECUO_A   255
// Modo 2 – Defensivo
#define SUMO_VEL_BUSCA_D   120
#define SUMO_VEL_ATAQUE_D  200
#define SUMO_VEL_RECUO_D   255

// ---------- Tempos de manobra (ms) ----------
#define SUMO_T_RE          300   // tempo de ré ao detectar borda
#define SUMO_T_GIRO_180    400   // tempo de giro de 180°

// ---------- Estados ----------
enum EstadoSumo {
  SUMO_BUSCAR,
  SUMO_ATACAR,
  SUMO_RECUAR
};

// ============================================================
//  Funções públicas — chamadas pela main
// ============================================================
void sumo_setup();
void sumo_loop();
EstadoSumo sumo_getEstado();
