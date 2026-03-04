#include "tutorial.h"

Tutorial::Tutorial() {
    title = new char[1];
    title[0] = '\0';
    presenter = new char[1];
    presenter[0] = '\0';
    durationMinutes = 0;
    durationSeconds = 0;
    likes = 0;
    link = new char[1];
    link[0] = '\0';
}

Tutorial::Tutorial(const char* t, const char* p, int min, int sec, int l, const char* lk) {
    title = new char[strlen(t) + 1];
    strcpy(title, t);
    presenter = new char[strlen(p) + 1];
    strcpy(presenter, p);
    durationMinutes = min;
    durationSeconds = sec;
    likes = l;
    link = new char[strlen(lk) + 1];
    strcpy(link, lk);
}

Tutorial::Tutorial(const Tutorial& other) {
    title = new char[strlen(other.title) + 1];
    strcpy(title, other.title);
    presenter = new char[strlen(other.presenter) + 1];
    strcpy(presenter, other.presenter);
    durationMinutes = other.durationMinutes;
    durationSeconds = other.durationSeconds;
    likes = other.likes;
    link = new char[strlen(other.link) + 1];
    strcpy(link, other.link);
}

Tutorial& Tutorial::operator=(const Tutorial& other) {
    if (this == &other) return *this;

    delete[] title;
    delete[] presenter;
    delete[] link;

    title = new char[strlen(other.title) + 1];
    strcpy(title, other.title);

    presenter = new char[strlen(other.presenter) + 1];
    strcpy(presenter, other.presenter);

    durationMinutes = other.durationMinutes;
    durationSeconds = other.durationSeconds;
    likes = other.likes;

    link = new char[strlen(other.link) + 1];
    strcpy(link, other.link);

    return *this;
}

Tutorial::~Tutorial() {
    delete[] title;
    delete[] presenter;
    delete[] link;
}

void Tutorial::setTitle(const char* newTitle) {
    char* temp = new char[strlen(newTitle) + 1];
    strcpy(temp, newTitle);
    delete[] title;
    title = temp;
}

void Tutorial::setPresenter(const char* newPresenter) {
    char* temp = new char[strlen(newPresenter) + 1];
    strcpy(temp, newPresenter);
    delete[] presenter;
    presenter = temp;
}

void Tutorial::setDuration(int minutes, int seconds) {
    durationMinutes = minutes;
    durationSeconds = seconds;
}

void Tutorial::setLikes(int newLikes) {
    likes = newLikes;
}

void Tutorial::setLink(const char* newLink) {
    char* temp = new char[strlen(newLink) + 1];
    strcpy(temp, newLink);
    delete[] link;
    link = temp;
}

const char* Tutorial::getTitle() const {
    return title;
}

const char* Tutorial::getPresenter() const {
    return presenter;
}

int Tutorial::getMinutes() const {
    return durationMinutes;
}

int Tutorial::getSeconds() const {
    return durationSeconds;
}

int Tutorial::getLikes() const {
    return likes;
}

const char* Tutorial::getLink() const {
    return link;
}

void Tutorial::display() const { cout << "Title: " << title << "\nPresenter: " << presenter << "\nDuration: " << durationMinutes << "m " << durationSeconds << "s" << "\nLikes: " << likes << "\nLink: " << link << "\n";}

ostream& operator<<(ostream& out, const Tutorial& t) {
    out << t.title << ',' << t.presenter << ',' << t.durationMinutes << ','
        << t.durationSeconds << ',' << t.likes << ',' << t.link;
    return out;
}

istream& operator >> (istream& in, Tutorial& t) {
    char line[300];
    in.getline(line, 300);
    int v = 0, j = 0;

    // title
    char title[100];
    while (line[v] != ',' && line[v] != '\0') title[j++] = line[v++];
    title[j] = '\0'; v++; j = 0;
    t.setTitle(title);

    // presenter
    char presenter[100];
    while (line[v] != ',' && line[v] != '\0') presenter[j++] = line[v++];
    presenter[j] = '\0'; v++; j = 0;
    t.setPresenter(presenter);

    // minutes
    char minutesstr[10];
    while (line[v] != ',' && line[v] != '\0') minutesstr[j++] = line[v++];
    minutesstr[j] = '\0'; v++; j = 0;
    int durationMinutes = 0;
    for (int k = 0; minutesstr[k]; ++k)
        durationMinutes = durationMinutes * 10 + (minutesstr[k] - '0');

    // seconds
    char secondsstr[10];
    while (line[v] != ',' && line[v] != '\0') secondsstr[j++] = line[v++];
    secondsstr[j] = '\0'; v++; j = 0;
    int durationSeconds = 0;
    for (int k = 0; secondsstr[k]; ++k)
        durationSeconds = durationSeconds * 10 + (secondsstr[k] - '0');
    t.setDuration(durationMinutes, durationSeconds);

    // likes
    char likesstr[10];
    while (line[v] != ',' && line[v] != '\0') likesstr[j++] = line[v++];
    likesstr[j] = '\0'; v++; j = 0;
    int likes = 0;
    for (int k = 0; likesstr[k]; ++k)
        likes = likes * 10 + (likesstr[k] - '0');
    t.setLikes(likes);

    // link
    char link[100];
    while (line[v] != '\0') link[j++] = line[v++];
    link[j] = '\0';
    t.setLink(link);

    return in;
}
