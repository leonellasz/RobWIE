// ============================================================
//  sumo.cpp — Robô Lutador de Sumô · RobWIE 2025
// ============================================================

#include "sumo.h"
#include "config.h"

// ---------- Estado atual ----------
static EstadoSumo _estado = SUMO_BUSCAR;

// ---------- Velocidades ativas (escolhidas pelo modo) ----------
static int _velBusca  = SUMO_VEL_BUSCA_A;
static int _velAtaque = SUMO_VEL_ATAQUE_A;
static int _velRecuo  = SUMO_VEL_RECUO_A;

// ============================================================
//  Configuração de motores
// ============================================================

static void _sumo_motorsSetup() {
  ledcSetup(SUMO_CANAL_ESQ, SUMO_PWM_FREQ, SUMO_PWM_BITS);
  ledcAttachPin(SUMO_PIN_ENA, SUMO_CANAL_ESQ);

  ledcSetup(SUMO_CANAL_DIR, SUMO_PWM_FREQ, SUMO_PWM_BITS);
  ledcAttachPin(SUMO_PIN_ENB, SUMO_CANAL_DIR);

  pinMode(SUMO_PIN_IN1, OUTPUT);
  pinMode(SUMO_PIN_IN2, OUTPUT);
  pinMode(SUMO_PIN_IN3, OUTPUT);
  pinMode(SUMO_PIN_IN4, OUTPUT);
}

// velEsq / velDir: -255 (ré) até +255 (frente)
static void _sumo_motores(int velEsq, int velDir) {
  if (velEsq >= 0) {
    digitalWrite(SUMO_PIN_IN1, HIGH);
    digitalWrite(SUMO_PIN_IN2, LOW);
  } else {
    digitalWrite(SUMO_PIN_IN1, LOW);
    digitalWrite(SUMO_PIN_IN2, HIGH);
    velEsq = -velEsq;
  }
  if (velDir >= 0) {
    digitalWrite(SUMO_PIN_IN3, HIGH);
    digitalWrite(SUMO_PIN_IN4, LOW);
  } else {
    digitalWrite(SUMO_PIN_IN3, LOW);
    digitalWrite(SUMO_PIN_IN4, HIGH);
    velDir = -velDir;
  }
  ledcWrite(SUMO_CANAL_ESQ, constrain(velEsq, 0, 255));
  ledcWrite(SUMO_CANAL_DIR, constrain(velDir, 0, 255));
}

// ============================================================
//  Leitura de sensores
// ============================================================

// Retorna distância em cm via ultrassônico HC-SR04 / compatível
static long _sumo_lerDistancia() {
  digitalWrite(SUMO_PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(SUMO_PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(SUMO_PIN_TRIG, LOW);

  long duracao = pulseIn(SUMO_PIN_ECHO, HIGH, 30000); // timeout 30 ms
  long distancia = duracao * 0.034 / 2;
  return (distancia == 0) ? 999 : distancia; // 999 = sem retorno (arena livre)
}

// Retorna true se borda detectada
static bool _sumo_borda() {
  return analogRead(SUMO_PIN_BORDA_F) > SUMO_BORDA_LIMIAR;
}

// ============================================================
//  Seleção de velocidades conforme modo de competição
// ============================================================
static void _sumo_aplicarModo() {
#if   SUMO_MODO == 0
  _velBusca  = SUMO_VEL_BUSCA_T;
  _velAtaque = SUMO_VEL_ATAQUE_T;
  _velRecuo  = SUMO_VEL_RECUO_T;
#elif SUMO_MODO == 1
  _velBusca  = SUMO_VEL_BUSCA_A;
  _velAtaque = SUMO_VEL_ATAQUE_A;
  _velRecuo  = SUMO_VEL_RECUO_A;
#elif SUMO_MODO == 2
  _velBusca  = SUMO_VEL_BUSCA_D;
  _velAtaque = SUMO_VEL_ATAQUE_D;
  _velRecuo  = SUMO_VEL_RECUO_D;
#endif
}

// ============================================================
//  Implementação pública
// ============================================================

void sumo_setup() {
  _sumo_motorsSetup();
  pinMode(SUMO_PIN_TRIG, OUTPUT);
  pinMode(SUMO_PIN_ECHO, INPUT);
  pinMode(SUMO_PIN_BORDA_F, INPUT);

  _sumo_aplicarModo();

#ifdef DEBUG_MODE
  Serial.println("[SUMO] Robô de Sumô inicializado.");
  Serial.printf ("[SUMO] Modo: %d | Busca:%d Ataque:%d Recuo:%d\n",
                 SUMO_MODO, _velBusca, _velAtaque, _velRecuo);
#endif
}

void sumo_loop() {
  long dist  = _sumo_lerDistancia();
  bool borda = _sumo_borda();

  // ---- Máquina de Estados ----
  switch (_estado) {

    // ---- BUSCAR: gira devagar até encontrar oponente ----
    case SUMO_BUSCAR:
      _sumo_motores(_velBusca, -_velBusca); // giro no próprio eixo
      if (dist < SUMO_DIST_ATAQUE) {
        _estado = SUMO_ATACAR;
      }
      break;

    // ---- ATACAR: avança em velocidade máxima ----
    case SUMO_ATACAR:
      _sumo_motores(_velAtaque, _velAtaque);
      if (borda) {
        _estado = SUMO_RECUAR;
      } else if (dist >= SUMO_DIST_ATAQUE) {
        // Oponente sumiu — volta a buscar
        _estado = SUMO_BUSCAR;
      }
      break;

    // ---- RECUAR: ré rápida + giro 180° ----
    case SUMO_RECUAR:
      _sumo_motores(-_velRecuo, -_velRecuo); // ré
      delay(SUMO_T_RE);
      _sumo_motores(_velRecuo, -_velRecuo);  // giro 180°
      delay(SUMO_T_GIRO_180);
      _estado = SUMO_BUSCAR;
      break;
  }

#ifdef DEBUG_MODE
  int rawBorda = analogRead(SUMO_PIN_BORDA_F);
  Serial.printf("[SUMO] Estado: %d | Dist: %ld cm | Borda: %d (%s)\n",
    _estado, dist, rawBorda, borda ? "DETECTADA" : "ok");
#endif
}

EstadoSumo sumo_getEstado() {
  return _estado;
}
