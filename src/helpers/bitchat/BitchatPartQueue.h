#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>

/** One "[i/n] ..." part of a long Bitchat message waiting for its turn on LoRa */
struct BitchatPendingPart {
    char senderNick[68];         // Includes emoji prefix
    char text[180];              // Part text with "[X/Y] " indicator
    uint32_t originalTimestamp;  // Original Bitchat timestamp (seconds) for deterministic hashing
};

/** First-in first-out ring of parts. A full queue refuses a new part and keeps the waiting ones. */
template <size_t CAPACITY>
class BitchatPartQueue {
public:
    BitchatPartQueue() : _head(0), _count(0) {}

    bool push(const char* senderNick, const char* text, uint32_t originalTimestamp) {
        if (_count == CAPACITY) return false;
        BitchatPendingPart& p = _parts[(_head + _count) % CAPACITY];
        copy(p.senderNick, sizeof(p.senderNick), senderNick);
        copy(p.text, sizeof(p.text), text);
        p.originalTimestamp = originalTimestamp;
        _count++;
        return true;
    }

    /** Oldest waiting part, nullptr when empty */
    const BitchatPendingPart* front() const { return _count == 0 ? nullptr : &_parts[_head]; }

    void pop() {
        if (_count == 0) return;
        _head = (_head + 1) % CAPACITY;
        _count--;
    }

    size_t size() const { return _count; }

private:
    BitchatPendingPart _parts[CAPACITY];
    size_t _head;
    size_t _count;

    static void copy(char* dst, size_t cap, const char* src) {
        strncpy(dst, src, cap - 1);
        dst[cap - 1] = '\0';
    }
};
