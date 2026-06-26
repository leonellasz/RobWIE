// ============================================================
//  seguidor_linha.cpp — Robô Seguidor de Linha · RobWIE 2025
// ============================================================

#include "seguidor_linha.h"
#include "config.h"

// ---------- Estado atual ----------
static EstadoSL _estado = SL_RETO;

// ---------- Variáveis PID ----------
static float _pid_soma   = 0.0f;
static float _pid_erroAnt = 0.0f;

// ============================================================
//  Funções auxiliares de motor (privadas a este arquivo)
// ============================================================

// Configura canais LEDC para PWM suave no ESP32
static void _sl_motorsSetup() {
  ledcSetup(SL_CANAL_ESQ, SL_PWM_FREQ, SL_PWM_BITS);
  ledcAttachPin(SL_PIN_ENA, SL_CANAL_ESQ);

  ledcSetup(SL_CANAL_DIR, SL_PWM_FREQ, SL_PWM_BITS);
  ledcAttachPin(SL_PIN_ENB, SL_CANAL_DIR);

  pinMode(SL_PIN_IN1, OUTPUT);
  pinMode(SL_PIN_IN2, OUTPUT);
  pinMode(SL_PIN_IN3, OUTPUT);
  pinMode(SL_PIN_IN4, OUTPUT);
}

// velEsq / velDir: -255 (ré) até +255 (frente)
static void _sl_motores(int velEsq, int velDir) {
  // Motor esquerdo — direção
  if (velEsq >= 0) {
    digitalWrite(SL_PIN_IN1, HIGH);
    digitalWrite(SL_PIN_IN2, LOW);
  } else {
    digitalWrite(SL_PIN_IN1, LOW);
    digitalWrite(SL_PIN_IN2, HIGH);
    velEsq = -velEsq;
  }
  // Motor direito — direção
  if (velDir >= 0) {
    digitalWrite(SL_PIN_IN3, HIGH);
    digitalWrite(SL_PIN_IN4, LOW);
  } else {
    digitalWrite(SL_PIN_IN3, LOW);
    digitalWrite(SL_PIN_IN4, HIGH);
    velDir = -velDir;
  }
  // Aplica velocidade via PWM
  ledcWrite(SL_CANAL_ESQ, constrain(velEsq, 0, 255));
  ledcWrite(SL_CANAL_DIR, constrain(velDir, 0, 255));
}

// ============================================================
//  Leitura de sensores
// ============================================================

// Retorna true se o sensor enxerga PRETO (está sobre a linha)
static bool _sl_sensorEsq() {
  return analogRead(SL_PIN_SENSOR_ESQ) < SL_THRESHOLD;
}
static bool _sl_sensorDir() {
  return analogRead(SL_PIN_SENSOR_DIR) < SL_THRESHOLD;
}

// ============================================================
//  Controle PID — calcula correção de direção
//  Retorna valor entre -255 e +255:
//    negativo → corrige para esquerda
//    positivo → corrige para direita
// ============================================================
static float _sl_pid(bool esqNaLinha, bool dirNaLinha) {
  // Erro: -1 (desvio à esq), 0 (centrado), +1 (desvio à dir)
  float erro = 0.0f;
  if (esqNaLinha && !dirNaLinha)  erro = -1.0f; // linha à esquerda → corrige esq
  if (!esqNaLinha && dirNaLinha)  erro =  1.0f; // linha à direita  → corrige dir

  _pid_soma += erro;
  float derivada = erro - _pid_erroAnt;
  _pid_erroAnt = erro;

  float output = (SL_KP * erro) + (SL_KI * _pid_soma) + (SL_KD * derivada);
  return constrain(output * 255.0f, -255.0f, 255.0f);
}

// ============================================================
//  Implementação pública
// ============================================================

void seguidor_setup() {
  _sl_motorsSetup();
  pinMode(SL_PIN_SENSOR_ESQ, INPUT);
  pinMode(SL_PIN_SENSOR_DIR, INPUT);

#ifdef DEBUG_MODE
  Serial.println("[SL] Seguidor de Linha inicializado.");
  Serial.print  ("[SL] Threshold: "); Serial.println(SL_THRESHOLD);
#endif
}

void seguidor_loop() {
  bool esq = _sl_sensorEsq();
  bool dir = _sl_sensorDir();

  // ---- Máquina de Estados ----
  if (esq && dir) {
    // Ambos na linha → RETO (com PID)
    _estado = SL_RETO;
    float correcao = _sl_pid(esq, dir);
    _sl_motores(SL_VEL_BASE - (int)correcao,
                SL_VEL_BASE + (int)correcao);

  } else if (esq && !dir) {
    // Só esquerdo na linha → curva à esquerda
    _estado = SL_CURVA_ESQ;
    _sl_motores(SL_VEL_CURVA, SL_VEL_BASE);

  } else if (!esq && dir) {
    // Só direito na linha → curva à direita
    _estado = SL_CURVA_DIR;
    _sl_motores(SL_VEL_BASE, SL_VEL_CURVA);

  } else {
    // Nenhum sensor na linha → PERDIDO: avança devagar esperando encontrar
    _estado = SL_PERDIDO;
    _sl_motores(SL_VEL_PERDIDO, SL_VEL_PERDIDO);
  }

#ifdef DEBUG_MODE
  int rawEsq = analogRead(SL_PIN_SENSOR_ESQ);
  int rawDir = analogRead(SL_PIN_SENSOR_DIR);
  Serial.printf("[SL] Estado: %d | SensEsq: %d (%s) | SensDir: %d (%s)\n",
    _estado,
    rawEsq, esq ? "PRETO" : "branco",
    rawDir, dir ? "PRETO" : "branco");
#endif
}

EstadoSL seguidor_getEstado() {
  return _estado;
}
