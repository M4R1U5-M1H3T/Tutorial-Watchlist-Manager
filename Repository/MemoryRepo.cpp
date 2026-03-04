#include "../MemoryRepo.h"
#include <algorithm>
#include <fstream>
using namespace std;

MemoryRepo::MemoryRepo() {
    /**
    * Initializes a Repository object.
    * Behavior:
    * - Initializes an empty DynamicVector to store tutorials.
    */
    // here add 10 examples
    tutorials.push_back(Tutorial("C++ Basics","John Doe",15,30,100,"https://www.youtube.com/watch?v=MNeX4EGtR5Y"));
    tutorials.push_back(Tutorial("Advanced OOP in C++","Jane Smith",25,0,250,"https://www.youtube.com/watch?v=wN0x9eZLix4"));
    tutorials.push_back(Tutorial("Data Structures with C++","David Johnson",40,15,320,"https://www.youtube.com/watch?v=B31LgI4Y4DQ"));
    tutorials.push_back(Tutorial("Algorithms Explained","Emily Brown",35,45,410,"https://www.youtube.com/watch?v=ZnBF2GeAKbo"));
    tutorials.push_back(Tutorial("STL Fundamentals","Michael White",20,30,150,"https://www.youtube.com/watch?v=tXUXl_RzkAk"));
}

void MemoryRepo::addTutorial(const Tutorial& tutorial) {
    /**
    * Adds a tutorial to the repository.
    * @param tutorial - The tutorial to be added.
    * Behavior:
    * - Calls the add() function of DynamicVector to store the tutorial.
    **/
    tutorials.push_back(tutorial);
}

void MemoryRepo::addToWatchList(const Tutorial& tutorial) {
    /**
    * Adds a tutorial to the watchlist.
    * @param tutorial - The tutorial to be added.
    * Behavior:
    * - Calls the add() function of DynamicVector to store the tutorial.
    **/
    watchList.push_back(tutorial);
}

int MemoryRepo::removeTutorial(const char* title) {
    /**
    * Removes a tutorial from the repository by title.
    * @param title - The title of the tutorial to be removed.
    * @return 0 if the tutorial was successfully removed, 1 if not found.
    * Behavior:
    * - Iterates through the tutorials to find a match by title.
    * - Calls remove() from DynamicVector if found.
    **/
    auto it = find_if(tutorials.begin(), tutorials.end(),
                       [&](const Tutorial& t) { return strcmp(t.getTitle(), title) == 0; });

    if (it != tutorials.end()) {
        tutorials.erase(it);
        return 0;
    }
    return 1;

}

int MemoryRepo::removeFromWatchList(const char* title) {
    /**
    * Removes a tutorial from the watchlist by title.
    * @param title - The title of the tutorial to be removed.
    * @return 0 if the tutorial was successfully removed, 1 if not found.
    * Behavior:
    * - Iterates through the tutorials to find a match by title.
    * - Calls remove() from DynamicVector if found.
    **/
    auto it = find_if(watchList.begin(), watchList.end(),
                       [&](const Tutorial& t) { return strcmp(t.getTitle(), title) == 0; });

    if (it != watchList.end()) {
        watchList.erase(it);
        return 0;
    }
    return 1;
}

int MemoryRepo::updateTutorial(const char* title, const Tutorial& newTutorial) {
    /**
    * Updates an existing tutorial in the repository.
    * @param title - The title of the tutorial to be updated.
    * @param newTutorial - The new tutorial to replace the old one.
    * @return 0 if the tutorial was successfully updated, 1 if not found.
    * Behavior:
    * - Iterates through the tutorials to find a match by title.
    * - If found, replaces the tutorial with newTutorial.
    **/
    auto it = std::find_if(tutorials.begin(), tutorials.end(),
                       [&](const Tutorial& t) { return strcmp(t.getTitle(), title) == 0; });

    if (it != tutorials.end()) {
        *it = newTutorial;
        return 0;
    }
    return 1;
}

vector<Tutorial> MemoryRepo::getAll() const {
    /**
    * Retrieves all tutorials stored in the repository.
    * @return A DynamicVector containing all tutorials.
    **/
    return tutorials;
}

vector<Tutorial> MemoryRepo::getWatchList() const {
    /**
    * Retrieves all tutorials stored in the watchlist.
    * @return A DynamicVector containing all tutorials.
    **/
    return watchList;
}

int MemoryRepo::getSize() const {
    /**
    * Returns the number of tutorials stored in the repository.
    * @return The total number of tutorials.
    **/
    return tutorials.size();
}

Tutorial MemoryRepo::getTutorialByTitle(const char* title) const {
    /**
    * Retrieves a tutorial by its title.
    * @param title - The title of the tutorial to be retrieved.
    * @return The tutorial if found, otherwise returns a default Tutorial object.
    * Behavior:
    * - Iterates through the tutorials to find a match by title.
    * - Returns the tutorial if found; otherwise, returns an empty Tutorial.
    **/
    auto it = std::find_if(tutorials.begin(), tutorials.end(),
                       [&](const Tutorial& t) { return strcmp(t.getTitle(), title) == 0; });
    if (it != tutorials.end()) {
        return *it;
    }
    return Tutorial();
}