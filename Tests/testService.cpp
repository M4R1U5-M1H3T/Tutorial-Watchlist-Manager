#include "../testService.h"
#include "service.h"
#include "MemoryRepo.h"
#include <cassert>
#include <cstdio>

void TestService::testAddTutorial() {
    MemoryRepo repo;
    Service service(&repo);

    assert(service.getTutorialCount() == 5);
    service.addTutorial("t1", "p1", 1, 1, 1, "link1");
    assert(service.getTutorialCount() == 6);

    try {
        service.addTutorial("t1", "p1", 1, 1, 1, "link1");
        assert(false);
    } catch (...) {
        assert(true);
    }
}

void TestService::testRemoveTutorial() {
    MemoryRepo repo;
    Service service(&repo);
    service.addTutorial("t1", "p1", 1, 1, 1, "link1");
    assert(service.getTutorialCount() == 6);

    service.removeTutorial("t1");
    assert(service.getTutorialCount() == 5);

    try {
        service.removeTutorial("t1");
        assert(false);
    } catch (...) {
        assert(true);
    }
}

void TestService::testUpdateTutorial() {
    MemoryRepo repo;
    Service service(&repo);
    service.addTutorial("t1", "p1", 1, 1, 1, "link1");

    service.updateTutorial("t1", "t2", "p2", 2, 2, 2, "link2");
    auto t = service.getAllTutorials()[5];
    assert(strcmp(t.getTitle(), "t2") == 0);
    assert(t.getLikes() == 2);
}

void TestService::testGetAllTutorials() {
    MemoryRepo repo;
    Service service(&repo);
    service.addTutorial("t1", "p1", 1, 1, 1, "link1");
    service.addTutorial("t2", "p2", 1, 1, 1, "link2");

    auto list = service.getAllTutorials();
    assert(list.size() == 7);
}

void TestService::testFilterByPresenter() {
    MemoryRepo repo;
    Service service(&repo);
    service.addTutorial("t1", "ana", 1, 1, 1, "link1");
    service.addTutorial("t2", "maria", 1, 1, 1, "link2");

    auto all = service.getAllTutorials();
    auto filtered = service.filterByPresenter((char*)"ana", all);
    assert(filtered.size() == 1);
    assert(strcmp(filtered[0].getPresenter(), "ana") == 0);
}

void TestService::testWatchListOperations() {
    MemoryRepo repo;
    Service service(&repo);
    service.addTutorial("t1", "p1", 1, 1, 1, "link1");
    Tutorial t = service.getAllTutorials()[5];

    service.addToWatch(t);
    assert(service.getWatchList().size() == 1);

    service.removeFromWatch("t1");
    assert(service.getWatchList().empty());

    auto notInWatch = service.getTutorialNotInWatchList();
    assert(notInWatch.size() == 6);
}

void TestService::runAllTests() {
    testAddTutorial();
    testRemoveTutorial();
    testUpdateTutorial();
    testGetAllTutorials();
    testFilterByPresenter();
    testWatchListOperations();

    cout << "Service tests passed!\n";
}
