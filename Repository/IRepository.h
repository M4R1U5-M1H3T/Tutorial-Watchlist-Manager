#pragma once
#include "../Domain/tutorial.h"
#include <vector>
using namespace std;

class IRepository {
public:
    virtual ~IRepository() = default;
    IRepository() = default;
    virtual void addTutorial(const Tutorial& tutorial) = 0;
    virtual int removeTutorial(const char* title) = 0;
    virtual int updateTutorial(const char* title, const Tutorial& newTutorial) = 0;
    virtual vector<Tutorial> getAll() const = 0;
    virtual int getSize() const = 0;
    virtual Tutorial getTutorialByTitle(const char* title) const = 0;
    virtual void addToWatchList(const Tutorial& tutorial) = 0;
    virtual int removeFromWatchList(const char* title) = 0;
    virtual vector<Tutorial> getWatchList() const = 0;
protected:
    vector<Tutorial> tutorials;
    vector<Tutorial> watchList;
};

