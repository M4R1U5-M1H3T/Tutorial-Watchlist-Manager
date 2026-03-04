#pragma once
class TestService {
private:
    void testAddTutorial();
    void testRemoveTutorial();
    void testUpdateTutorial();
    void testGetAllTutorials();
    void testFilterByPresenter();
    void testWatchListOperations();
public:
    void runAllTests();
};
