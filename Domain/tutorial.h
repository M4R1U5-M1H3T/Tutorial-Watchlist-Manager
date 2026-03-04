#pragma once
#pragma warning(suppress : 4996)
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Tutorial {

public:
    Tutorial();
    Tutorial(const char* title, const char* presenter, int minutes, int seconds, int likes, const char* link);
    Tutorial(const Tutorial& other);
    Tutorial& operator=(const Tutorial& other);
    ~Tutorial();

    void setTitle(const char* newTitle);
    void setPresenter(const char* newPresenter);
    void setDuration(int minutes, int seconds);
    void setLikes(int newLikes);
    void setLink(const char* newLink);

    const char* getTitle() const;
    const char* getPresenter() const;
    int getMinutes() const;
    int getSeconds() const;
    int getLikes() const;
    const char* getLink() const;
    void display() const;

    friend std::ostream& operator<<(std::ostream& out, const Tutorial& t);
    friend std::istream& operator>>(std::istream& in, Tutorial& t);

private:
    char* title;
    char* presenter;
    int durationMinutes;
    int durationSeconds;
    int likes;
    char* link;

};