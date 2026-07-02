# ATTLA_T to ATTLA_PRT Migration Research

본 문서는 기존 `ATTLA_T` 프로젝트를 복제하여 `ATTLA_PRT`로 변경하기 위해, 이름 변경(`ATTLA_T` -> `ATTLA_PRT`)이 필요한 파일 이름 및 파일 내부 내용을 조사한 결과입니다.

## 1. 파일 및 폴더 이름 변경 대상
PC C# 프로젝트 관련 파일들 중 아직 `ATTLA_T` 이름이 남아있는 파일 및 디렉토리들이 존재합니다.

- `ATTLA_PRT_PC/ATTLA_T_PC.csproj` -> `ATTLA_PRT_PC.csproj`
- `ATTLA_PRT_PC/ATTLA_T_PC.csproj.user` -> `ATTLA_PRT_PC.csproj.user` (또는 삭제 가능)

## 2. 파일 내용 변경 대상 (소스 코드 및 설정 파일)

### 2.1. C2000 및 CM 프로젝트 설정 파일 (.project, .cproject, .ccsproject)
이클립스 기반 CCS 프로젝트 설정 파일 내부에 이전 프로젝트 경로 및 이름(`ATTLA_T`)이 하드코딩되어 있습니다.

- `ATTLA_PRT_CM/.project`
- `ATTLA_PRT_CM/.cproject`
- `ATTLA_PRT_CM/.ccsproject`
- `ATTLA_PRT_CPU1/.project`
- `ATTLA_PRT_CPU1/.cproject`
- `ATTLA_PRT_CPU1/.ccsproject`

### 2.2. 소스 코드 (C/C++ 및 C#)
네임스페이스, 변수명, 주석, 문자열 등에 `ATTLA_T`가 포함되어 있는 파일들입니다.

**CPU1 / CM C/C++ 소스코드:**
- `ATTLA_PRT_CPU1/CSU/csu_Debug.h`
- `ATTLA_PRT_CM/CSU/csu_Ethernet_cm.c`
- `ATTLA_PRT_CM/CSU/csu_Ethernet_cm.h`

**PC C# 소스코드:**
- `ATTLA_PRT_PC/CanProtocol.cs`
- `ATTLA_PRT_PC/IProtocol.cs`
- `ATTLA_PRT_PC/LogForm.cs`
- `ATTLA_PRT_PC/MainForm.cs`
- `ATTLA_PRT_PC/Program.cs`
- `ATTLA_PRT_PC/UdpEthProtocol.cs`

### 2.3. IDE 설정 및 문서 파일
- `.theia/launch.json`
- `Architecture.md`
- `Debug_Protocol.md`
- `References/초장사정유무인복합자주포_체계 연동통제안_r1.md` (참고 문서이므로 변경 여부 확인 필요)
- 기타 마크다운 문서들 (`plan.md`, `task.md`, `walkthrough.md` 등)

### 2.4. 빌드 출력 파일 (삭제/정리 대상)
이전 빌드로 인해 생성된 파일들 내부에도 경로 등이 남아 있으므로 삭제 후 재빌드(Clean)가 필요합니다.
- `ATTLA_PRT_CM/CM_RAM/` 폴더 하위의 모든 `.d`, `.obj`, `.mk`, `.out` 파일들
- `ATTLA_PRT_PC/bin/`, `ATTLA_PRT_PC/obj/` 폴더 하위의 컴파일 캐시 및 출력 파일들
- `.clangd/` 하위의 캐시 파일들
