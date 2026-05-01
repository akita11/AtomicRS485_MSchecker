#include <Arduino.h>
#include <M5Unified.h>

// ── UART 設定 ──────────────────────────────────────────────────────────────
static constexpr int  UART_TX_PIN = 6;
static constexpr int  UART_RX_PIN = 5;
static constexpr int  UART_TXen_PIN = 7;
static constexpr long UART_BAUD   = 9600;

//#define AUTO_TXEN

#include <FastLED.h>

static constexpr int      LED_PIN    = 35;
static constexpr int      NUM_LEDS   = 1;
static constexpr uint32_t LED_ON_MS  = 100;
static constexpr uint32_t SEND_INTERVAL_MS  = 500;

static CRGB     leds[NUM_LEDS];
static uint32_t ledOffTime = 0;
static bool     ledActive  = false;
static uint32_t lastSendTime = 0;

void setup()
{
    auto cfg = M5.config();
    M5.begin(cfg);
    pinMode(UART_TXen_PIN, OUTPUT);
    digitalWrite(UART_TXen_PIN, LOW);

    Serial1.begin(UART_BAUD, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);

    FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
    FastLED.setBrightness(64);

    leds[0] = CRGB::Black;
    FastLED.show();
}

uint8_t sendData = 0;

void loop()
{
    M5.update();

    if (M5.BtnA.wasPressed())
    {
        digitalWrite(UART_TXen_PIN, HIGH);
        Serial1.write(sendData++);
        leds[0] = CRGB::Green;
        FastLED.show();
        ledOffTime = millis() + LED_ON_MS;
        ledActive  = true;
    }

    // 100ms 経過後 LED 消灯
    if (ledActive && millis() >= ledOffTime)
    {
        leds[0] = CRGB::Black;
        FastLED.show();
        ledActive = false;
        digitalWrite(UART_TXen_PIN, LOW);
    }

		// data receive -> change LED color
		while (Serial1.available() > 0)
    {
        uint8_t b = static_cast<uint8_t>(Serial1.read());
				switch(b & 0x07){
					case 0 : leds[0] = CRGB::Black; break;
					case 1 : leds[0] = CRGB::Red; break;
					case 2 : leds[0] = CRGB::Green; break;
					case 3 : leds[0] = CRGB::Blue; break;
					case 4 : leds[0] = CRGB::Yellow; break;
					case 5 : leds[0] = CRGB::Cyan; break;
					case 6 : leds[0] = CRGB::Magenta; break;
					case 7 : leds[0] = CRGB::White; break;
				}
				FastLED.show();
    }
}
