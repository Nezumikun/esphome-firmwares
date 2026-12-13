#include "esphome/core/log.h"
#include "nezumikun_light_1d.h"
#include "color.h"
#include "math.h"

namespace esphome
{
  namespace nezumikun_light_1d
  {

    // Constructor: initializes members
    NezumikunLight1DComponent::NezumikunLight1DComponent()
        : is_effect_active(false), light_strip_(nullptr) {}

    static const char *TAG = "nezumikun_light_1d.component";

    // Initial component setup
    void NezumikunLight1DComponent::setup()
    {
      ESP_LOGI(TAG, "NezumikunLight1DComponent setup() called");
    }

    // Main loop: handles UDP reception and LED update
    void NezumikunLight1DComponent::loop()
    {
      // Get the AddressableLight object
      auto addressable_light = this->get_addressable_light_();
      if (addressable_light == nullptr)
        return;

      // Check if the strip is ON
      if (!this->light_strip_->current_values.is_on())
        return;

      // Check if the current effect is one of the allowed UDP effect names
      std::string current_effect = this->light_strip_->get_effect_name();
      if (
        current_effect != "Demo"
        && current_effect != "Rainbow"
        && current_effect != "Confetti"
        && current_effect != "Sinelon"
        && current_effect != "Color Cycle"
        && current_effect != "Juggle"
        && current_effect != "Beats"
        && current_effect != "Perlin Noise"
      )
      {
        this->is_effect_active = false;
        return;
      }

      switch (mode_)
      {
      case Mode::RAINBOW:
        rainbow();
        break;
      case Mode::CONFETTI:
        confetti();
        break;
      case Mode::SINELON:
        sinelon();
        break;
      case Mode::COLOR_CYCLE:
        color_cycle();
        break;
      case Mode::JUGGLE:
        juggle();
        break;
      case Mode::BEATS:
        beats();
        break;
      case Mode::NOISE:
        noise();
        break;
      default:
        demo();
        break;
      }

      this->show_(addressable_light);
      addressable_light->schedule_show();
    }

    void NezumikunLight1DComponent::fill_solid_rgb(uint8_t red, uint8_t green, uint8_t blue)
    {
      for (int i = 0; i < size; i++)
      {
        buffer_rgb[i].red = red;
        buffer_rgb[i].green = green;
        buffer_rgb[i].blue = blue;
      }
    }

    void NezumikunLight1DComponent::fade_to_black_hsv(uint8_t step) {
      for (int i = 0; i < size; i++) {
        if (buffer_hsv[i].value <= step) {
          buffer_hsv[i].value = 0;
        } else {
          buffer_hsv[i].value -= step;
        }
      }
    }

    void NezumikunLight1DComponent::fade_to_black_rgb_in_percent(uint8_t percent) {
      for (int i = 0; i < size; i++) {
        uint8_t delta_r = (uint8_t)((uint16_t)buffer_rgb[i].red * percent / 100);
        if ((delta_r == 0) && (buffer_rgb[i].red > 0)) delta_r = 1;
        uint8_t delta_g = (uint8_t)((uint16_t)buffer_rgb[i].green * percent / 100);
        if ((delta_g == 0) && (buffer_rgb[i].green > 0)) delta_g = 1;
        uint8_t delta_b = (uint8_t)((uint16_t)buffer_rgb[i].blue * percent / 100);
        if ((delta_b == 0) && (buffer_rgb[i].blue > 0)) delta_b = 1;
        buffer_rgb[i].red -= delta_r;
        buffer_rgb[i].green -= delta_g;
        buffer_rgb[i].blue -= delta_b;
      }
    }

    void NezumikunLight1DComponent::test()
    {
      static uint16_t value = 0;
      static uint8_t step = 0;
      const uint8_t inc = 3;

      switch (step)
      {
      case 0:
        fill_solid_rgb(value, 0, 0);
        if (value == 255)
        {
          step++;
        }
        else
        {
          value += inc;
          if (value > 255)
          {
            value = 255;
          }
        }
        break;
      case 1:
        fill_solid_rgb(value, 0, 0);
        if (value == 0)
        {
          step++;
        }
        else
        {
          if (value < inc)
          {
            value = 0;
          }
          else
          {
            value -= inc;
          }
        }
        break;
      case 2:
        fill_solid_rgb(0, value, 0);
        if (value == 255)
        {
          step++;
        }
        else
        {
          value += inc;
          if (value > 255)
          {
            value = 255;
          }
        }
        break;
      case 3:
        fill_solid_rgb(0, value, 0);
        if (value == 0)
        {
          step++;
        }
        else
        {
          if (value < inc)
          {
            value = 0;
          }
          else
          {
            value -= inc;
          }
        }
        break;
      case 4:
        fill_solid_rgb(0, 0, value);
        if (value == 255)
        {
          step++;
        }
        else
        {
          value += inc;
          if (value > 255)
          {
            value = 255;
          }
        }
        break;
      case 5:
        fill_solid_rgb(0, 0, value);
        if (value == 0)
        {
          ESP_LOGI(TAG, "Test complited");
          test_complited_ = true;
        }
        else
        {
          if (value < inc)
          {
            value = 0;
          }
          else
          {
            value -= inc;
          }
        }
        break;
      }
    }

    void NezumikunLight1DComponent::rainbow() {
      static uint8_t flag = 0xff;
      static float step = 0;
      if (step == 0) {
        if (size >= 255) {
          step = 1;
        } else {
          step = (float)255 / size;
        }
      }
      static uint32_t prevTime = -20 * 1000;
      uint32_t now = millis();
      if (prevTime + 20 * 1000 <= now) {
        uint8_t newFlag = Nezumikun::random8() & 0x03;
        if (flag != newFlag) {
          flag = newFlag;
          ESP_LOGD(TAG, "rainbow: Glitter = %s, Direction = %s, Step = %0.2f", ((flag & 1) == 1) ? "ON" : "OFF", ((flag & 2) == 0) ? "FORWARD" : "BACKWARD", step);
        }
        prevTime = now;
      }
      if ((flag & 2) == 0) {
        hue_++;
      } else  {
        hue_--;
      }
      for (int i = 0; i < size; i++) {
        Nezumikun::set_color_from_wheel_to_rgb(&(buffer_rgb[i]), hue_ + (i * step), 255);
      }
      if (((flag & 1) == 1) && Nezumikun::random8() < 60) {
        uint16_t glitterIndex = Nezumikun::random16(size - 1);
        buffer_rgb[glitterIndex].red = 255;
        buffer_rgb[glitterIndex].green = 255;
        buffer_rgb[glitterIndex].blue = 255;
      }
      buffer_is_hsv_ = false;
    }

    void NezumikunLight1DComponent::confetti() {
      static uint8_t fadeValue = 0;
      if (fadeValue == 0) {
        fadeValue = 5 * 64 / size;
        if (fadeValue == 0) fadeValue = 1;
        ESP_LOGD(TAG, "confetti: Fade value = %d", fadeValue);
      }
      fade_to_black_hsv(fadeValue);
      int pos = Nezumikun::random16(size - 1);
      buffer_hsv[pos].hue = hue_ + Nezumikun::random8(64);
      buffer_hsv[pos].saturation = 255;
      buffer_hsv[pos].value = 255;
      hue_++;
      buffer_is_hsv_ = true;
    }

    void NezumikunLight1DComponent::sinelon() {
      static uint8_t fadeValue = 0;
      if (fadeValue == 0) {
        fadeValue = 12 * 64 / size;
        if (fadeValue == 0) fadeValue = 1;
        ESP_LOGD(TAG, "sinelon: Fade value = %d", fadeValue);
      }
      fade_to_black_hsv(fadeValue);
      int pos = Nezumikun::beatsin16(13, 0, size - 1);
      buffer_hsv[pos].hue = hue_;
      buffer_hsv[pos].saturation = 255;
      buffer_hsv[pos].value = 192;
      hue_++;
      buffer_is_hsv_ = true;
    }

    void NezumikunLight1DComponent::color_cycle() {
      static uint8_t flag = 0xff;
      static uint16_t step = 0;
      static uint8_t bright = 255;
      static bool fade = true;
      static uint32_t prevTime = -20 * 1000;
      uint32_t now = millis();
      if (prevTime + 20 * 1000 <= now) {
        uint8_t newFlag = Nezumikun::random8() & 0x03;
        if (flag != newFlag) {
          flag = newFlag;
          ESP_LOGD(TAG, "color_cycle: Breath = %s, Direction = %s", ((flag & 1) == 1) ? "ON" : "OFF", ((flag & 2) == 0) ? "FORWARD" : "BACKWARD");
          if ((flag & 1) == 0) {
            bright = 255;
            fade = true;
          }
        }
        prevTime = now;
      }
      if ((flag & 2) > 0) {
        hue_--;
      } else {
        hue_++;
      }
      for (int i = 0; i < size; i++) {
        buffer_hsv[i].hue = hue_;
        buffer_hsv[i].saturation = 255;
        buffer_hsv[i].value = ((flag & 1) == 1) ? bright : 255;
      }
      if (fade) {
        bright -= 1;
        if (bright >= 50) fade = false;
      } else {
        bright += 1;
        if (bright == 255) fade = true;
      }
      buffer_is_hsv_ = true;
    }

    void NezumikunLight1DComponent::juggle() {
      static uint8_t fadeValue = 0;
      if (fadeValue == 0) {
        fadeValue = 5 * 64 / size;
        if (fadeValue == 0) fadeValue = 1;
        ESP_LOGD(TAG, "juggle: Fade value = %d", fadeValue);
      }
      fade_to_black_rgb_in_percent(fadeValue);
      uint8_t dothue = 0;
      for( int i = 0; i < 8; i++) {
        uint16_t index = Nezumikun::beatsin16(i + 7, 0, size - 1);
        Nezumikun::HSV hsv = { .hue = dothue, .saturation = 200, .value = 255 };
        Nezumikun::RGB rgb = hsv_to_rgb(hsv);
        buffer_rgb[index].red = buffer_rgb[index].red / 2 + rgb.red / 2;
        buffer_rgb[index].green = buffer_rgb[index].green / 2 + rgb.green / 2;
        buffer_rgb[index].blue = buffer_rgb[index].blue / 2 + rgb.blue / 2;
        dothue += 32;
      }
      buffer_is_hsv_ = false;
    }

    void NezumikunLight1DComponent::noise() {
      static uint16_t x = 0;
      static uint16_t y = 0;
      static uint8_t subMode = 0;
      static uint32_t prevTime = 0;
      uint32_t now = millis();
      bool initial_run = false;
      if (prevTime + 20 * 1000 <= now) {
        if ((random_uint32() & 1) == 1) {
          subMode = Nezumikun::random8(6);
          initial_run = true;
        }
        prevTime = now;
      }
      if (initial_run) {
        ESP_LOGD(TAG, "noise: Submode = %s", subMode == 0 ? "Party" : subMode == 1 ? "Heat" : subMode == 2 ? "Cloud"
          : subMode == 3 ? "Rainbow" : subMode == 4 ? "Lava" : subMode == 5 ? "XMas" : subMode == 6 ? "Aurora"
          : "Unknown"
        );
      }
      for(uint16_t i = 0; i < size; i++) {
        uint8_t inoise = Nezumikun::inoise8(i * 40, y);
        switch(subMode) {
          case 0:
            buffer_rgb[i] = Nezumikun::color_from_palette(Nezumikun::palettePartyColors, inoise);
            break;
          case 1:
            buffer_rgb[i] = Nezumikun::color_from_palette(Nezumikun::paletteHeatColors, inoise);
            break;
          case 2:
            buffer_rgb[i] = Nezumikun::color_from_palette(Nezumikun::paletteCloudColors, inoise);
            break;
          case 3:
            buffer_rgb[i] = Nezumikun::color_from_palette(Nezumikun::paletteRainbowColors, inoise);
            break;
          case 4:
            buffer_rgb[i] = Nezumikun::color_from_palette(Nezumikun::paletteLavaColors, inoise);
            break;
          case 5:
            buffer_rgb[i] = Nezumikun::color_from_palette(Nezumikun::gradientPaletteXMass, inoise);
            break;
          case 6:
            buffer_rgb[i] = Nezumikun::color_from_palette(Nezumikun::gradientPaletteAurora, inoise);
            break;
        }
      }
      x++;
      y += 10;
      buffer_is_hsv_ = false;
    }

    void NezumikunLight1DComponent::beats() {
      static uint8_t koefficient = 0;
      if (koefficient == 0) {
        koefficient = 20 * size / 64;
        if (koefficient == 0) koefficient = 1;
        ESP_LOGD(TAG, "beats: koefficient = %d", koefficient);
      }
      const uint8_t BeatsPerMinute = 62;
      uint8_t beat = Nezumikun::beatsin8(BeatsPerMinute, 64, 255);
      for (int i = 0; i < size; i++) { //9948
        buffer_rgb[i] = Nezumikun::color_from_palette(Nezumikun::palettePartyColors, hue_ + i, beat - hue_ + i);
      }
      hue_++;
      buffer_is_hsv_ = false;
    }

    void NezumikunLight1DComponent::demo()
    {
      static uint8_t effectIndex = -1;
      const char* effectNames[] = {
        "Rainbow", "Confetti", "Sinelon", "Color Cycle", "Juggle", "Beats", "Perlin Noise"
      };
      if (initial_run_)
      {
        ESP_LOGI(TAG, "demo :: First pass started");
        first_pass_ = true;
        initial_run_ = false;
      }
      if (!test_complited_)
      {
        test();
        return;
      }

      static uint32_t prevTime = -20 * 1000;
      uint32_t now = millis();
      if (prevTime + 20 * 1000 <= now)
      {
        uint8_t prevIndex = effectIndex;
        uint8_t limit = (size > 100) ? 7 : 7;
        if (first_pass_)
        {
          effectIndex++;
          if (effectIndex >= limit)
          {
            first_pass_ = false;
            effectIndex--;
            ESP_LOGD(TAG, "demo: First pass finished");
          }
          else
          {
            ESP_LOGD(TAG, "demo: Start effect [%d] %s in first pass", effectIndex, effectNames[effectIndex]);
          }
        }
        if (!first_pass_)
        {
          if ((Nezumikun::random8() & 1) == 1)
          {
            effectIndex = Nezumikun::random8(limit - 1);
            if (prevIndex != effectIndex)
            {
              ESP_LOGD(TAG, "demo: Start effect [%d] %s", effectIndex, effectNames[effectIndex]);
            }
          }
        }
        prevTime = now;
      }
      switch (effectIndex)
      {
      case 0:
        rainbow();
        break;
      case 1:
        confetti();
        break;
      case 2:
        sinelon();
        break;
      case 3:
        color_cycle();
        break;
      case 4:
        juggle();
        break;
      case 5:
        beats();
        break;
      case 6:
        noise();
        break;
      // case 7:
      //   pixel_drop(it, initial_run);
      //   break;
      default:
        break;
      }
    }

    // Show the component configuration in the log
    void NezumikunLight1DComponent::dump_config()
    {
      ESP_LOGCONFIG(TAG, "NezumikunLight1DComponent: ");
    }

    // Destructor: closes the socket if it is open
    NezumikunLight1DComponent::~NezumikunLight1DComponent()
    {
    }

    // Returns the AddressableLight pointer or nullptr if not available
    light::AddressableLight *NezumikunLight1DComponent::get_addressable_light_()
    {
      if (!this->light_strip_)
        return nullptr;
      auto light_output = this->light_strip_->get_output();
      if (light_output == nullptr)
        return nullptr;
      light::AddressableLight *addressableLight = static_cast<light::AddressableLight *>(light_output);
      if (!this->buffer_rgb)
      {
        size = addressableLight->size();
        this->buffer_rgb = (Nezumikun::RGB *)malloc(size * sizeof(Nezumikun::RGB));
        this->buffer_hsv = (Nezumikun::HSV *)this->buffer_rgb;
      }
      return addressableLight;
    }

    void NezumikunLight1DComponent::show_(light::AddressableLight *addressable_light)
    {
      // if (this->canvas_->getHSVFlag()) {
      //     Nezumikun::HSV * canvas_leds = (Nezumikun::HSV *) this->canvas_->getLeds();
      //     for (uint16_t led_index = 0; led_index < this->canvas_->getLedsNumber(); led_index++) {
      //         Nezumikun::RGB rgb = hsv_to_rgb(canvas_leds[led_index]);
      //         uint8_t r = rgb.red;
      //         uint8_t g = rgb.green;
      //         uint8_t b = rgb.blue;
      //         auto pixel = addressable_light->get(led_index);
      //         pixel.set(Color(r, g, b));
      //     }
      // } else {
          Nezumikun::RGB rgb;
          for (uint16_t led_index = 0; led_index < size; led_index++) {
            if (buffer_is_hsv_) {
              rgb = Nezumikun::hsv_to_rgb(buffer_hsv[led_index]);
            } else {
              rgb.red = buffer_rgb[led_index].red;
              rgb.green = buffer_rgb[led_index].green;
              rgb.blue = buffer_rgb[led_index].blue;
            }
            auto pixel = addressable_light->get(led_index);
            pixel.set(Color(rgb.red, rgb.green, rgb.blue));
          }
      // }
    }

    void NezumikunLight1DComponent::set_mode_(Mode mode)
    {
      if (this->mode_ != mode)
      {
        // if (this->canvas_) {
        //     this->canvas_->fill({ .red = 0, .green = 0, .blue = 0 });
        // }
        // this->current_effect_ = nullptr;
        this->mode_ = mode;
      }
    }

  } // namespace nezumikun_light_1d
} // namespace esphome