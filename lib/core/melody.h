#pragma once
#include <stddef.h>
#include <stdint.h>

struct Note {
    uint16_t hz;  // 0 = rest
    uint16_t ms;
};

// Steps through a note table without blocking.
class Melody {
public:
    // Replaces whatever is playing. notes must outlive the playback.
    template <size_t N>
    void play(const Note (&notes)[N], uint32_t nowMs) {
        next_ = notes;
        end_ = notes + N;
        since_ = nowMs;
    }
    // The frequency to sound now, 0 for silence. Call about once per millisecond.
    uint16_t update(uint32_t nowMs);
    bool playing() const { return next_ != end_; }

private:
    const Note* next_ = nullptr;  // the note sounding now
    const Note* end_ = nullptr;
    uint32_t since_ = 0;
};
