#include "../testRepository.h"
#include "../testRepository.h"
#include "MemoryRepo.h"
#include "FileRepo.h"
#include <cassert>
#include <cstring>
#include <fstream>
#include <iostream>

using namespace std;

void testRepository::runAllTests() {
    testAddTutorial();
    testRemoveTutorial();
    testUpdateTutorial();
    testGetAll();
    testGetSize();
    testGetTutorialByTitle();
    testWatchListOperations();
    testFileRepo();
    cout << "Repository tests passed!\n";
}

void testRepository::testAddTutorial() {
    MemoryRepo repo;
    int initialSize = repo.getSize();
    Tutorial t("Test Title", "Test Presenter", 10, 20, 300, "link");
    repo.addTutorial(t);
    assert(repo.getSize() == initialSize + 1);
}

void testRepository::testRemoveTutorial() {
    MemoryRepo repo;
    Tutorial t("UniqueTitle", "Presenter", 5, 5, 100, "link");
    repo.addTutorial(t);
    int result = repo.removeTutorial("UniqueTitle");
    assert(result == 0);
    assert(repo.getTutorialByTitle("UniqueTitle").getTitle() == nullptr || strlen(repo.getTutorialByTitle("UniqueTitle").getTitle()) == 0);
}

void testRepository::testUpdateTutorial() {
    MemoryRepo repo;
    Tutorial t("UpdateTitle", "Old", 1, 1, 1, "link1");
    repo.addTutorial(t);
    Tutorial tNew("UpdateTitle", "New Presenter", 2, 2, 2, "link2");
    int result = repo.updateTutorial("UpdateTitle", tNew);
    assert(result == 0);
    Tutorial updated = repo.getTutorialByTitle("UpdateTitle");
    assert(strcmp(updated.getPresenter(), "New Presenter") == 0);
}

void testRepository::testGetAll() {
    MemoryRepo repo;
    auto all = repo.getAll();
    assert(!all.empty());
}

void testRepository::testGetSize() {
    MemoryRepo repo;
    int size = repo.getSize();
    assert(size >= 5);  // pentru că în constructor ai 5 deja
}

void testRepository::testGetTutorialByTitle() {
    MemoryRepo repo;
    Tutorial t("FindMe", "P", 1, 2, 3, "link");
    repo.addTutorial(t);
    Tutorial found = repo.getTutorialByTitle("FindMe");
    assert(strcmp(found.getTitle(), "FindMe") == 0);
}

void testRepository::testWatchListOperations() {
    MemoryRepo repo;
    Tutorial t("WL", "Watch", 1, 1, 1, "link");
    repo.addToWatchList(t);
    auto watchList = repo.getWatchList();
    assert(!watchList.empty());
    int result = repo.removeFromWatchList("WL");
    assert(result == 0);
}

void testRepository::testFileRepo() {
    {
        ofstream fout("testrepo.txt");
        fout << "1\n";
        fout << "FileTutorial,FilePresenter,5,10,20,filelink\n";
        fout.close();
    }

    {
        FileRepo repo((char*)"testrepo.txt");
        assert(repo.getSize() == 1);
        Tutorial t("NewT", "P", 1, 1, 1, "l");
        repo.addTutorial(t);
        assert(repo.getSize() == 2);
        assert(repo.removeTutorial("FileTutorial") == 0);
        assert(repo.getTutorialByTitle("NewT").getLikes() == 1);
    }

    std::remove("testrepo.txt");
}
