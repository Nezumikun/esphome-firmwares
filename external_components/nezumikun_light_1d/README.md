```yaml
# example configuration:

nezumikun_light_1d:
  id: light_1d
  light_id: neopixel_strip

light:
  - platform: neopixelbus
    variant: WS2812
    pin: D1
    num_leds: 30
    type: GRB
    name: "WS2812B Light"
    id: neopixel_strip
    on_turn_on:
      - light.control:
          id: neopixel_strip
          effect: "Demo"
    effects:
      - addressable_lambda:
          name: "Demo"
          update_interval: 10ms
          lambda: |-
            if (initial_run) {
              it.all() = Color::BLACK;
              return;
            }
            id(light_1d).set_effect_active(true);
```