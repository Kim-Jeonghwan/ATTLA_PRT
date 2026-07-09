/**********************************************************************
    Nexcom Co., Ltd.
    Filename         : hal_Epwm.c
    Version          : 00.05
    Description      : PWM 제어 (UCC27211A 직접 3상 제어)
    Programmer       : Kim Jeonghwan
    Last Updated     : 2026. 07. 09. (F2838x 최신 SDK Driverlib API 동기화 방식 반영)
**********************************************************************/

/*
 * Modification History
 * --------------------
 * 2026. 07. 09. - F2838x 최신 EPWM 동기화 API 적용 (EPWM_enableSyncOutPulseSource, EPWM_setSyncInPulseSource 사용) 및 구형 데이지 체인 방식 제거
 * 2026. 07. 02. - UCC27211A 게이트 드라이버용 3상 제어(EPWM1, 2, 3) 구성 (Active Low)
 * 2026. 06. 15. - SysCtl_setEPWMClockDivider(1) 추가로 200MHz TBCLK 정상 확보
 * 2026. 06. 15. - 디버거 연결 상태에서 록업 방지를 위해 FREE_RUN 모드 적용
 */

#include "hal_Epwm.h"

/* 내부 헬퍼 함수 선언 */
static void Setup_Epwm_Module(uint32_t base, uint16_t isMaster);

/*
@function    void Initial_EpwmTimer(void)
@brief      EPWM1, 2, 3 기반 3상 모터 PWM (GPIO 0~5) 초기화
@param      void
@return     void
*/
void Initial_EpwmTimer(void)
{
    /* EPWM 핀(GPIO 0~5) 출력 설정 */
    EALLOW;
    GPIO_setPinConfig(GPIO_0_EPWM1A);
    GPIO_setPinConfig(GPIO_1_EPWM1B);
    GPIO_setPinConfig(GPIO_2_EPWM2A);
    GPIO_setPinConfig(GPIO_3_EPWM2B);
    GPIO_setPinConfig(GPIO_4_EPWM3A);
    GPIO_setPinConfig(GPIO_5_EPWM3B);

    uint16_t i;
    for(i = 0U; i <= 5U; i++)
    {
        GPIO_setPadConfig(i, GPIO_PIN_TYPE_STD); // 표준 출력(Push-Pull)
        GPIO_setDirectionMode(i, GPIO_DIR_MODE_OUT);
    }
    EDIS;

    /* EPWM 1, 2, 3 클럭 활성화 */
    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_EPWM1);
    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_EPWM2);
    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_EPWM3);

    /* EPWM 클럭 분주비를 1로 설정 (EPWMCLK = SYSCLK = 200MHz) */
    SysCtl_setEPWMClockDivider(SYSCTL_EPWMCLK_DIV_1);

    // ePWM 모듈 동기화 비활성화 (설정 중)
    EALLOW;
    SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);
    EDIS;

    /* 개별 EPWM 모듈 설정 (EPWM1은 Master, 2와 3은 Slave) */
    Setup_Epwm_Module(EPWM_TIMER1_BASE, 1U);
    Setup_Epwm_Module(EPWM_TIMER2_BASE, 0U);
    Setup_Epwm_Module(EPWM_TIMER3_BASE, 0U);

    /* 
     * F2838x 동기화(Sync) 설정: 
     * 중앙 집중형 SYNC 모듈 방식을 사용하므로 데이지 체인(Daisy-chain) 구성 대신
     * 슬레이브(EPWM2, EPWM3)가 직접 마스터(EPWM1)의 Sync-Out 펄스를 Sync-In 소스로 바라보도록 명시적으로 설정합니다.
     */
    EPWM_setSyncInPulseSource(EPWM_TIMER2_BASE, EPWM_SYNC_IN_PULSE_SRC_SYNCOUT_EPWM1);
    EPWM_setSyncInPulseSource(EPWM_TIMER3_BASE, EPWM_SYNC_IN_PULSE_SRC_SYNCOUT_EPWM1);

    /* ADC 트리거용 SOCA 활성화 (EPWM1 기준) */
    EPWM_enableADCTrigger(EPWM_TIMER1_BASE, EPWM_SOC_A);
    EPWM_setADCTriggerSource(EPWM_TIMER1_BASE, EPWM_SOC_A, EPWM_SOC_TBCTR_ZERO);
    EPWM_setADCTriggerEventPrescale(EPWM_TIMER1_BASE, EPWM_SOC_A, 1U);

    /* 메인 제어루프 인터럽트 (EPWM1 기준) */
    EPWM_setInterruptSource(EPWM_TIMER1_BASE, EPWM_INT_TBCTR_ZERO);
    EPWM_enableInterrupt(EPWM_TIMER1_BASE);
    EPWM_setInterruptEventCount(EPWM_TIMER1_BASE, 1U);

    // ePWM 모듈 동기화 활성화 (동시 시작)
    EALLOW;
    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);
    EDIS;
}

static void Setup_Epwm_Module(uint32_t base, uint16_t isMaster)
{
    EPWM_setTimeBaseCounterMode(base, EPWM_COUNTER_MODE_UP_DOWN);
    EPWM_setTimeBasePeriod(base, (uint16_t)EPWM_TIMER_PERIOD);
    EPWM_setTimeBaseCounter(base, 0U);
    EPWM_setClockPrescaler(base, EPWM_TIMER_CLK_DIV, EPWM_TIMER_HCLK_DIV);
    EPWM_setEmulationMode(base, EPWM_EMULATION_FREE_RUN);

    // 동기화 설정 (Master/Slave)
    if(isMaster)
    {
        EPWM_disablePhaseShiftLoad(base);
        /* 마스터(EPWM1)는 카운터가 0일 때 Sync-Out 펄스를 발생시킵니다 (최신 API 적용) */
        EPWM_enableSyncOutPulseSource(base, EPWM_SYNC_OUT_PULSE_ON_CNTR_ZERO);
    }
    else
    {
        EPWM_enablePhaseShiftLoad(base);
        EPWM_setPhaseShift(base, 0U); // 동위상
        EPWM_setCountModeAfterSync(base, EPWM_COUNT_MODE_UP_AFTER_SYNC);
        /* 슬레이브는 자체적으로 Sync-Out을 낼 필요가 없으므로 구형 패스스루 코드를 삭제합니다. */
    }

    /* 
     * 액션 한정기 (Action Qualifier) 설정 
     * Active Low 하드웨어: LOW일 때 MOSFET ON.
     * Duty에 비례하여 LOW 구간을 형성하도록 설정.
     * UP_CMPA 시 HIGH (OFF 시작), DOWN_CMPA 시 LOW (ON 시작)
     * 즉, 0 ~ CMPA 구간에서 LOW 이므로 CMPA 값이 커질수록 ON 구간 증가.
     */
    EPWM_setActionQualifierAction(base, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(base, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);

    /*
     * 데드타임 (Deadband) 설정
     * Top MOS = Active Low, Bottom MOS = Active Low.
     * RED(A)는 반전 안 함(Active High Polarity), FED(B)는 반전 함(Active Low Polarity).
     * 이렇게 하면 A 출력은 AQ와 동일(LOW시 ON), B 출력은 반전되어 상호 보완 동작.
     */
    EPWM_setDeadBandDelayMode(base, EPWM_DB_RED, true);
    EPWM_setDeadBandDelayMode(base, EPWM_DB_FED, true);
    EPWM_setDeadBandDelayPolarity(base, EPWM_DB_RED, EPWM_DB_POLARITY_ACTIVE_HIGH);
    EPWM_setDeadBandDelayPolarity(base, EPWM_DB_FED, EPWM_DB_POLARITY_ACTIVE_LOW);
    EPWM_setRisingEdgeDelayCount(base, EPWM_DB);
    EPWM_setFallingEdgeDelayCount(base, EPWM_DB);

    /*
     * 트립존 (Trip Zone) 설정 (모두 OFF 상태를 위함)
     * OST(One Shot Trip) 발생 시 강제로 HIGH(Active Low 이므로 MOSFET OFF) 출력
     */
    EPWM_setTripZoneAction(base, EPWM_TZ_ACTION_EVENT_TZA, EPWM_TZ_ACTION_HIGH);
    EPWM_setTripZoneAction(base, EPWM_TZ_ACTION_EVENT_TZB, EPWM_TZ_ACTION_HIGH);
    
    // 초기에는 강제 OFF 상태로 시작
    EPWM_forceTripZoneEvent(base, EPWM_TZ_FORCE_EVENT_OST);
}

/*
@function    void Epwm_SetPhaseDutyAndState(uint32_t base, Epwm_PhaseState_t state, float32_t dutyPercent)
@brief      특정 상(Phase)의 출력 상태(스위칭, 하단ON, 전체OFF) 및 Duty를 설정합니다.
@param      base : EPWM 베이스 주소
@param      state : 상 구동 상태 (Epwm_PhaseState_t)
@param      dutyPercent: 0.0 ~ 100.0 (%)
@return     void
*/
void Epwm_SetPhaseDutyAndState(uint32_t base, Epwm_PhaseState_t state, float32_t dutyPercent)
{
    if(state == EPWM_PHASE_OFF)
    {
        // 1. 상/하단 모두 OFF: 트립존을 강제 발생시켜 A, B 모두 HIGH로 출력
        EPWM_forceTripZoneEvent(base, EPWM_TZ_FORCE_EVENT_OST);
    }
    else
    {
        // 트립존 해제
        EPWM_clearTripZoneFlag(base, EPWM_TZ_INTERRUPT_OST | EPWM_TZ_FLAG_OST);

        if(state == EPWM_PHASE_LOW_ON)
        {
            // 2. 하단만 연속 도통 (Top OFF, Bottom ON)
            // Duty를 0%로 하면 AQ 출력이 계속 HIGH가 됨.
            // A(RED)는 반전 안하므로 HIGH (Top OFF), B(FED)는 반전하므로 LOW (Bottom ON).
            EPWM_setCounterCompareValue(base, EPWM_COUNTER_COMPARE_A, 0U);
        }
        else // EPWM_PHASE_SWITCHING
        {
            // 3. 정상 스위칭 (PWM 출력)
            uint16_t cmpa_val = (uint16_t)(dutyPercent * ((float32_t)EPWM_TIMER_PERIOD / 100.0f));
            if (cmpa_val >= EPWM_TIMER_PERIOD)
            {
                cmpa_val = EPWM_TIMER_PERIOD;
            }
            EPWM_setCounterCompareValue(base, EPWM_COUNTER_COMPARE_A, cmpa_val);
        }
    }
}
