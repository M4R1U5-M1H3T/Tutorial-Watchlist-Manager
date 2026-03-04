#pragma once
#include "../Domain/tutorial.h"
#include <vector>
#include <string>
using namespace std;

class WatchListFile {
protected:
    string filename;
public:
    WatchListFile(const string& filename) : filename(filename) {}
    virtual ~WatchListFile() = default;

    virtual void saveToFile(const vector<Tutorial>& watchList) = 0;
    virtual void openInApp() = 0;
};
