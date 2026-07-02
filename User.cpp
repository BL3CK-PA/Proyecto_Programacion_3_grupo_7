#include "Utils.h"
#include "User.h"
#include <map>
#include <algorithm>
#include <fstream>
#include <iostream>

using namespace std;

void User::like(Movie* m) {
    liked.push_back(m);
    m->addLike();
}

void User::addWatchLater(Movie* m) {
    watchLater.push_back(m);
}

vector<Movie*> User::getLiked() { return liked; }
vector<Movie*> User::getWatchLater() { return watchLater; }

vector<Movie*> User::getSimilar(vector<Movie*>& allMovies) {
    if (liked.empty()) return {};

    map<string, int> genreScore;
    map<string, int> wordScore;

    for (auto* m : liked) {
        vector<string> genres = splitWords(toLower(m->getGenre()));
        for (auto& g : genres) genreScore[g]++;

        vector<string> words = splitWords(toLower(m->getTitle()));
        for (auto& w : words)
            if (w.length() > 3) wordScore[w]++;
    }

    map<Movie*, int> scoreMap;
    for (auto* m : allMovies) {
        if (find(liked.begin(), liked.end(), m) != liked.end()) continue;

        vector<string> genres = splitWords(toLower(m->getGenre()));
        for (auto& g : genres)
            if (genreScore.count(g)) scoreMap[m] += genreScore[g] * 100;

        vector<string> words = splitWords(toLower(m->getTitle()));
        for (auto& w : words)
            if (w.length() > 3 && wordScore.count(w)) scoreMap[m] += wordScore[w] * 5;
    }

    vector<pair<Movie*, int>> temp(scoreMap.begin(), scoreMap.end());
    sort(temp.begin(), temp.end(), [](auto& a, auto& b) {
        return a.second > b.second;
    });

    vector<Movie*> result;
    int limit = min(5, (int)temp.size());
    for (int i = 0; i < limit; i++)
        result.push_back(temp[i].first);

    return result;
}

void User::saveToFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) return;
    for (Movie* m : liked) {
        file << "LIKED," << m->getTitle() << "\n";
    }
    for (Movie* m : watchLater) {
        file << "WATCHLATER," << m->getTitle() << "\n";
    }
    file.close();
}

void User::loadFromFile(const string& filename, const vector<Movie*>& allMovies) {
    ifstream file(filename);
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        size_t pos = line.find(',');
        if (pos == string::npos) continue;
        string type = line.substr(0, pos);
        string title = line.substr(pos + 1);
        for (Movie* m : allMovies) {
            if (toLower(m->getTitle()) == toLower(title)) {
                if (type == "LIKED") {
                    liked.push_back(m);
                } else if (type == "WATCHLATER") {
                    watchLater.push_back(m);
                }
                break;
            }
        }
    }
    file.close();
}