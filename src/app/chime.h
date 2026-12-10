// G7: the chime of an achievement: C6, E6, G6, C7, 80 ms each with a quick attack and a decay, the last one ringing on, 0.44 s in all
// (the same chime in all five ports). Mixed into the game's sound before the volume and the mute, so that both apply to it.
// Starting it again starts it from the beginning. Nothing here knows SDL.
#pragma once
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace chime {

class Chime {
public:
    explicit Chime(int rate = 48000) { set_rate(rate); }
    void set_rate(int rate) {
        rate_ = rate;
        note_ = (size_t)(rate * 0.08);
        length_ = 4 * note_ + (size_t)(rate * 0.12);
        at_ = length_;
    }
    void start() { at_ = 0; }
    bool sounding() const { return at_ < length_; }
    size_t length() const { return length_; }
    // Adds what comes next to `samples` (held inside the 16 bits).
    void mix(int16_t *samples, size_t count) {
        static const double hz[4] = {1046.50, 1318.51, 1567.98, 2093.00};
        const double pi = 3.14159265358979323846, attack = 0.004 * rate_;
        for (size_t i = 0; i < count && at_ < length_; ++i, ++at_) {
            const size_t k = at_ / note_ < 3 ? at_ / note_ : 3;
            const double local = (double)(at_ - k * note_);
            const double envelope = (local < attack ? local / attack : 1.0) * std::exp(-local / ((k == 3 ? 0.07 : 0.045) * rate_));
            const double sum = samples[i] + std::floor(0.22 * 32767.0 * envelope * std::sin(2.0 * pi * hz[k] * (double)at_ / rate_) + 0.5);
            samples[i] = (int16_t)(sum > 32767.0 ? 32767.0 : sum < -32768.0 ? -32768.0 : sum);
        }
    }

private:
    int rate_ = 48000;
    size_t note_ = 0, length_ = 0, at_ = 0;
};

} // namespace chime
