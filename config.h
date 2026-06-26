#pragma once

// ============================================================
//  config.h — Configurações Globais · RobWIE 2025
//  Equipe de Programação · WIE UFPB
// ============================================================
//
//  ➤ ESTE É O ÚNICO ARQUIVO QUE VOCÊ PRECISA EDITAR ENTRE ROUNDS
//
//  Passos rápidos na arena:
//    1. Altere ROBO_ATIVO, SUMO_MODO ou DEBUG_MODE
//    2. Salve o arquivo
//    3. Upload via Arduino IDE (~30s)
// ============================================================

// ------------------------------------------------------------
//  SELEÇÃO DO ROBÔ ATIVO
//    0 → Seguidor de Linha
//    1 → Sumô
// ------------------------------------------------------------
#define ROBO_ATIVO  1

// ------------------------------------------------------------
//  MODO DO SUMÔ (apenas relevante quando ROBO_ATIVO == 1)
//    0 → Treino       — velocidades reduzidas, seguro para bancada
//    1 → Agressivo    — ataque em velocidade máxima (padrão de competição)
//    2 → Defensivo    — prioriza esquivar da borda antes de atacar
// ------------------------------------------------------------
#define SUMO_MODO   1

// ------------------------------------------------------------
//  MODO DEBUG
//    Comente a linha abaixo para DESATIVAR os logs antes da competição.
//    Com DEBUG ativo, o Serial Monitor (115200 baud) imprime:
//      - Estado atual da máquina de estados
//      - Leituras brutas dos sensores
//      - PWM aplicado a cada motor
//    ATENÇÃO: manter ativo durante a luta pode atrasar o loop!
// ------------------------------------------------------------
#define DEBUG_MODE

// ------------------------------------------------------------
//  DELAY DE INÍCIO (ms)
//    Tempo de espera após ligar antes do robô começar a se mover.
//    Use para posicionar o robô na arena com segurança.
// ------------------------------------------------------------
#define DELAY_INICIO  3000  // 3 segundos
