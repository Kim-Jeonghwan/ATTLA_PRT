/**********************************************************************
    Nexcom Co., Ltd.
    Filename         : hal_Epwm.h
    Version          : 00.05
    Description      : EPWM 3상 제어 헤더 (UCC27211A 6-PWM 용)
    Programmer       : Kim Jeonghwan
    Last Updated     : 2026. 07. 02. (3상 6-Step Block Commutation 구조로 변경)
**********************************************************************/

#ifndef HAL_EPWM_H
#define HAL_EPWM_H

/* ************************** [[   include  ]]  *********************************************************** */
#include "main_cpu1.h"

/* ************************** [[   define   ]]  *********************************************************** */

/* 100us (10kHz) 주기 설정 */
#define EPWM_TIMER1_BASE       EPWM1_BASE
#define EPWM_TIMER2_BASE       EPWM2_BASE
#define EPWM_TIMER3_BASE       EPWM3_BASE

#define EPWM_TIMER_CLK_DIV     EPWM_CLOCK_DIVIDER_1
#define EPWM_TIMER_HCLK_DIV    EPWM_HSCLOCK_DIVIDER_1
#define EPWM_TIMER_PERIOD      (10000U)       /* 200MHz, UP-DOWN, 100us (10kHz) */

/* Deadband 설정: 200MHz TBCLK 기준 650 = 3.25us */
#define EPWM_DB                650U

/* ************************** [[   enum or struct   ]]  *************************************************** */

/**
 * @brief 각 상(Phase)의 구동 상태 정의 (6-Step 용)
 */
typedef enum {
    EPWM_PHASE_SWITCHING = 0, // 펄스 출력 (PWM 동작)
    EPWM_PHASE_LOW_ON    = 1, // 상단 OFF, 하단 ON (연속 도통)
    EPWM_PHASE_OFF       = 2  // 상/하단 모두 OFF (강제 차단)
} Epwm_PhaseState_t;

/* ************************** [[   global   ]]  *********************************************************** */

/* ************************** [[  function  ]]  *********************************************************** */
/**
 * @brief      EPWM1, 2, 3 기반 3상 모터 PWM (GPIO 0~5) 초기화
 * @param      void
 * @return     void
 */
void Initial_EpwmTimer(void);

/**
 * @brief      특정 상(Phase)의 출력 상태(스위칭, 하단ON, 전체OFF) 및 Duty를 설정합니다.
 * @param      base : EPWM 베이스 주소 (EPWM_TIMER1_BASE 등)
 * @param      state : 상 구동 상태 (Epwm_PhaseState_t)
 * @param      dutyPercent : 0.0 ~ 100.0 (%)
 * @return     void
 */
void Epwm_SetPhaseDutyAndState(uint32_t base, Epwm_PhaseState_t state, float32_t dutyPercent);

#endif // HAL_EPWM_H
