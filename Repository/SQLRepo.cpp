#include "SQLRepo.h"
#include <stdexcept>
#include <sstream>
#include <cstring>

SQLRepo::SQLRepo(const std::string& databaseName) : dbName(databaseName) {
    if (sqlite3_open(dbName.c_str(), &db)) {
        throw std::runtime_error("Cannot open database: " + std::string(sqlite3_errmsg(db)));
    }

    executeSQL("CREATE TABLE IF NOT EXISTS Tutorials (title TEXT PRIMARY KEY, presenter TEXT, minutes INTEGER, seconds INTEGER, likes INTEGER, link TEXT);");
    executeSQL("CREATE TABLE IF NOT EXISTS WatchList (title TEXT PRIMARY KEY, presenter TEXT, minutes INTEGER, seconds INTEGER, likes INTEGER, link TEXT);");
}

SQLRepo::~SQLRepo() {
    sqlite3_close(db);
}

void SQLRepo::executeSQL(const std::string& sql) const {
    char* errMsg = nullptr;
    if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::string error = errMsg;
        sqlite3_free(errMsg);
        throw std::runtime_error("SQL error: " + error);
    }
}

void SQLRepo::addTutorial(const Tutorial& tutorial) {
    std::stringstream ss;
    ss << "INSERT INTO Tutorials VALUES ('"
       << tutorial.getTitle() << "', '"
       << tutorial.getPresenter() << "', "
       << tutorial.getMinutes() << ", "
       << tutorial.getSeconds() << ", "
       << tutorial.getLikes() << ", '"
       << tutorial.getLink() << "');";
    executeSQL(ss.str());
}

int SQLRepo::removeTutorial(const char* title) {
    std::stringstream ss;
    ss << "DELETE FROM Tutorials WHERE title = '" << title << "';";
    executeSQL(ss.str());
    return sqlite3_changes(db) > 0 ? 0 : 1;
}

int SQLRepo::updateTutorial(const char* title, const Tutorial& t) {
    std::stringstream ss;
    ss << "UPDATE Tutorials SET "
       << "presenter = '" << t.getPresenter() << "', "
       << "minutes = " << t.getMinutes() << ", "
       << "seconds = " << t.getSeconds() << ", "
       << "likes = " << t.getLikes() << ", "
       << "link = '" << t.getLink() << "' "
       << "WHERE title = '" << title << "';";
    executeSQL(ss.str());
    return sqlite3_changes(db) > 0 ? 0 : 1;
}

vector<Tutorial> SQLRepo::getAll() const {
    vector<Tutorial> result;
    const char* sql = "SELECT * FROM Tutorials;";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            result.emplace_back(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)),
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
                sqlite3_column_int(stmt, 2),
                sqlite3_column_int(stmt, 3),
                sqlite3_column_int(stmt, 4),
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5))
            );
        }
    }
    sqlite3_finalize(stmt);
    return result;
}

int SQLRepo::getSize() const {
    const char* sql = "SELECT COUNT(*) FROM Tutorials;";
    sqlite3_stmt* stmt;
    int count = 0;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK && sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return count;
}

Tutorial SQLRepo::getTutorialByTitle(const char* title) const {
    std::stringstream ss;
    ss << "SELECT * FROM Tutorials WHERE title = '" << title << "';";
    sqlite3_stmt* stmt;
    Tutorial result;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            result = Tutorial(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)),
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
                sqlite3_column_int(stmt, 2),
                sqlite3_column_int(stmt, 3),
                sqlite3_column_int(stmt, 4),
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5))
            );
        }
    }
    sqlite3_finalize(stmt);
    return result;
}

void SQLRepo::addToWatchList(const Tutorial& tutorial) {
    std::stringstream ss;
    ss << "INSERT INTO WatchList VALUES ('"
       << tutorial.getTitle() << "', '"
       << tutorial.getPresenter() << "', "
       << tutorial.getMinutes() << ", "
       << tutorial.getSeconds() << ", "
       << tutorial.getLikes() << ", '"
       << tutorial.getLink() << "');";
    executeSQL(ss.str());
}

int SQLRepo::removeFromWatchList(const char* title) {
    std::stringstream ss;
    ss << "DELETE FROM WatchList WHERE title = '" << title << "';";
    executeSQL(ss.str());
    return sqlite3_changes(db) > 0 ? 0 : 1;
}

vector<Tutorial> SQLRepo::getWatchList() const {
    vector<Tutorial> result;
    const char* sql = "SELECT * FROM WatchList;";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            result.emplace_back(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)),
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
                sqlite3_column_int(stmt, 2),
                sqlite3_column_int(stmt, 3),
                sqlite3_column_int(stmt, 4),
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5))
            );
        }
    }
    sqlite3_finalize(stmt);
    return result;
}

