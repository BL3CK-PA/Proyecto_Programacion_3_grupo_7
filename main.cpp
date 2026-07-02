#include <iostream>
#include <algorithm>
#include "Database.h"
#include "User.h"

using namespace std;

int main() {
    Database db;
    User user;

    db.loadCSV("wiki_movie_plots_deduped.csv");

    user.loadFromFile("user_data.txt", db.getMovies());

    while (true) {
        auto similar = user.getSimilar(db.getMovies());
        if (!similar.empty()) {
            cout << "\nPeliculas similares a tus likes:\n";
            for (auto* m : similar)
                cout << "- " << m->getTitle() << " | " << m->getGenre() << endl;
        }

        auto wl = user.getWatchLater();
        if (!wl.empty()) {
            cout << "\nLista Ver mas tarde:\n";
            for (auto* m : wl)
                cout << "- " << m->getTitle() << endl;
        }

        cout << "\n1. Buscar pelicula\n2. Lista ver mas tarde\n3. Salir\n";
        int op;
        cin >> op;
        cin.ignore();

        if (op == 1) {
            cout << "Buscar en:\n";
            cout << "1. Todo\n2. Titulo\n3. Sinopsis\n4. Director\n5. Casting\n6. Genero\n";
            int fieldOpt;
            cin >> fieldOpt;
            cin.ignore();

            SearchField field;
            switch (fieldOpt) {
                case 2: field = SearchField::TITLE; break;
                case 3: field = SearchField::PLOT; break;
                case 4: field = SearchField::DIRECTOR; break;
                case 5: field = SearchField::CAST; break;
                case 6: field = SearchField::GENRE; break;
                default: field = SearchField::ALL; break;
            }

            string query;
            cout << "Buscar: ";
            getline(cin, query);

            auto results = db.search(query, field);
            int page = 0;

            while (true) {
                int start = page * 5;
                int end = min(start + 5, (int)results.size());

                if (start >= results.size()) {
                    cout << "No hay mas resultados.\n";
                    break;
                }

                for (int i = start; i < end; i++) {
                    cout << i << ". "
                         << results[i]->getTitle()
                         << " | Director: " << results[i]->getDirector()
                         << " | Genero: " << results[i]->getGenre()
                         << endl;
                }

                cout << "\nSelecciona indice, -1 siguiente pagina, -2 salir: ";
                int idx;
                cin >> idx;

                if (idx == -1) {
                    page++;
                    continue;
                } else if (idx == -2) {
                    break;
                } else if (idx >= 0 && idx < results.size()) {
                    auto m = results[idx];
                    m->addView();

                    cout << "\nSINOPSIS:\n" << m->getPlot() << endl;

                    cout << "\n1. Like\n2. Ver mas tarde\n- Seleccionar numero para volver\n";
                    int op2;
                    cin >> op2;

                    if (op2 == 1) user.like(m);
                    else if (op2 == 2) user.addWatchLater(m);

                    break;
                }
            }
        } else if (op == 2) {
            auto wl = user.getWatchLater();

            if (wl.empty()) {
                cout << "No hay peliculas guardadas.\n";
            }

            for (auto* m : wl) {
                cout << "- " << m->getTitle()
                     << " | Director: " << m->getDirector()
                     << endl;
            }
        } else {
            user.saveToFile("user_data.txt");
            break;
        }
    }

    return 0;
}