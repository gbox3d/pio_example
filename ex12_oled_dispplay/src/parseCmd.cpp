#include <Arduino.h>
#include <vector>

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// main.cpp에 있는 display 객체를 참조하겠다고 선언
extern Adafruit_SSD1306 display;


#include "tonkey.hpp"
#include "config.hpp"


tonkey g_MainParser;

extern Config g_config;

String parseCmd(String _strLine)
{

    JsonDocument _res_doc;

    g_MainParser.parse(_strLine);
    if (g_MainParser.getTokenCount() > 0)
    {
        String cmd = g_MainParser.getToken(0);

        if (cmd == "about")
        {
            /* code */
            _res_doc["result"] = "ok";
            _res_doc["os"] = "cronos-v1";
            _res_doc["app"] = "oled_display";
            _res_doc["version"] = "1.0.0";
            _res_doc["author"] = "gbox3d";
// esp8266 chip id
#ifdef ESP8266
            _res_doc["chipid"] = ESP.getChipId();
#elif ESP32
            _res_doc["chipid"] = ESP.getEfuseMac();
#endif
        }
        else if (cmd == "reboot")
        {
#ifdef ESP8266
            ESP.reset();
#elif ESP32
            ESP.restart();
#endif
        }
        else if (cmd == "config")
        {
            std::vector<String> tokens;
            for (int i = 0; i < g_MainParser.getTokenCount(); i++)
            {
                tokens.push_back(g_MainParser.getToken(i));
            }
            g_config.parseCmd(tokens, _res_doc);
        }
        // [1] 화면 지우기: clear
        if (cmd == "clear") 
        {
            display.clearDisplay();
            display.display(); // 변경사항 적용 필수
            _res_doc["result"] = "ok";
        }
        // [2] 선 그리기: line x1 y1 x2 y2
        // 예: line 0 0 128 64
        else if (cmd == "line")
        {
            if(g_MainParser.getTokenCount() >= 5) {
                int x1 = g_MainParser.getToken(1).toInt();
                int y1 = g_MainParser.getToken(2).toInt();
                int x2 = g_MainParser.getToken(3).toInt();
                int y2 = g_MainParser.getToken(4).toInt();
                
                display.drawLine(x1, y1, x2, y2, WHITE);
                display.display();
                _res_doc["result"] = "ok";
            } else {
                _res_doc["result"] = "fail";
                _res_doc["ms"] = "usage: line x1 y1 x2 y2";
            }
        }
        // [3] 텍스트 출력: text 내용 x y size
        // 예: text Hello 10 10 2
        // (주의: tonkey가 공백으로 자르므로 따옴표 처리가 필요하지만, 
        // 간단히 첫 단어만 출력하거나 파서를 개선해야 함. 여기선 간단한 버전)
        else if (cmd == "text")
        {
            if(g_MainParser.getTokenCount() >= 4) {
                String text = g_MainParser.getToken(1); // 따옴표 제거 로직 필요 시 추가
                int x = g_MainParser.getToken(2).toInt();
                int y = g_MainParser.getToken(3).toInt();
                int size = (g_MainParser.getTokenCount() > 4) ? g_MainParser.getToken(4).toInt() : 1;

                display.setTextSize(size);
                display.setTextColor(WHITE);
                display.setCursor(x, y);
                display.println(text);
                display.display();
                
                _res_doc["result"] = "ok";
            } else {
                _res_doc["result"] = "fail";
                _res_doc["ms"] = "usage: text content x y [size]";
            }
        }

        // [4] 사각형 그리기: rect x y w h [fill]
        // 예: rect 10 10 50 30 (테두리만)
        // 예: rect 10 10 50 30 1 (내부 채움)
        else if (cmd == "rect")
        {
            if(g_MainParser.getTokenCount() >= 5) {
                int x = g_MainParser.getToken(1).toInt();
                int y = g_MainParser.getToken(2).toInt();
                int w = g_MainParser.getToken(3).toInt();
                int h = g_MainParser.getToken(4).toInt();
                int fill = (g_MainParser.getTokenCount() > 5) ? g_MainParser.getToken(5).toInt() : 0;
                
                if(fill == 1) {
                    display.fillRect(x, y, w, h, WHITE);
                } else {
                    display.drawRect(x, y, w, h, WHITE);
                }
                display.display();
                _res_doc["result"] = "ok";
            } else {
                _res_doc["result"] = "fail";
                _res_doc["ms"] = "usage: rect x y w h [fill:0/1]";
            }
        }
        // [5] 원 그리기: circle x y r [fill]
        // 예: circle 64 32 20 (테두리만)
        // 예: circle 64 32 20 1 (내부 채움)
        else if (cmd == "circle")
        {
            if(g_MainParser.getTokenCount() >= 4) {
                int x = g_MainParser.getToken(1).toInt();
                int y = g_MainParser.getToken(2).toInt();
                int r = g_MainParser.getToken(3).toInt();
                int fill = (g_MainParser.getTokenCount() > 4) ? g_MainParser.getToken(4).toInt() : 0;

                if(fill == 1) {
                    display.fillCircle(x, y, r, WHITE);
                } else {
                    display.drawCircle(x, y, r, WHITE);
                }
                display.display();
                _res_doc["result"] = "ok";
            } else {
                _res_doc["result"] = "fail";
                _res_doc["ms"] = "usage: circle x y r [fill:0/1]";
            }
        }
        else
        {
            _res_doc["result"] = "fail";
            _res_doc["ms"] = "unknown command";
        }
    }
    else
    {
        _res_doc["result"] = "fail";
        _res_doc["ms"] = "need command";
    }

    return _res_doc.as<String>();
}