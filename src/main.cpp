#include <Arduino.h>
#include <etl/vector.h>

class Config
{
public:
  // Пін LED
  static constexpr uint8_t LED_PIN = LED_BUILTIN;
  static constexpr uint8_t LED_PIN_2 = 4;

  static constexpr uint32_t BLINK_PERIOD_MS = 500;
};

enum class LedState
{
  Off,
  On
};

class Led
{
public:
  explicit Led(uint8_t pin) : pin_(pin) {}

  void init()
  {
    pinMode(pin_, OUTPUT);
    set(LedState::Off);
  }

  void set(LedState state)
  {
    state_ = state;

    digitalWrite(
        pin_,
        state == LedState::On ? HIGH : LOW);
  }

  LedState state() const
  {
    return state_;
  }

private:
  uint8_t pin_;
  LedState state_{LedState::Off};
};

etl::vector<Led, 2> leds;

void setup()
{
  leds.emplace_back(Config::LED_PIN);
  leds.emplace_back(Config::LED_PIN_2);

  for (size_t i = 0; i < leds.size(); ++i)
  {
    leds[i].init();
  }
}

void loop()
{
  static uint32_t lastToggleTime = 0;

  uint32_t currentTime = millis();

  if ((currentTime - lastToggleTime) >= Config::BLINK_PERIOD_MS)
  {
    lastToggleTime = currentTime;

    for (size_t i = 0; i < leds.size(); ++i)
    {
      if (leds[i].state() == LedState::Off)
      {
        leds[i].set(LedState::On);
      }
      else
      {
        leds[i].set(LedState::Off);
      }
    }
  }


}