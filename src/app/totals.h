// Lifetime statistics: the nine totals that every port's STATISTICS page shows, kept between runs in statistics.cfg (next to controls.cfg).
// Worked out from the game events (events.h) and the memory after every frame; nothing is written to the game, so the emulation and the replay hashes cannot change.
// Unlike the per-run summary (stats.h) and achievements, EVERY game counts, helped or not. The demo of the attract mode is not a game. Purist mode does not count.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "events.h"

namespace totals {

constexpr int kCount = 9;
constexpr unsigned kSaveEvery = 1818; // frames of play (about 30 seconds) between two saves while a game runs

struct Totals {
    uint64_t games = 0, play_frames = 0, high_score = 0, wafers = 0, pills = 0, ghosts = 0, deaths = 0, most_lives = 0, longest = 0;
};

struct Row {
    const char *key;   // the name in statistics.cfg
    const char *label; // the row of the page
    uint64_t Totals::*field;
    bool is_time;
};
inline const Row &row(int i) {
    static const Row r[kCount] = {{"games", "GAMES PLAYED", &Totals::games, false},
                                  {"play_frames", "TIME PLAYED", &Totals::play_frames, true},
                                  {"high_score", "HIGH SCORE", &Totals::high_score, false},
                                  {"wafers", "WAFERS EATEN", &Totals::wafers, false},
                                  {"power_pills", "POWER PILLS EATEN", &Totals::pills, false},
                                  {"ghosts_eaten", "GHOSTS EATEN", &Totals::ghosts, false},
                                  {"deaths", "TIMES CAUGHT", &Totals::deaths, false},
                                  {"most_lives", "MOST EXTRA LIVES", &Totals::most_lives, false},
                                  {"longest_game_frames", "LONGEST GAME", &Totals::longest, true}};
    return r[i < 0 ? 0 : i >= kCount ? kCount - 1 : i];
}

inline std::string time_text(uint64_t frames) { // "1H 05M", "12M 04S" (the game's font has no colon); 60.606 frames a second
    const unsigned long long s = (unsigned long long)((double)frames * 50688.0 / 3072000.0);
    char b[48];
    if (s >= 3600) std::snprintf(b, sizeof b, "%lluH %02lluM", s / 3600, s / 60 % 60);
    else std::snprintf(b, sizeof b, "%lluM %02lluS", s / 60, s % 60);
    return b;
}
inline std::string value_text(int i, const Totals &t) {
    const uint64_t v = t.*(row(i).field);
    return row(i).is_time ? time_text(v) : std::to_string(v);
}

class Tracker {
public:
    const Totals &get() const { return t_; }
    bool dirty() const { return dirty_; }
    bool save_due() const { return dirty_ && due_; } // a death, a cleared level, the end of a game, or half a minute of play

    // One finished machine frame. `log` is the event list; the events from index `first` on belong to this frame.
    void feed(const events::Raw &raw, const std::vector<events::Event> &log, size_t first, unsigned frame, int score1, int score2) {
        const bool playing = raw.main_state == 3 && frame > 320; // the power-on self test fills memory with test patterns
        if (!playing) {
            if (playing_) due_ = true;
            playing_ = false;
            return;
        }
        if (!playing_) game_frames_ = 0;
        playing_ = true;
        dirty_ = true;
        ++t_.play_frames;
        if (++game_frames_ > t_.longest) t_.longest = game_frames_;
        most(t_.high_score, score1 > score2 ? score1 : score2);
        if (raw.level_state == 3) most(t_.most_lives, raw.lives - 1); // 4E14 includes the life in play
        if (t_.play_frames % kSaveEvery == 0) due_ = true;
        for (size_t i = first; i < log.size(); ++i) {
            switch (log[i].type) {
            case events::kGameStart: ++t_.games; game_frames_ = 1; break;
            case events::kDot: ++t_.wafers; break;
            case events::kEnergizer: ++t_.pills; break;
            case events::kGhostEaten: ++t_.ghosts; break;
            case events::kDeath: ++t_.deaths; due_ = true; break;
            case events::kRoundCleared: due_ = true; break;
            default: break;
            }
        }
    }

    // A missing file, a missing line or a damaged line is zero.
    void load(const std::string &path) {
        t_ = Totals();
        dirty_ = due_ = false;
        FILE *f = std::fopen(path.c_str(), "r");
        if (!f) return;
        char line[200];
        while (std::fgets(line, sizeof line, f)) {
            char key[40];
            unsigned long long v = 0;
            char extra = 0;
            if (std::sscanf(line, "%39s %llu %c", key, &v, &extra) != 2 || std::strchr(line, '-')) continue;
            for (int i = 0; i < kCount; ++i)
                if (std::strcmp(key, row(i).key) == 0) t_.*(row(i).field) = v;
        }
        std::fclose(f);
    }
    // Written to a temporary file first, then moved over the old one (a power cut cannot leave half a file).
    bool save(const std::string &path) {
        due_ = false;
        const std::string tmp = path + ".tmp";
        FILE *f = std::fopen(tmp.c_str(), "w");
        if (!f) return false;
        std::fprintf(f, "# Pac-Man port lifetime statistics\n");
        for (int i = 0; i < kCount; ++i) std::fprintf(f, "%s %llu\n", row(i).key, (unsigned long long)(t_.*(row(i).field)));
        if (std::fclose(f) != 0) return false;
        std::remove(path.c_str());
        if (std::rename(tmp.c_str(), path.c_str()) != 0) return false;
        dirty_ = false;
        return true;
    }

private:
    static void most(uint64_t &slot, int v) {
        if (v > 0 && (uint64_t)v > slot) slot = (uint64_t)v;
    }
    Totals t_;
    uint64_t game_frames_ = 0;
    bool playing_ = false, dirty_ = false, due_ = false;
};

} // namespace totals
