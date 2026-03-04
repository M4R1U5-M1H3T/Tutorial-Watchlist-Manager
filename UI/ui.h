#pragma once
#include "../Service/service.h"

class UI {

public:
    UI(Service& service);
    void run();
    static void printMenu();
    void printTutorials() const;
private:
    Service& service;
};