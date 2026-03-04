#pragma once
#include "../Domain/tutorial.h"
#include <cassert>
#include <iostream>
using namespace std;

class TestTutorial {
    public:
        void runTests();
    private:
        void testConstructors();
        void testAssignmentOperator();
        void testSetters();
};
