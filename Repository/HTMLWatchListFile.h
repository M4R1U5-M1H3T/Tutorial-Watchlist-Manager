#pragma once
#include "watchlistfile.h"
#include <fstream>

class HTMLWatchListFile : public WatchListFile {
public:
    HTMLWatchListFile(const string& filename) : WatchListFile(filename) {}

    void saveToFile(const vector<Tutorial>& watchList) override {
        ofstream out(filename);
        out << "<!DOCTYPE html>\n<html>\n<head>\n<title>Watch List</title>\n</head>\n<body>\n";
        out << "<table border=\"1\">\n";
        out << "<tr><td>Artist</td><td>Title</td><td>Duration</td><td>Youtube link</td></tr>\n";
        for (const auto& tutorial : watchList) {
            out << "<tr>\n";
            out << "<td>" << tutorial.getPresenter() << "</td>\n";
            out << "<td>" << tutorial.getTitle() << "</td>\n";
            out << "<td>" << tutorial.getMinutes() << ":" << tutorial.getSeconds() << "</td>\n";
            out << "<td><a href=\"" << tutorial.getLink() << "\">Link</a></td>\n";
            out << "</tr>\n";
        }
        out << "</table>\n</body>\n</html>\n";
        out.close();
    }

    void openInApp() override {
        ShellExecuteA(nullptr, "open", "watchlist.html", nullptr, nullptr, SW_SHOWDEFAULT);
    }
};
