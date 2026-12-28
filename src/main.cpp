#include <Arduino.h>

namespace Config
{
  // Піни світлодіодів
  constexpr uint8_t LED1_PIN = 18; // D1: напряму від GPIO
  constexpr uint8_t LED2_PIN = 17; // D2: Q1 (2N2222), ключ зі спільним емітером
  constexpr uint8_t LED3_PIN = 16; // D3: Q2 (2N2222), емітерний повторювач
  constexpr uint8_t LED4_PIN = 15; // D4: Q3 (BC557B, PNP), світиться при LOW

  // Інтервали перемикання (мс). Повний період блимання вдвічі більший
  constexpr uint32_t LED1_TOGGLE_MS = 200; // період 400 мс, 2.5 Гц
  constexpr uint32_t LED2_TOGGLE_MS = 300; // період 600 мс, 1.67 Гц
  constexpr uint32_t LED3_TOGGLE_MS = 500; // період 1000 мс, 1 Гц
  constexpr uint32_t LED4_TOGGLE_MS = 700; // період 1400 мс, 0.71 Гц

} // namespace Config

enum class LedState
{
  Off,
  On
};

// Рівень на піні, при якому світлодіод світиться
enum class ActiveLevel
{
  Low,
  High
};

// Клас відповідає ТІЛЬКИ за стан та керування піном (без таймерів)
class Led
{
public:
  explicit Led(uint8_t pin, ActiveLevel activeLevel = ActiveLevel::High)
      : pin_(pin), activeLevel_(activeLevel) {}

  void init()
  {
    pinMode(pin_, OUTPUT);
    set(LedState::Off);
  }

  void set(LedState state)
  {
    state_ = state;
    const bool isOn = (state == LedState::On);
    const bool activeHigh = (activeLevel_ == ActiveLevel::High);
    digitalWrite(pin_, isOn == activeHigh ? HIGH : LOW);
  }

  void toggle()
  {
    set(state_ == LedState::Off ? LedState::On : LedState::Off);
  }

  LedState state() const
  {
    return state_;
  }

private:
  uint8_t pin_;
  ActiveLevel activeLevel_;
  LedState state_{LedState::Off};
};

// Окрема функція для неблокуючого оновлення одного світлодіода
void updateLed(Led &led, uint32_t &lastToggleTime, uint32_t toggleMs, uint32_t currentTime)
{
  if ((currentTime - lastToggleTime) >= toggleMs)
  {
    lastToggleTime = currentTime;
    led.toggle();
  }
}

// Об'єкти світлодіодів
Led led1(Config::LED1_PIN);
Led led2(Config::LED2_PIN);
Led led3(Config::LED3_PIN);
Led led4(Config::LED4_PIN, ActiveLevel::Low);

void setup()
{
  led1.init();
  led2.init();
  led3.init();
  led4.init();
}

void loop()
{
  static uint32_t lastTime1 = 0;
  static uint32_t lastTime2 = 0;
  static uint32_t lastTime3 = 0;
  static uint32_t lastTime4 = 0;

  const uint32_t currentTime = millis();

  updateLed(led1, lastTime1, Config::LED1_TOGGLE_MS, currentTime);
  updateLed(led2, lastTime2, Config::LED2_TOGGLE_MS, currentTime);
  updateLed(led3, lastTime3, Config::LED3_TOGGLE_MS, currentTime);
  updateLed(led4, lastTime4, Config::LED4_TOGGLE_MS, currentTime);
}
