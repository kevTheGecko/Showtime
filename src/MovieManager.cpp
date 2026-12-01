#include "MovieManager.h"
#include <stdexcept>

MovieManager::MovieManager(const std::string& dataFile) : file_(dataFile) {}

//Creates a movie, adds and saves it
int MovieManager::addMovie(const std::string& title, const std::string& genre, int releaseYear) {
	Movie movie(nextId_, title, genre, releaseYear, false, 0);
	movies_.push_back(movie);
	try {
		file_.save(movies_);
	}
	catch (const std::runtime_error&) {
		movies_.pop_back();
		throw;
	}
	nextId_++;
	return movie.getId();
}

//Asks the select method to choose what to watch next
std::string MovieManager::selectMovie(const SelectMethod& method) const {
	size_t position = method.select(movies_);
	return movies_.at(position).getTitle();
}

//Finds movie and sets the rating
std::string MovieManager::rateMovie(int id, int rating) {
	Movie& movie = findMovie(id);
	Movie before = movie;
	movie.setRating(rating);
	try {
		file_.save(movies_);
	}
	catch (const std::runtime_error&) {
		movie = before;
		throw;
	}
	return movie.getTitle();
}

//Finds movie and sets watch status
std::string MovieManager::setWatched(int id, bool watched) {
	Movie& movie = findMovie(id);
	Movie before = movie;
	movie.setWatched(watched);
	try {
		file_.save(movies_);
	}
	catch (const std::runtime_error&) {
		movie = before;
		throw;
	}
	return movie.getTitle();
}

//Returns the list of movies
const std::vector<Movie>& MovieManager::getMovies() const {
	return movies_;
}

//Searches the list of movies with an id
Movie& MovieManager::findMovie(int id) {
	for (Movie& mov : movies_) {
		if (mov.getId() == id) {
			return mov;
		}
	}
	throw std::out_of_range("A Movie With ID " + std::to_string(id) + " Does Not Exist!");
}

//Loads saved movies
void MovieManager::recall() {
	std::vector<std::string> problems;
	std::vector<Movie> loaded = file_.load(problems);

	movies_ = loaded;
	nextId_ = 1;
	for (const Movie& mov : movies_) {
		if (mov.getId() >= nextId_) {
			nextId_ = mov.getId() + 1;
		}
	}

	if (!problems.empty()) {
		std::string message = "Skipped Bad Saved Movie On";
		for (const std::string& p : problems) {
			message += " " + p;
		}
		throw std::runtime_error(message);
	}
}