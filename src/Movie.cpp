#include "Movie.h"
#include <stdexcept>

//How a movie is created, read through, and changed
Movie::Movie(int id, const std::string& title, const std::string& genre, int releaseYear, bool watched, int rating)
    : id_(id), title_(title), genre_(genre), releaseYear_(releaseYear), watched_(watched), rating_(rating){
    if (title.empty()) {
        throw std::invalid_argument("Title Cannot be Empty!");
    }
    
    //Checks ReleaseYear/Rating requirements
    if (releaseYear < 1 || releaseYear > 2026) {
        throw std::invalid_argument("Not a Valid Year Sorry!");
    }
    if (rating < 0 || rating > 5) {
        throw std::invalid_argument("Rating Must Be From 0 to 5!");
    }

    //Checks for commas
    if (title.find(',') != std::string::npos || genre.find(',') != std::string::npos) {
        throw std::invalid_argument("Title and Genre Cannot Contain Commas!");
    }
}


//Getters: Return movie information
int Movie::getId() const { return id_; }
std::string Movie::getTitle() const { return title_; }
std::string Movie::getGenre() const { return genre_; }
int Movie::getReleaseYear() const { return releaseYear_; }
bool Movie::isWatched() const { return watched_; }
int Movie::getRating() const { return rating_; }

//Changes watch status
void Movie::setWatched(bool watched) {
    watched_ = watched;
}

//Changes rating 1-5
void Movie::setRating(int rating) {
    if (rating < 1 || rating > 5) {
        throw std::invalid_argument("Please Pick a Number From 1-5!");
    }
    rating_ = rating;
}

//Writes all the movie information for output
std::ostream& operator<<(std::ostream& out, const Movie& movie) { 
    out << movie.getId() << "," << movie.getTitle() << "," << movie.getGenre() << "," << movie.getReleaseYear() << "," << movie.isWatched() << "," << movie.getRating();
    return out;
}