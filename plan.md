# F2838x 최신 SDK Driverlib API 변경에 따른 EPWM 컴파일 에러 해결 계획서

F2838x 및 최신 C2000Ware SDK에서 EPWM 모듈의 동기화(Sync) API와 하드웨어 동작 방식이 변경됨에 따라 발생하는 컴파일 에러를 해결하기 위한 계획입니다.

## User Review Required
> [!IMPORTANT]
> - 기존 F2837x 등에서 사용하던 `EPWM_setSyncOutPulseMode()` 및 `EPWM_SYNC_OUT_PULSE_ON_EPWMxSYNCIN`은 최신 SDK에서 제거되거나 더 이상 사용되지 않습니다.
> - F2838x의 새로운 중앙 SYNC 모듈 방식을 반영하여, 데이지 체인(Daisy-chain) 대신 EPWM2와 EPWM3가 직접 EPWM1의 Sync-Out을 Sync-In 소스로 바라보도록 설정 구조를 변경합니다.

## Proposed Changes

### HAL (Hardware Abstraction Layer)

#### [MODIFY] [hal_Epwm.c](file:///d:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/HAL/hal_Epwm.c)
- `Initial_EpwmTimer()` 함수 내: EPWM2와 EPWM3의 Sync-In 펄스 소스를 EPWM1의 Sync-Out으로 명시적으로 지정 (`EPWM_setSyncInPulseSource` 사용).
- `Setup_Epwm_Module()` 함수 내: 
  - Master(EPWM1)의 경우 `EPWM_setSyncOutPulseMode` 대신 `EPWM_enableSyncOutPulseSource` 및 `EPWM_SYNC_OUT_PULSE_ON_CNTR_ZERO` 매크로 사용.
  - Slave(EPWM2, EPWM3)의 경우 구형 패스스루 코드(`EPWM_setSyncOutPulseMode(base, EPWM_SYNC_OUT_PULSE_ON_EPWMxSYNCIN)`) 삭제.
- 최상단 헤더 주석: Version을 00.05로 증가시키고 Modification History 업데이트.

## Verification Plan

### Manual Verification
- 수정 사항 반영 후, 사용자께서 CCS IDE를 통해 프로젝트를 다시 빌드하여 `hal_Epwm.c` 관련 컴파일 에러 및 경고가 완전히 해결되었는지 확인합니다.
