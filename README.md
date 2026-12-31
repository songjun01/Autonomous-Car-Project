# Autonomous-Car-Project

**Jetson Nano의 영상처리와 STM32의 실시간 제어를 CAN으로 연결해, 차선을 따라가는 자율주행 RC카를 처음부터 설계·제작하는 개인 프로젝트입니다.**

| | |
| --- | --- |
| 기간 | 2026/11/09 ~ 진행 중 |
| 분류 | 개인 프로젝트 · Embedded / Firmware / Hardware |
| 현재 단계 | 🔄 3단계 진행 중 (PWM 모터 구동 완료) |
| MCU / 보드 | STM32G474RE (NUCLEO-G474RE) |
| 메인 컴퓨터 | NVIDIA Jetson Nano |

## 이 프로젝트에서 하는 것

- **분산 제어 구조**: 영상처리는 Jetson, 실시간 제어는 STM32가 맡고 FDCAN으로 명령과 상태를 주고받습니다.
- **전원 설계**: 부하별 전류 예산을 계산해, 모든 부하가 동시에 최악일 때 10A 한계의 107%가 되는 것을 확인했습니다. 이에 따라 모터 전류를 1.5A로 제한할 계획이며, 제한하면 73%가 됩니다.
- **안전 동작**: CAN 통신이 끊기면 자동 정지하도록 구현할 계획입니다.
- **하드웨어까지 직접**: 배선과 납땜으로 시작해 마지막에는 Altium Designer로 자체 PCB를 설계합니다(도전 과제).

시작한 이유는 교수님께 받은 Jetson Nano로 AI 영상 분석을 해보고, STM32와 CAN 통신을 학습하기 위해서입니다.

## 시스템 구조

```mermaid
flowchart LR
  CAM[CSI 카메라] -->|CSI| JET[Jetson Nano]
  JET <-->|USB| UCAN[USB-CAN 어댑터<br/>CANable V2.0 Pro S]
  UCAN <-->|CAN| TRX[MCP2562FD]
  TRX <-->|TXD/RXD| MCU[STM32G474RE]
  MCU -->|PWM| DRV[모터 드라이버 MDD10A]
  MCU -->|PWM| SERVO[서보 LD-1501MG]
  ENC[모터 엔코더] -->|A/B| MCU
  INA[INA226] <-->|I2C| MCU
  ACS[ACS712] -->|아날로그, 분압 후 3.3V| MCU
```

| 구분 | 역할 |
| --- | --- |
| Jetson Nano | 카메라 입력 → 차선·물체 검출 → 조향/속도 명령 생성 → CAN 송신 |
| STM32G474RE | CAN 수신 → 명령 해석 → 제어 루프(PID) → PWM 출력, 센서 읽기, 상태 송신 |

## 하드웨어

| 항목 | 선택 |
| --- | --- |
| 배터리 | 21700 3S1P 5000mAh (공칭 10.89V, 만충 12.6V) |
| 구동 모터 | JGB37-520R30-12 x2 |
| 모터 드라이버 | MDD10A (모터 전류 1.5A 제한 예정) |
| 조향 | Ackermann Steering, 서보 LD-1501MG |
| CAN | CANable V2.0 Pro S (Jetson 측) + MCP2562FD (STM32 측) |
| 전류/전압 측정 | INA226(배터리 전체), ACS712 5A(모터별) |

### 전원 구성

배터리 → 10A 퓨즈 → XT60H → INA226 → 스위치 → 전원분배보드 → 모터 드라이버(12V), 7.4V UBEC(서보), 5V UBEC(STM32, Jetson)

| 시나리오 | 배터리 측 합계 | 한계 10A 대비 |
| --- | --- | --- |
| 정상 주행 | 3.47A | 35% |
| 모든 부하 동시 최악 | 10.68A | 107% (초과) |
| 동시 최악 + 모터 전류 1.5A 제한 | 7.28A | 73% |

![전원 라인 구성도](hardware/전원%20라인%20구성도.png)

부하별 전류 표와 계산 가정은 [프로젝트 상세 문서](docs/자율주행%20자동차%20프로젝트.md)에 있습니다.

## 펌웨어

STM32CubeMX 초기 설정(클럭 170MHz, GPIO, 보드 LED/버튼 BSP)과 개발 환경 구축까지 끝난 상태입니다. 모터 제어(PWM, 엔코더)는 로드맵 3단계, FDCAN 통신은 4단계에서 구현합니다.

| 항목 | 내용 |
| --- | --- |
| MCU | STM32G474RET6, SYSCLK 170MHz (HSI 기반 PLL) |
| 코드 생성 | STM32CubeMX 6.19.0, STM32Cube FW_G4 V1.6.3 |
| 빌드 | CMake + Ninja, gcc-arm-none-eabi |
| 에디터 | VS Code + clangd (STM32Cube VS Code 확장 기준) |

### 빌드

`Debug`와 `Release` 프리셋이 있으며, 결과는 `firmware/build/<프리셋 이름>/`에 생성됩니다.

```bash
cd firmware
cmake --preset Debug
cmake --build --preset Debug
```

`arm-none-eabi-gcc`가 PATH에 있어야 하고, STM32Cube VS Code 확장을 쓰면 `cube-cmake`로 같은 설정을 사용할 수 있습니다.

## 로드맵

| 단계 | 내용 | 상태 |
| --- | --- | --- |
| 1 | 부품 선정 (전원 회로 설계 진행 중) | ✅ 완료 |
| 2 | 차체 구성 (단락·극성 점검 완료, 커넥터·점퍼선 연장 남음) | ✅ 완료 |
| 3 | STM32 RC카 제작 (개발 환경 구축 완료, PWM·엔코더·PID·서보·전류 측정 예정) | 🔄 진행 중 |
| 4 | Jetson ↔ STM32 CAN 통신 (타임아웃 시 자동 정지 포함) | ⏳ 예정 |
| 5 | Jetson 영상처리 (CSI 카메라, OpenCV, 차선 검출) | ⏳ 예정 |
| 6 | 자율주행 제어 (차선 중심 오차 → 조향 명령) | ⏳ 예정 |
| 7 | 장애물 감지 (초음파) | ⏳ 도전 과제 |
| 8 | 자체 PCB 설계 및 제작 | ⏳ 도전 과제 |

1~6단계가 필수 범위이고, 각 단계의 성공 기준은 상세 문서에 있습니다.

## 저장소 구조

```text
Autonomous-Car-Project/
├── docs/        프로젝트 상세 문서(설계 근거, 전류 예산, 로드맵, 개발 규칙)
├── firmware/    STM32 펌웨어 (STM32CubeMX + CMake)
└── hardware/    전원 라인 구성도 (draw.io 원본 + PNG)
```

## 개발 규칙

- 커밋 메시지는 Conventional Commits(`type(scope): 요약`)를 따릅니다. 요약은 50자 이내, 마침표 없이 명령형으로 쓰고, 언어는 한글 또는 영어 중 하나로 통일합니다. 한 커밋에는 하나의 변경만 담습니다.
  - 예: `feat(can): FDCAN 속도 명령 수신 구현`
- STM32(C)는 CubeMX 생성 코드를 `USER CODE BEGIN/END` 안에서만 수정하고, 동적 할당·재귀를 쓰지 않으며, ISR은 짧게 유지합니다. 중괄호는 다음 줄에서 시작하는 Allman 스타일이고, 포맷은 `clang-format`, 정적 분석은 `cppcheck`를 씁니다.
- Jetson(Python)은 PEP 8을 따르고 `ruff`를 씁니다.

전체 규칙은 [프로젝트 상세 문서](docs/자율주행%20자동차%20프로젝트.md)의 "개발 규칙"에 있습니다.

## 문서와 결과물

- [프로젝트 상세 문서](docs/자율주행%20자동차%20프로젝트.md): 시스템 구성, 전류 예산, 로드맵, 부품 선정 근거, 개발 규칙
  - 작성 예정: 대표 이미지, 핵심 기술, 실행 흐름과 타이밍, CAN 메시지 표, 상태 머신, 모듈/함수 표, MCU 핀 맵, 핵심 구현, 문제 해결 과정, 결과/검증, 회고
- 전원 라인 구성도 원본: [hardware/전원 라인 구성도](hardware/전원%20라인%20구성도) (draw.io 형식)
- [Youtube](https://www.youtube.com/@jun_Autonomous-Car-Project)
