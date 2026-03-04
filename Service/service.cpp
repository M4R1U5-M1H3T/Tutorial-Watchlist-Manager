#include "service.h"
#include <algorithm>
#include "exceptions.h"
#include "tutorialValidator.h"

WatchListFile* Service::getWatchListPointer() const {
    return watchList;
}

void Service::setWatchList(WatchListFile* watchList) {
    this->watchList = watchList;
}

int Service::addTutorial(const char* title, const char* presenter, int minutes, int seconds, int likes, const char* link) {
    /**
    * Adds a new tutorial to the repository.
    * @param title - The title of the tutorial.
    * @param presenter - The name of the presenter.
    * @param minutes - The duration of the tutorial in minutes.
    * @param seconds - The duration of the tutorial in seconds.
    * @param likes - The number of likes the tutorial has.
    * @param link - The URL of the tutorial.
    * @return 0 if the tutorial was successfully added, 1 if a tutorial with the same title already exists.
    * Behavior:
    * - Retrieves all tutorials from the repository.
    * - Checks if a tutorial with the given title already exists.
    * - If not found, creates a new Tutorial object and adds it to the repository.
    **/
    auto t = repository->getAll();
    auto it = find_if(t.begin(), t.end(),
                           [&](const Tutorial& tut) { return strcmp(tut.getTitle(), title) == 0; });

    if (it != t.end())
        throw RepositoryException("Tutorial with the same title already exists.");

    Tutorial tutorial(title, presenter, minutes, seconds, likes, link);
    TutorialValidator::validate(tutorial);

    repository->addTutorial(tutorial);
    return 0;
}

void Service::addToWatch(Tutorial t) {
    /**
    * Adds a new tutorial to the watchlist.
    **/
    repository->addToWatchList(t);
}

int Service::removeTutorial(const char* title) {
    /**
    * Removes a tutorial from the repository by title.
    * @param title - The title of the tutorial to be removed.
    * @return 0 if the tutorial was successfully removed, 1 if not found.
    * Behavior:
    * - Calls removeTutorial() from Repository to remove the tutorial.
    **/
    int result = repository->removeTutorial(title);
    if (result == 1)
        throw RepositoryException("Tutorial to remove not found.");
    return 0;
}

int Service::removeFromWatch(const char* title) {
    /**
    * Removes a tutorial from the watchlist by title.
    * @param title - The title of the tutorial to be removed.
    * @return 0 if the tutorial was successfully removed, 1 if not found.
    * Behavior:
    * - Calls removeFromWatchList() from Repository to remove the tutorial.
    **/
    return repository->removeFromWatchList(title);
}

int Service::updateTutorial(const char* title, const char* newTitle, const char* newPresenter, int newMinutes, int newSeconds, int newLikes, const char* newLink) {
    /**
    * Updates an existing tutorial in the repository.
    * @param title - The title of the tutorial to be updated.
    * @param newTitle - The new title of the tutorial.
    * @param newPresenter - The new presenter's name.
    * @param newMinutes - The new duration in minutes.
    * @param newSeconds - The new duration in seconds.
    * @param newLikes - The new number of likes.
    * @param newLink - The new URL of the tutorial.
    * @return 0 if the tutorial was successfully updated, 1 if not found.
    * Behavior:
    * - Creates a new Tutorial object with the updated details.
    * - Calls updateTutorial() from Repository to modify the existing tutorial.
    **/
    Tutorial newTutorial(newTitle, newPresenter, newMinutes, newSeconds, newLikes, newLink);
    TutorialValidator::validate(newTutorial);

    int result = repository->updateTutorial(title, newTutorial);
    if (result == 1)
        throw RepositoryException("Tutorial to update not found.");

    return 0;
}

vector<Tutorial> Service::getAllTutorials() const {
    /**
    * Retrieves all tutorials stored in the repository.
    * @return A DynamicVector containing all tutorials.
    * Behavior:
    * - Calls getAll() from Repository to return the list of tutorials.
    **/
    return repository->getAll();
}

vector<Tutorial> Service::getWatchList() const {
    /**
    * Retrieves all tutorials stored in the watchlist.
    * @return A DynamicVector containing all tutorials.
    * Behavior:
    * - Calls getWatchList() from Repository to return the list of tutorials.
    **/
    return repository->getWatchList();
}

vector<Tutorial> Service::filterByPresenter(char* presenter, vector<Tutorial> list) const {
    /**
    * Filters a DynVect after a presenter
    * @param presenter - the prenter
    * @return A DynVect containing all matched tutorials.
    **/
    list.erase(std::remove_if(list.begin(), list.end(),
            [&](const Tutorial& t) {
                return strstr(t.getPresenter(), presenter) == nullptr;
            }),
           list.end());

    return list;
}

Tutorial Service::getTutorialByName(char* name) {
    /**
    * Retrieves a tutorial from the list of tutorials by its name
    * @param name - the name given
    * @returns The Tutorial having that name
    **/
    auto t = repository->getAll();
    auto it = std::find_if(t.begin(), t.end(),
                           [&](const Tutorial& tut) { return strcmp(name, tut.getTitle()) == 0; });

    if (it != t.end())
        return *it;
}

vector<Tutorial> Service::getTutorialNotInWatchList() const {
    /**
    * Retrieves all tutorials that are in the repo but not in the watchlist.
    * @return A DynamicVector containing all tutorials.
    * Behavior:
    * - Calls getAll() and getWatchList() from Repository to return the list of tutorials.
    * - Makes a new DynVect that has only the tutorials needed
    **/
    vector<Tutorial> tut = repository->getAll();
    vector<Tutorial> watch = repository->getWatchList();
    vector<Tutorial> final;
    for (const auto& tutorial : tut) {
        bool isInWatchList = std::any_of(watch.begin(), watch.end(),
            [&](const Tutorial& w) {
                return strcmp(w.getTitle(), tutorial.getTitle()) == 0;
            });

        if (!isInWatchList)
            final.push_back(tutorial);
    }
    return final;
}

int Service::getTutorialCount() const {
    /**
    * Returns the total number of tutorials stored in the repository.
    * @return The number of tutorials.
    * Behavior:
    * - Calls getSize() from Repository to retrieve the count.
    **/
    return repository->getSize();
}