// ============================================================
//  main.ino — Ponto de Entrada · RobWIE 2025
//  Equipe de Programação · WIE UFPB
//
//  ESTRUTURA DO PROJETO
//  ┌── main.ino           ← você está aqui
//  ├── config.h           ← EDITE AQUI: escolha o robô e o modo
//  ├── sumo.h / .cpp      ← lógica do robô de sumô
//  └── seguidor_linha.h / .cpp ← lógica do robô seguidor de linha
//
//  COMO USAR
//    1. Abra config.h
//    2. Defina ROBO_ATIVO (0 = seguidor, 1 = sumô)
//    3. Se sumô: defina SUMO_MODO (0/1/2)
//    4. Para calibrar: mantenha #define DEBUG_MODE e abra o Serial Monitor
//    5. Antes da competição: comente #define DEBUG_MODE
//    6. Upload → pronto!
// ============================================================

#include "config.h"
#include "sumo.h"
#include "seguidor_linha.h"

// ============================================================
//  setup() — executa uma vez ao ligar
// ============================================================
void setup() {

#ifdef DEBUG_MODE
  Serial.begin(115200);
  delay(500); // aguarda o Serial Monitor abrir
  Serial.println("========================================");
  Serial.println("  RobWIE 2025 · WIE UFPB");
  Serial.println("  DEBUG MODE ATIVO");
  Serial.printf ("  Robô ativo: %s\n",
    (ROBO_ATIVO == 1) ? "SUMO" : "SEGUIDOR DE LINHA");
#if ROBO_ATIVO == 1
  Serial.printf ("  Modo sumô: %d\n", SUMO_MODO);
#endif
  Serial.println("========================================");
#endif

  // Inicializa apenas o robô selecionado
#if ROBO_ATIVO == 1
  sumo_setup();
#else
  seguidor_setup();
#endif

  // Delay de segurança — tempo para posicionar na arena
#ifdef DEBUG_MODE
  Serial.printf("[MAIN] Aguardando %d ms antes de iniciar...\n", DELAY_INICIO);
#endif
  delay(DELAY_INICIO);

#ifdef DEBUG_MODE
  Serial.println("[MAIN] Iniciando loop principal.");
#endif
}

// ============================================================
//  loop() — executa continuamente
// ============================================================
void loop() {

#if ROBO_ATIVO == 1
  // ---- Robô de Sumô ----
  sumo_loop();

#ifdef DEBUG_MODE
  // Imprime estado atual de forma legível
  static EstadoSumo _ultimoEstado = SUMO_BUSCAR;
  EstadoSumo estadoAtual = sumo_getEstado();
  if (estadoAtual != _ultimoEstado) {
    const char* nomes[] = { "BUSCAR", "ATACAR", "RECUAR" };
    Serial.printf("[MAIN] Transição de estado: %s → %s\n",
      nomes[_ultimoEstado], nomes[estadoAtual]);
    _ultimoEstado = estadoAtual;
  }
#endif

#else
  // ---- Robô Seguidor de Linha ----
  seguidor_loop();

#ifdef DEBUG_MODE
  static EstadoSL _ultimoEstadoSL = SL_RETO;
  EstadoSL estadoAtualSL = seguidor_getEstado();
  if (estadoAtualSL != _ultimoEstadoSL) {
    const char* nomes[] = { "RETO", "CURVA_ESQ", "CURVA_DIR", "PERDIDO" };
    Serial.printf("[MAIN] Transição de estado: %s → %s\n",
      nomes[_ultimoEstadoSL], nomes[estadoAtualSL]);
    _ultimoEstadoSL = estadoAtualSL;
  }
#endif

#endif // ROBO_ATIVO
}
