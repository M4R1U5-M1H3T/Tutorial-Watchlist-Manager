#pragma once
#include "IRepository.h"
#include <sqlite3.h>
#include <string>

class SQLRepo : public IRepository {
private:
    sqlite3* db;
    std::string dbName;

    void executeSQL(const std::string& sql) const;

public:
    explicit SQLRepo(const std::string& databaseName = "tutorials.db");
    ~SQLRepo() override;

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
