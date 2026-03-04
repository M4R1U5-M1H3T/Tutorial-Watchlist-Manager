#pragma once
#include "watchlistfile.h"
#include <fstream>

class CSVWatchListFile : public WatchListFile {
public:
    CSVWatchListFile(const string& filename) : WatchListFile(filename) {}

    void saveToFile(const vector<Tutorial>& watchList) override {
        ofstream out(filename);
        for (const auto& tutorial : watchList) {
            out << tutorial.getPresenter() << ","
                << tutorial.getTitle() << ","
                << tutorial.getMinutes() << ","
                << tutorial.getSeconds() << ","
                << tutorial.getLink() << "\n";
        }
        out.close();
    }

    void openInApp() override {
        ShellExecuteA(nullptr, "open", "watchlist.csv", nullptr, nullptr, SW_SHOWDEFAULT);
    }
};
