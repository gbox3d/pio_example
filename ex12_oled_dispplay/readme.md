# ESP32 OLED CLI Controller (Wemos Lolin32)

이 프로젝트는 **Wemos Lolin32** (ESP32) 보드에 내장된 **SSD1306 OLED** 디스플레이를 시리얼 터미널(CLI)을 통해 제어하고, 시스템 설정을 JSON 기반으로 관리하는 펌웨어입니다.

## 1. 하드웨어 구성

* **MCU:** ESP32 (Wemos Lolin32)
* **Display:** 0.96" SSD1306 OLED (I2C)
* **Interface:** USB Serial (Baudrate: 115200)

### 핀 맵 (Pin Mapping)
| Component | Pin (ESP32) | 비고 |
| :--- | :--- | :--- |
| **OLED SDA** | GPIO 5 | I2C Data |
| **OLED SCL** | GPIO 4 | I2C Clock |
| **OLED RST** | GPIO 16 | (보드에 따라 생략 가능) |
| **Built-in LED** | GPIO 5 / 10 | (보드 리비전에 따라 상이) |

---

## 2. 개발 환경 및 라이브러리

이 프로젝트는 **VS Code + PlatformIO** 환경에서 개발되었습니다.

### 필수 라이브러리 (`platformio.ini`)
* `adafruit/Adafruit SSD1306`
* `adafruit/Adafruit GFX Library`
* `bblanchon/ArduinoJson`
* `arkhipenko/TaskScheduler`

### 드라이버 설치 (Windows 11)
Wemos Lolin32 보드 인식 실패 시, **CP210x Universal Windows Driver**를 수동으로 설치해야 합니다.
1.  [Silicon Labs 다운로드 페이지](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) 접속
2.  `CP210x Universal Windows Driver` 다운로드 및 압축 해제
3.  `silabser.inf` 파일 우클릭 -> **설치**

---

## 3. CLI 명령어 매뉴얼

시리얼 모니터(Baudrate 115200)를 열고 아래 명령어를 입력하여 제어합니다.
모든 응답은 JSON 형식으로 반환됩니다.

### 3.1 시스템 명령어 (System)

| 명령어 | 설명 | 예시 |
| :--- | :--- | :--- |
| `about` | 펌웨어 버전, 칩 ID 등 시스템 정보를 출력합니다. | `about` |
| `reboot` | ESP32 시스템을 재부팅합니다. | `reboot` |

### 3.2 디스플레이 명령어 (Display)

화면 해상도는 **128 x 64**입니다. (X: 0~127, Y: 0~63)

| 명령어 | 파라미터 | 설명 |
| :--- | :--- | :--- |
| `clear` | 없음 | 화면을 깨끗이 지웁니다. |
| `text` | `[내용] [x] [y] [크기]` | 지정된 좌표에 텍스트를 출력합니다.<br>*(주의: 공백 입력 불가, `_` 사용 권장)* |
| `line` | `[x1] [y1] [x2] [y2]` | (x1,y1)에서 (x2,y2)까지 흰색 선을 그립니다. |

**사용 예시:**
```bash
# 1. 화면 초기화
clear

# 2. 텍스트 출력 (좌표 0,0 / 크기 1)
text System_Ready 0 0 1

# 3. 큰 텍스트 출력 (중앙 / 크기 2)
text Hello_Professor 10 20 2

# 4. 화면 테두리 그리기
line 0 0 127 0
line 0 0 0 63
line 127 0 127 63
line 0 63 127 63

# 5. 시스템 정보 출력
clear
line 0 15 127 15
text [DASHBOARD] 20 2 1
text CPU:ESP32 0 25 1
text MEM:Free 0 35 1
text STATUS:OK 0 45 1


# 6. 원 그리기 (중앙 좌표 64,32 / 반지름 30,10)
clear
circle 64 32 30
circle 64 32 10 1

# 7. 사각형 그리기
clear
rect 10 10 50 30
rect 70 10 20 20 1




```