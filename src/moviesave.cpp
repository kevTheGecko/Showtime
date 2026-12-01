#include "moviesave.h"
#include <fstream>

MovieFile::MovieFile(const std::string& path) : path_(path) {}

//Writes every movie as one row
void MovieFile::save(const std::vector<Movie>& movies) const {
    std::ofstream file(path_);
    if (!file) {
        throw std::runtime_error("Could Not Open The Save File For Writing!");
    }
    for (const Movie& mov : movies) {
        file << mov << "\n";
    }
    if (!file) {
        throw std::runtime_error("Could Not Finish Writing The Save File!");
    }
}

//Loads movies and handles errors
std::vector<Movie> MovieFile::load(std::vector<std::string>& problems) const {
    std::ifstream file(path_);
    if (!file) {
        throw std::runtime_error("Could Not Open The Save File!");
    }

    std::vector<Movie> loaded;
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        lineNumber++;
        if (line.empty()) continue;

        try {
            std::vector<std::string> row;
            std::stringstream s(line);
            std::string word;
            while (std::getline(s, word, ',')) {
                row.push_back(word);
            }

            if (row.size() != 6) {
                throw std::runtime_error("Wrong Number Of Fields!");
            }

            loaded.push_back(Movie(parseField<int>(row[0]), row[1], row[2], parseField<int>(row[3]), parseField<bool>(row[4]), parseField<int>(row[5])));
        }
        catch (const std::exception& e) {
            problems.push_back("Line " + std::to_string(lineNumber) + " (" + e.what() + ")");
        }
    }
    return loaded;
}