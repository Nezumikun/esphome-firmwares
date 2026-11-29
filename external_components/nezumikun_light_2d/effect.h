#pragma once

#include "canvas.h"
namespace esphome {
  namespace Nezumikun {

    class Effect {
      protected:
        Canvas * canvas_;
        bool is_finished_ = true;
        uint8_t wait_limit_ = 1;
        uint8_t wait_counter_ = 1;
        virtual void effectFinished();
      public:
        Effect(Canvas * canvas);
        virtual ~Effect();
        bool isFinished();
        virtual void reset();
        virtual void loop() = 0;
        virtual bool wait();
        virtual const char* getName();
    };

  }
}
