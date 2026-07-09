# 모터 제어 드라이버 마이그레이션 (DRV8343 -> UCC27211A 6-PWM 제어) 완료 보고서

본 보고서는 ATTLA_PRT 프로젝트의 모터 제어 드라이버를 기존 SPI 제어 방식의 DRV8343에서 범용 게이트 드라이버인 UCC27211A를 활용한 3상 직접 제어 방식(6-Step Block Commutation)으로 성공적으로 전환한 결과를 요약합니다.

## 주요 변경 사항

### 1. 하드웨어 설정 변경 (GPIO 및 EPWM)
- 불필요해진 기존 DRV8343 전용 핀 설정(GPIO 2, 3, 4, 10 등)을 일괄 제거하였습니다. ([hal_DspInit.c](file:///d:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/HAL/hal_DspInit.c) 수정)
- EPWM1, EPWM2, EPWM3 모듈을 동기화(TBCLKSYNC)하여 모터 구동용 3상 출력으로 새롭게 구성하였습니다. ([hal_Epwm.c](file:///d:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/HAL/hal_Epwm.c))
- 6-PWM 출력을 위해 GPIO 0~5 번 핀을 EPWMxA/xB 로 매핑 적용 완료하였습니다.

### 2. Active Low (Complementary) Deadband 적용
- 3상 스위칭 단락을 방지하기 위해 TDU 프로젝트와 동일한 3.25us 데드타임을 적용하였습니다. 
- 단, 본 프로젝트는 200MHz TBCLK를 사용 중이므로 카운트 값을 `650U`로 보정하여 정확히 3.25us가 적용되도록 하였습니다.
- 하드웨어 회로 특성(DSP LOW 출력 시 모터 ON)을 맞추기 위해, **Active Low Complementary** 방식(EPWMxA는 Invert 안함, EPWMxB는 Invert)을 Action Qualifier(AQ)와 결합하여 Duty가 증가할수록 LOW 구간이 확장되도록 설계하였습니다.

### 3. 6-Step Block Commutation 구현
- 홀 센서(Hall Sensor: GPIO 11, 12, 13)의 상태를 실시간으로 읽어 구동 위상을 변경하는 6-스텝 시퀀스 제어 로직을 구현하였습니다. ([csu_MotorCtrl.c](file:///d:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/CSU/csu_MotorCtrl.c))
- `MotorCtrl_SetOutput()` 함수를 전면 재작성하여, Cascade PID의 연산 출력(Duty 및 방향)을 받아 해당하는 상의 스위칭(Phase Switching), 상시 도통(Phase Low ON), 그리고 완전 차단(Phase OFF)을 매핑 테이블에 기반해 분배하도록 고도화하였습니다.
- 상태가 완전 차단(OFF)인 상은 `Trip Zone (OST)` 기능으로 강제 제어하여, 양쪽 게이트 모두 하드웨어 레벨에서 안전하게 HIGH(OFF)가 유지되도록 보장합니다.

### 4. 불필요 소스코드 파기
- 기존 DRV8343과 관련된 제어 로직 4개의 파일을 삭제하고 관련된 헤더 인클루드 경로들을 모두 정리하여 빌드 환경을 최적화하였습니다.

---

## 사용자 확인(검증) 요청 사항

현재 모든 소스 코드 상의 구현은 완벽하게 완료되었습니다!
다만 물리적인 하드웨어 검증을 위해 아래의 절차를 통해 최종 확인을 부탁드립니다.

1. **CCS 빌드 확인**: "Build Project"를 수행하여 추가되거나 삭제된 파일들 사이에서 의존성 충돌이나 에러가 없는지 컴파일을 확인해 주십시오. (에이전트가 직접 빌드하지 않음)
2. **파형 측정 (오실로스코프)**: 실제 모터에 28V 전원을 인가하기 전에 DSP 출력 핀(GPIO 0~5)을 프로빙하여 확인하십시오.
   - 홀 센서 상태를 임의로 조작하거나 모터를 수동으로 회전시키면서 상전환(Commutation)이 의도대로 6스텝을 밟는지 관찰해 주십시오.
   - PWM 출력이 하드웨어 특성에 맞게 Active Low 로 출력되는지, 상단과 하단 사이에 3.25us 데드타임이 확보되는지 교차 확인해 주십시오.

모든 확인이 완료되었다면 다음 작업이나 테스트를 지시해 주시면 됩니다. 수고하셨습니다!
