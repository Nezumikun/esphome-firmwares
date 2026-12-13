#pragma once

#include "esphome/core/component.h"
#include "esphome/components/light/addressable_light.h"
#include "color.h"

namespace esphome {
  namespace nezumikun_light_1d {
    class NezumikunLight1DComponent : public Component {
      public:
        NezumikunLight1DComponent();
        // Indicates if the UDP effect is active
        bool is_effect_active = false;
        
        void setup() override;
        void loop() override;
        void dump_config() override;
        ~NezumikunLight1DComponent();

        void set_strip(light::AddressableLightState* light_strip) { this->light_strip_ = light_strip; }
        void set_effect_active(bool active) { this->is_effect_active = active; }
        void set_mode_demo() { this->set_mode_(Mode::DEMO); }
        void set_mode_confetti() { this->set_mode_(Mode::CONFETTI); }
        void set_mode_sinelon() { this->set_mode_(Mode::SINELON); }
        void set_mode_color_cycle() { this->set_mode_(Mode::COLOR_CYCLE); }
        void set_mode_juggle() { this->set_mode_(Mode::JUGGLE); }
        void set_mode_beats() { this->set_mode_(Mode::BEATS); }
        void set_mode_rainbow() { this->set_mode_(Mode::RAINBOW); }
        void set_mode_noise() { this->set_mode_(Mode::NOISE); }

      protected:
        enum Mode {
          DEMO,
          RAINBOW,
          CONFETTI,
          SINELON,
          COLOR_CYCLE,
          JUGGLE,
          BEATS,
          NOISE
        } mode_ = Mode::DEMO;
        Nezumikun::RGB * buffer_rgb {nullptr};
        Nezumikun::HSV * buffer_hsv {nullptr};
        uint16_t size = 0;
        bool is_init = false;
        // Internal members
        light::AddressableLightState* light_strip_{nullptr};

        // Returns the AddressableLight pointer or nullptr if not available
        light::AddressableLight* get_addressable_light_();
        void show_(light::AddressableLight* addressable_light);
        void set_mode_(Mode mode);

        uint8_t hue_ = 0;
        uint8_t repeat_effect_ = 0;
        bool first_pass_ = true;
        bool test_complited_ = false;
        bool initial_run_ = true;
        bool buffer_is_hsv_ = false;
        void demo();
        void test();
        void rainbow();
        void confetti();
        void sinelon();
        void color_cycle();
        void juggle();
        void beats();
        void noise();
        void fill_solid_rgb(uint8_t r, uint8_t g, uint8_t b);
        void fade_to_black_hsv(uint8_t step);
        void fade_to_black_rgb_in_percent(uint8_t percent);
        //Nezumikun::Effect * current_effect_{nullptr};
    };
  }
}  // namespace esphome