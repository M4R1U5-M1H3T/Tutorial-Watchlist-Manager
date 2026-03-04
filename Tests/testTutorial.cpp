#include "../testTutorial.h"
#include <sstream>

void TestTutorial::testConstructors() {
    Tutorial t1;
    assert(t1.getTitle()[0] == '\0');
    assert(t1.getPresenter()[0] == '\0');
    assert(t1.getMinutes() == 0);
    assert(t1.getSeconds() == 0);
    assert(t1.getLikes() == 0);
    assert(t1.getLink()[0] == '\0');

    Tutorial t2("C++ Basics", "John Doe", 10, 30, 100, "http://example.com");
    assert(strcmp(t2.getTitle(), "C++ Basics") == 0);
    assert(strcmp(t2.getPresenter(), "John Doe") == 0);
    assert(t2.getMinutes() == 10);
    assert(t2.getSeconds() == 30);
    assert(t2.getLikes() == 100);
    assert(strcmp(t2.getLink(), "http://example.com") == 0);

    Tutorial t3(t2);
    assert(strcmp(t3.getTitle(), t2.getTitle()) == 0);
    assert(strcmp(t3.getPresenter(), t2.getPresenter()) == 0);
    assert(t3.getMinutes() == t2.getMinutes());
    assert(t3.getSeconds() == t2.getSeconds());
    assert(t3.getLikes() == t2.getLikes());
    assert(strcmp(t3.getLink(), t2.getLink()) == 0);
}

void TestTutorial::testAssignmentOperator() {
    Tutorial t1("C++ Advanced", "Jane Doe", 20, 45, 200, "http://advanced.com");
    Tutorial t2;
    t2 = t1;
    assert(strcmp(t2.getTitle(), t1.getTitle()) == 0);
    assert(strcmp(t2.getPresenter(), t1.getPresenter()) == 0);
    assert(t2.getMinutes() == t1.getMinutes());
    assert(t2.getSeconds() == t1.getSeconds());
    assert(t2.getLikes() == t1.getLikes());
    assert(strcmp(t2.getLink(), t1.getLink()) == 0);
}

void TestTutorial::testSetters() {
    Tutorial t;
    t.setTitle("New Title");
    assert(strcmp(t.getTitle(), "New Title") == 0);

    t.setPresenter("New Presenter");
    assert(strcmp(t.getPresenter(), "New Presenter") == 0);

    t.setDuration(15, 50);
    assert(t.getMinutes() == 15);
    assert(t.getSeconds() == 50);

    t.setLikes(500);
    assert(t.getLikes() == 500);

    t.setLink("http://newlink.com");
    assert(strcmp(t.getLink(), "http://newlink.com") == 0);
}

void testStreamOperators() {
    string input = "TestTitle,TestPresenter,12,34,123,http://testlink.com\n";
    istringstream in(input);
    Tutorial t;
    in >> t;

    assert(strcmp(t.getTitle(), "TestTitle") == 0);
    assert(strcmp(t.getPresenter(), "TestPresenter") == 0);
    assert(t.getMinutes() == 12);
    assert(t.getSeconds() == 34);
    assert(t.getLikes() == 123);
    assert(strcmp(t.getLink(), "http://testlink.com") == 0);

    ostringstream out;
    out << t;
    assert(out.str() == "TestTitle,TestPresenter,12,34,123,http://testlink.com");
}

void TestTutorial::runTests() {
    testConstructors();
    testAssignmentOperator();
    testSetters();
    testStreamOperators();
    cout << "Tutorial tests passed!" << endl;
}
