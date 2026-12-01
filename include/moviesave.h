#pragma once
#include <string>
#include <sstream>
#include <stdexcept>
#include <vector>
#include "Movie.h"

//Template
template <typename T>
T parseField(const std::string& text) {
    std::stringstream ss(text);
    T value{};
    ss >> value;

    if (ss.fail() || !(ss >> std::ws).eof()) {
        throw std::runtime_error("Could Not Read \"" + text + "\" From The Save File");
    }
    return value;
}

//Reads and writes save file
class MovieFile {
public:
    explicit MovieFile(const std::string& path);
    void save(const std::vector<Movie>& movies) const;
    std::vector<Movie> load(std::vector<std::string>& problems) const;
private:
    std::string path_;
};