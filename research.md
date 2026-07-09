# 모터 드라이버 변경 관련 리서치 보고서 (DRV8343 -> UCC27211A)

## 1. 기존 시스템 분석 (ATTLA_PRT 프로젝트)
- **제어 방식**: `csu_MotorCtrl.c`에서 Cascade PID (전류->속도->위치) 루프 구동. 
- **드라이버 칩**: DRV8343SPHPRQ1 (SPI-B 통신으로 설정, `csu_MotorDriver.c`, `hal_MotorDriver.c`).
- **PWM 출력**: `hal_Epwm.c`에서 EPWM1A (GPIO 0) 단일 핀을 이용해 1x PWM 모드로 제어.
- **방향/브레이크**: GPIO 3 (DRV_DIR), GPIO 4 (DRV_nBRAKE) 핀을 사용.
- **홀 센서**: GPIO 11, 12, 13 에 HALL_A, HALL_B, HALL_C 입력 핀이 풀업(Pull-up) 모드로 기 설정되어 있음 (`hal_DspInit.c`).

## 2. 참조 시스템 분석 (TDU_CTRL 프로젝트)
- **PWM 구성**: `hal_Pwm.c` 파일에서 EPWM1, EPWM2, EPWM3를 동기화하여 Up-Down 카운터 모드로 설정하고, Deadband(DBRED, DBFED)를 적용. 
- **출력 핀**: GPIO 0~5를 EPWM1A~3B로 각각 매핑하여 총 6개의 스위칭 신호 출력.
- **제어 로직**: 상/하단 스위치를 개별 제어하는 3상 하프브릿지 인버터 회로 직접 제어.

## 3. 새로운 요구사항 분석
- **게이트 드라이버**: UCC27211A (120V, 4A) 상마다 적용 (총 3상 하프브릿지 구성).
- **MOSFET**: IPTC007N06NM5ATMA1 (28V 구동, 상단 3개, 하단 3개 총 6개).
- **DSP 제어 핀**:
  - PWM1A (GPIO 0) / PWM1B (GPIO 1)
  - PWM2A (GPIO 2) / PWM2B (GPIO 3)
  - PWM3A (GPIO 4) / PWM3B (GPIO 5)
- **레벨 시프트 및 액티브 방식**: 
  - 3.3V 풀업 -> CLVC16T245MDGGEP (5V 레벨 시프트) -> ACPL-W484-000E (로우 액티브로 15V 게이트 전압 구동).
  - 즉, DSP에서 **LOW**를 출력하면 게이트 전압이 인가되어 MOSFET이 켜지는(ON) **Active Low** 방식으로 판단됨.
- **통신 및 결함 감지**: 
  - 기존 DRV8343용 SPI 통신 및 Fault 상태 확인 로직 제거 필요.
- **제어 방식**: 각 상별 Hall 센서 값(GPIO 11, 12, 13)을 피드백으로 받아 모터를 구동.

## 4. 구조 변경 계획 (예정)
1. **SPI 및 기존 드라이버 로직 제거**:
   - `hal_MotorDriver.c`, `csu_MotorDriver.c` 파일 제거 (혹은 빈 함수 처리).
   - DRV8343과 관련된 GPIO 설정(EN_GATE, DIR, nBRAKE, nFAULT 등) 제거.
2. **EPWM 구성 변경 (`hal_Epwm.c`)**:
   - TDU 프로젝트를 참고하여 EPWM1, EPWM2, EPWM3을 동기화하여 활성화.
   - Active Low 하드웨어 구동 방식에 맞게 Action Qualifier(AQ) 및 Deadband(DB) 극성(Polarity) 수정.
3. **제어 로직 변경 (`csu_MotorCtrl.c`)**:
   - 1x PWM 방식에서 **Hall 센서 기반 6-Step Block Commutation (블록 구동)** 방식으로 출력 로직 변경.
   - 홀 센서 상태에 따라 특정 상의 PWM을 켜고 끄는 로직 편입 필요.

## 5. 의문사항 및 확인 요청 (Open Questions)
1. **Active Low 출력 극성 확인**:
   - "ACPL-W484-000E 를 통해 LOW ACTIVE 로 15V 게이트 전압 레벨 출력"이라고 하셨는데, 이는 **DSP 측에서 GPIO 출력을 LOW(0)로 주었을 때 최종적으로 모터 MOSFET이 켜진다(ON)는 의미가 맞는지요?** 
   - (맞다면 EPWM 초기화 시 출력 극성을 이에 맞게 반전시키거나 Active Low로 동작하도록 설정하겠습니다.)
2. **Deadband (데드타임) 시간 확인**:
   - 상/하단 스위치 쇼트를 방지하기 위해 데드타임(Deadband)을 얼마나 줄지 확인이 필요합니다. (예: 1us, 2us 등 권장 값).
3. **PWM 주파수 확인**:
   - 현재 ATTLA 프로젝트의 EPWM1 주기는 100us (10kHz)로 설정되어 있습니다. 새로운 구동 방식에서도 **10kHz 주파수를 그대로 유지하면 될까요?**
4. **홀 센서 회전 방향/시퀀스 매핑**:
   - 홀 센서 3개(A, B, C)의 조합에 따른 U, V, W 상의 통전 시퀀스 테이블이 정해져 있다면 알려주십시오. (혹은 가장 일반적인 120도 위상차 6-스텝 시퀀스를 적용하고 테스트 시 수정할지 확인 바랍니다.)
5. **기존 전류/속도/위치 PID 제어기 유지 여부**:
   - 전류 피드백(`xAdc.isenMotLpf`)을 기반으로 Duty를 연산하는 기존 Cascade PID 구조는 그대로 유지하고, 최종단(MotorCtrl_SetOutput)에서만 홀 센서 기반 스위칭을 수행하면 되는지 확인 부탁드립니다.
