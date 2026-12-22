#pragma once

#include <stdint.h>

// True when a frame is older than the last accepted one of the same sender.
// int8 cast handles the 8-bit wrap; duplicates (diff == 0) are not old.
//
// The comparison only means something while the stream is live. After
// `staleMs` without an accepted frame the sender may have restarted its
// counter, so any sequence number is taken as a new start.
inline bool isOldSequence(uint8_t seq, uint8_t lastSeq,
                          uint32_t sinceLastMs, uint32_t staleMs) {
    if (sinceLastMs >= staleMs) return false;
    return (int8_t)(seq - lastSeq) < 0;
}
