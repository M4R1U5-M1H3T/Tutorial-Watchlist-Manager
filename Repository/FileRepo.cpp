#include "FileRepo.h"
#include <algorithm>
#include <fstream>
using namespace std;

FileRepo::FileRepo(char filename[100]){
    ifstream fin(filename);
    char sizestr[100];
    fin.getline(sizestr, 100);
    int o = 0;
    int size = 0;
    while (o < strlen(sizestr)) {
        size = size*10 + (sizestr[o] - '0');
        o++;
    }
    for (int i = 0; i < size; i++) {
        Tutorial t = Tutorial();
        fin >> t;
        tutorials.push_back(t);
    }
    fin.close();
    strcpy(fileName,filename);
    fileName[strlen(filename)] = '\0';
}

FileRepo::~FileRepo() {
    ofstream fout(fileName);
    fout << tutorials.size() << endl;
    for (const auto& tutorial : tutorials) {
        fout << tutorial << endl;
    }
    fout.close();
}


void FileRepo::addTutorial(const Tutorial& tutorial) {
    /**
    * Adds a tutorial to the repository.
    * @param tutorial - The tutorial to be added.
    * Behavior:
    * - Calls the add() function of DynamicVector to store the tutorial.
    **/
    tutorials.push_back(tutorial);
}

void FileRepo::addToWatchList(const Tutorial& tutorial) {
    /**
    * Adds a tutorial to the watchlist.
    * @param tutorial - The tutorial to be added.
    * Behavior:
    * - Calls the add() function of DynamicVector to store the tutorial.
    **/
    watchList.push_back(tutorial);
}

int FileRepo::removeTutorial(const char* title) {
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

int FileRepo::removeFromWatchList(const char* title) {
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

int FileRepo::updateTutorial(const char* title, const Tutorial& newTutorial) {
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

vector<Tutorial> FileRepo::getAll() const {
    /**
    * Retrieves all tutorials stored in the repository.
    * @return A DynamicVector containing all tutorials.
    **/
    return tutorials;
}

vector<Tutorial> FileRepo::getWatchList() const {
    /**
    * Retrieves all tutorials stored in the watchlist.
    * @return A DynamicVector containing all tutorials.
    **/
    return watchList;
}

int FileRepo::getSize() const {
    /**
    * Returns the number of tutorials stored in the repository.
    * @return The total number of tutorials.
    **/
    return tutorials.size();
}

Tutorial FileRepo::getTutorialByTitle(const char* title) const {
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