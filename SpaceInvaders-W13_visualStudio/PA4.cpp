// =====================================================================
// PA4.cpp -- Round State and High Scores                 (YOU WRITE THIS)
//
// PA1 (Player, Weapon, ...) and PA2 (Fleet, FORMATION, ...) are provided:
// they are the released solutions, read-only in this PA.
//
// Work TODO by TODO. After each TODO, run its test group:
//     TODO 1   -> group 1    TODO 2-3 -> group 2
//     TODO 4-5 -> group 3    TODO 6   -> group 4
// rankOf and save (at the bottom) are provided: read them, do not change them.
// Do not add main(), printing, or SFML code to this file.
// =====================================================================
#include "PA4.hpp"
#include <fstream>   // std::ifstream, std::ofstream

// ===================== TODO 1: decideStatus ===========================
// Check in this order (losing is checked first):
//   1. lives <= 0                                      -> Status::Lost
//   2. enemiesLeft > 0 and lowestEnemyY >= PLAYER_Y    -> Status::Lost
//   3. enemiesLeft == 0                                -> Status::Won
//   4. otherwise                                       -> Status::Playing
Status decideStatus(int lives, int enemiesLeft, float lowestEnemyY) {
    if (lives <= 0 || (enemiesLeft > 0 && lowestEnemyY >= PLAYER_Y)) {
        return Status::Lost;
    }
    if (enemiesLeft == 0) return Status::Won;
    return Status::Playing;
}

// ===================== TODO 2: Session::reset =========================
// Start a completely new round. Give every owned object a fresh value:
//     player_ = Player();      (a new player: x = 375, 3 lives)
//     fire_, playerShots_, enemyShots_: the same idea
//     fleet_.build(FORMATION, FORMATION_ROWS);
//     score_ = 0;   status_ = Status::Playing;
// RAII: when playerShots_ gets a new Weapon, the old vector of shots is
// destroyed for you; when build() clears the fleet, every old enemy is
// deleted by its unique_ptr. No delete is needed anywhere.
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
// Won and Lost are FINAL: if status_ is not Playing, do nothing (return).
// Otherwise set status_ = decideStatus(...) using the player's lives,
// the fleet's count() and the fleet's lowestY().
void Session::updateStatus() {
    if (status_ != Status::Playing) return;
    status_ = decideStatus(player_.lives(), fleet_.count(), fleet_.lowestY());
}

// ===================== TODO 4: ScoreEntry::operator> ==================
// One entry is "greater" than another when its score is larger.
// (Operator overloading, as in W5: you can now write  a > b  for entries.)
bool ScoreEntry::operator>(ScoreEntry other) const {
    return score > other.score;
}

// ===================== TODO 5: find_max, simple_sort, add =============
// Reuse your W9 selection sort (PA09-1). It works for any T that has >,
// so after TODO 4 it also sorts ScoreEntry objects -- best score first.
//
// TODO 5a: find_max(T* arr, int n): find the index of the largest of
//          arr[0] .. arr[n-1] (compare with >), then swap it with arr[0].
template <typename T>
void find_max(T* arr, int n) {
    int largest = 0;
    for (int i = 1; i < n; ++i) {
        if (arr[i] > arr[largest]) {
            largest = i;
        }
    }
    if (largest != 0) {
        T temp = arr[0];
        arr[0] = arr[largest];
        arr[largest] = temp;
    }
}

// TODO 5b: simple_sort(T* arr, int n): for i = 0 .. n-2,
//          call find_max(arr + i, n - i).
template <typename T>
void simple_sort(T* arr, int n) {
    for (int i = 0; i < n - 1; ++i) {
        find_max(arr + i, n - i);
    }
}

// TODO 5c: add one result to the table.
//   1. make a ScoreEntry with this name and score; push_back it
//   2. sort the vector, best first:  simple_sort(&entries_[0], count());
//      (&entries_[0] is the address of the first element, as with arrays)
//   3. if more than MAX_SCORES entries, remove the last one (pop_back)
void HighScores::add(const std::string& name, int score) {
    entries_.push_back({name, score});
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
// load: read a file written by save() (see the format in PA4.hpp).
//   1. std::ifstream in(filename);   if it did not open (!in), return false
//   2. remove the old entries (entries_.clear())
//   3. while (in >> name >> score)  ->  add(name, score);
//      (add keeps the table sorted and at most 5 entries long)
//   4. return true
// The file closes by itself when "in" goes out of scope (RAII).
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
