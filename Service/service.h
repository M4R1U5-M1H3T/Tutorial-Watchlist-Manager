#pragma once
#include "../Repository/MemoryRepo.h"
#include "../Repository/FileRepo.h"
#include "../Repository/IRepository.h"
#include "../Repository/WatchListFile.h"

class Service {

public:
    Service(IRepository* repo) : repository(repo), watchList(nullptr) {};

    int addTutorial(const char* title, const char* presenter, int minutes, int seconds, int likes, const char* link);
    int removeTutorial(const char* title);
    int updateTutorial(const char* title, const char* newTitle, const char* newPresenter, int newMinutes, int newSeconds, int newLikes, const char* newLink);
    vector<Tutorial> getAllTutorials() const;
    int getTutorialCount() const;

    void addToWatch(Tutorial t);
    int removeFromWatch(const char* title);
    vector<Tutorial> getWatchList() const;
    vector<Tutorial> getTutorialNotInWatchList() const;
    vector<Tutorial> filterByPresenter(char* presenter, vector<Tutorial> list) const;
    Tutorial getTutorialByName(char* name);
    void setWatchList(WatchListFile* watchList);
    WatchListFile* getWatchListPointer() const;

private:
    IRepository* repository;
    WatchListFile* watchList;
};