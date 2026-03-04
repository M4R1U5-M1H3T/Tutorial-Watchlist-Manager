#pragma once
#include "IRepository.h"

class MemoryRepo : public IRepository {

public:
    MemoryRepo();
    void addTutorial(const Tutorial& tutorial) override;
    int removeTutorial(const char* title) override;
    int updateTutorial(const char* title, const Tutorial& newTutorial) override;
    vector<Tutorial> getAll() const override;
    int getSize() const override;
    Tutorial getTutorialByTitle(const char* title) const override;
    void addToWatchList(const Tutorial& tutorial) override;
    int removeFromWatchList(const char* title) override;
    vector<Tutorial> getWatchList() const override;
};
