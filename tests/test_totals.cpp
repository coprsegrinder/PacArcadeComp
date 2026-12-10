// Lifetime statistics (src/app/totals.h) on made-up frames: counting, the file, and zeros with no or damaged save data.
#include <cstdio>
#include <string>
#include <vector>
#include "../src/app/totals.h"
static int failures = 0, checks = 0;
static void expect(bool ok, const char *what) {
    ++checks;
    if (!ok) {
        ++failures;
        std::printf("  FAIL: %s\n", what);
    }
}
static bool all_zero(const totals::Totals &t) {
    for (int i = 0; i < totals::kCount; ++i)
        if (t.*(totals::row(i).field)) return false;
    return true;
}
int main(int argc, char **argv) {
    const std::string path = std::string(argc > 1 ? argv[1] : ".") + "/statistics.cfg";
    std::remove(path.c_str());
    totals::Tracker t;
    t.load(path);
    expect(all_zero(t.get()) && !t.dirty(), "no file: every total is zero");

    std::vector<events::Event> log;
    unsigned frame = 1000;
    events::Raw raw;
    auto step = [&](int type, int s1, int s2) {
        const size_t had = log.size();
        if (type >= 0) log.push_back({frame, 1, type, 0});
        t.feed(raw, log, had, frame++, s1, s2);
    };
    raw.main_state = 1; // the demo of the attract mode
    step(events::kDot, 500, 0);
    expect(all_zero(t.get()) && !t.dirty(), "the attract mode counts nothing");
    raw.main_state = 3;
    raw.level_state = 3;
    raw.lives = 3;
    step(events::kGameStart, 0, 0);
    step(events::kDot, 10, 0);
    step(events::kDot, 20, 0);
    step(events::kEnergizer, 70, 0);
    step(events::kGhostEaten, 270, 0);
    expect(!t.save_due(), "eating alone does not ask for a save");
    step(events::kDeath, 270, 900);
    expect(t.save_due(), "a death asks for a save");
    totals::Totals g = t.get();
    expect(g.games == 1 && g.wafers == 2 && g.pills == 1 && g.ghosts == 1 && g.deaths == 1, "events are counted");
    expect(g.play_frames == 6 && g.longest == 6, "play time and longest game count frames in play");
    expect(g.high_score == 900, "the better of the two scores is the high score");
    expect(g.most_lives == 2, "a new game holds two extra lives");
    raw.main_state = 1;
    step(-1, 270, 900);
    raw.main_state = 3;
    step(events::kGameStart, 0, 0);
    step(-1, 0, 0);
    g = t.get();
    expect(g.games == 2 && g.play_frames == 8 && g.longest == 6 && g.high_score == 900, "a second, shorter game keeps the records");
    for (unsigned i = 0; i < totals::kSaveEvery; ++i) step(-1, 0, 0);
    expect(t.get().longest == 2 + totals::kSaveEvery && t.save_due(), "a long game is saved while it runs");

    expect(t.save(path) && !t.dirty() && !t.save_due(), "the file is written");
    totals::Tracker u;
    u.load(path);
    bool same = true;
    for (int i = 0; i < totals::kCount; ++i) same = same && u.get().*(totals::row(i).field) == t.get().*(totals::row(i).field);
    expect(same, "the file reads back the same totals");

    FILE *f = std::fopen(path.c_str(), "w");
    std::fputs("games -4\nwafers 12abc\ndeaths\nnonsense 7\nghosts_eaten 5\n", f);
    std::fclose(f);
    u.load(path);
    expect(u.get().ghosts == 5, "a good line is read");
    expect(u.get().games == 0 && u.get().wafers == 0 && u.get().deaths == 0 && u.get().high_score == 0, "damaged and missing lines are zero");

    totals::Tracker e;
    events::Raw junk;
    junk.main_state = 3;
    e.feed(junk, log, log.size(), 100, 5000, 0);
    expect(all_zero(e.get()), "nothing is counted during the power-on self test");

    expect(totals::time_text(0) == "0M 00S" && totals::time_text(60606 * 6) == "1H 39M", "time text");
    std::remove(path.c_str());
    std::printf("totals: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
