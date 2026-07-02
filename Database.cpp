#include "Database.h"
#include "Utils.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <map>
#include <iostream>

using namespace std;

vector<string> parseCSVLine(const string& line) {
    vector<string> result;
    string current;
    bool inQuotes = false;

    for (char c : line) {
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            result.push_back(current);
            current.clear();
        } else {
            current += c;
        }
    }
    result.push_back(current);
    return result;
}

void Database::loadCSV(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "ERROR: no se abrio el archivo" << endl;
        return;
    }

    string line, fullLine;
    getline(file, line);

    int count = 0;
    while (getline(file, line)) {
        fullLine += line;

        int quotes = 0;
        for (char c : fullLine) {
            if (c == '"') quotes++;
        }

        if (quotes % 2 != 0) {
            fullLine += "\n";
            continue;
        }

        vector<string> fields = parseCSVLine(fullLine);
        fullLine = "";

        if (fields.size() < 8) continue;

        string title    = fields[1];
        string director = fields[3];
        string cast     = fields[4];
        string genre    = fields[5];
        string plot     = fields[7];

        Movie* m = new Movie(title, plot, genre, director, cast);
        movies.push_back(m);

        string content = toLower(title + " " + plot + " " + genre + " " + director + " " + cast);
        vector<string> words = splitWords(content);

        for (auto& w : words) {
            trie.insert(w, m);
        }
        count++;
    }
}

vector<Movie*> Database::search(string query) {
    return search(query, SearchField::ALL);
}

vector<Movie*> Database::search(string query, SearchField field) {
    string queryLower = toLower(query);
    vector<string> words = splitWords(queryLower);
    if (words.empty()) return {};

    map<Movie*, int> scoreMap;

    // Para cada palabra de la consulta, obtener candidatos del Trie y filtrar por subcadena
    for (const string& w : words) {
        vector<Movie*> candidates = trie.search(w); // películas que tienen palabras con ese prefijo

        for (Movie* m : candidates) {
            string content;
            switch (field) {
                case SearchField::TITLE:   content = toLower(m->getTitle()); break;
                case SearchField::PLOT:    content = toLower(m->getPlot()); break;
                case SearchField::DIRECTOR: content = toLower(m->getDirector()); break;
                case SearchField::CAST:    content = toLower(m->getCast()); break;
                case SearchField::GENRE:   content = toLower(m->getGenre()); break;
                case SearchField::ALL:
                default:
                    content = toLower(m->getTitle() + " " + m->getPlot() + " " +
                                     m->getDirector() + " " + m->getCast() + " " + m->getGenre());
                    break;
            }

            // Verificar si ALGUNA de las palabras de la consulta aparece como subcadena
            bool match = false;
            for (const string& w2 : words) {
                if (content.find(w2) != string::npos) {
                    match = true;
                    break;
                }
            }

            if (match) {
                int add = 1;
                // Si aparece en el título, mayor peso
                for (const string& w2 : words) {
                    if (toLower(m->getTitle()).find(w2) != string::npos) {
                        add = 20;
                        break;
                    }
                }
                scoreMap[m] += add;
            }
        }
    }

    vector<pair<Movie*, int>> temp(scoreMap.begin(), scoreMap.end());
    sort(temp.begin(), temp.end(), [](auto& a, auto& b) {
        return a.first->getScore(a.second) > b.first->getScore(b.second);
    });

    vector<Movie*> result;
    for (auto& p : temp) result.push_back(p.first);
    return result;
}