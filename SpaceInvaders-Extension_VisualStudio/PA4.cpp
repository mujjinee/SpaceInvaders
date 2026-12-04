// PA4.cpp -- Round State and High Scores (released solution -- you may replace it with your own PA4.cpp)
#include "PA4.hpp"
#include <fstream>

// ===================== TODO 1: decideStatus ===========================
Status decideStatus(int lives, int enemiesLeft, float lowestEnemyY) {
    if (lives <= 0) return Status::Lost;
    if (enemiesLeft > 0 && lowestEnemyY >= PLAYER_Y) return Status::Lost;
    if (enemiesLeft == 0) return Status::Won;
    return Status::Playing;
}

// ===================== TODO 2: Session::reset =========================
void Session::reset() {
    player_ = Player();
    fire_ = FireControl();
    playerShots_ = Weapon();
    enemyShots_ = Weapon();
    fleet_.build(FORMATION, FORMATION_ROWS);
    score_ = 0;
    status_ = Status::Playing;
}

// ===================== TODO 3: Session::updateStatus ==================
void Session::updateStatus() {
    if (status_ != Status::Playing) return;
    status_ = decideStatus(player_.lives(), fleet_.count(), fleet_.lowestY());
}

// ===================== TODO 4: ScoreEntry::operator> ==================
bool ScoreEntry::operator>(ScoreEntry other) const {
    return score > other.score;
}

// ===================== TODO 5: find_max, simple_sort, add =============
template <typename T>
void find_max(T* arr, int n) {
    int best = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] > arr[best]) best = i;
    }
    T temp = arr[0];
    arr[0] = arr[best];
    arr[best] = temp;
}

template <typename T>
void simple_sort(T* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        find_max(arr + i, n - i);
    }
}

void HighScores::add(const std::string& name, int score) {
    ScoreEntry entry;
    entry.name = name;
    entry.score = score;
    entries_.push_back(entry);
    simple_sort(&entries_[0], count());
    if (count() > MAX_SCORES) entries_.pop_back();
}

// ===================== PROVIDED: rankOf (read it) ====================
// Which place (1 = best) would this score take in the table?
// rank starts at 1 and goes up by 1 for every entry whose score is >= score
// (on a tie the new score goes BELOW the old one). Beyond MAX_SCORES: 0.
// Example: table 900, 500, 300 -> rankOf(600) is 2, rankOf(500) is 3.
int HighScores::rankOf(int score) const {
    int rank = 1;
    for (const ScoreEntry& entry : entries_) {
        if (entry.score >= score) rank++;
    }
    if (rank > MAX_SCORES) return 0;
    return rank;
}

// ===================== TODO 6: load ===================================
bool HighScores::load(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;
    entries_.clear();
    std::string name;
    int score;
    while (in >> name >> score) {
        add(name, score);
    }
    return true;
}

// ===================== PROVIDED: save (read it) ======================
// Writes every entry on its own line: name, one space, score.
// An ofstream writes like cout; the file closes by itself at the end (RAII).
// load() (TODO 6) reads exactly this format back.
bool HighScores::save(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) return false;
    for (const ScoreEntry& entry : entries_) {
        out << entry.name << ' ' << entry.score << '\n';
    }
    return true;
}
