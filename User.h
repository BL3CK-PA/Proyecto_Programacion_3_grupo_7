#ifndef USER_H
#define USER_H
#include <vector>
#include <string>
#include "Movie.h"
#include "Utils.h"

using namespace std;

class User {
private:
    vector<Movie*> liked;
    vector<Movie*> watchLater;

public:
    void like(Movie* m);
    void addWatchLater(Movie* m);
    vector<Movie*> getLiked();
    vector<Movie*> getWatchLater();
    vector<Movie*> getSimilar(vector<Movie*>& allMovies);

    void saveToFile(const string& filename);
    void loadFromFile(const string& filename, const vector<Movie*>& allMovies);
};

#endif