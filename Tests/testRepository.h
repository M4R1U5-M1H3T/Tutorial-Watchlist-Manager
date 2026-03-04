#pragma once

class testRepository {
public:
    void runAllTests();

private:
    void testAddTutorial();
    void testRemoveTutorial();
    void testUpdateTutorial();
    void testGetAll();
    void testGetSize();
    void testGetTutorialByTitle();
    void testWatchListOperations();
    void testFileRepo();
};
