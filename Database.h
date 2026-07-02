#ifndef DATABASE_H
#define DATABASE_H
#include <vector>
#include <string>
#include "Movie.h"
#include "Trie.h"

using namespace std;

enum class SearchField { ALL, TITLE, PLOT, DIRECTOR, CAST, GENRE };

class Database {
private:
    vector<Movie*> movies;
    Trie trie;

public:
    void loadCSV(string filename);
    vector<Movie*> search(string query);
    vector<Movie*> search(string query, SearchField field);
    vector<Movie*>& getMovies() { return movies; }
};

#endif