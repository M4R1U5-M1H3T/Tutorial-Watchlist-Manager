#include "UI/ui.h"
#include "Tests/testTutorial.h"
#include "Tests/testRepository.h"
#include "Tests/testService.h"
#include "Repository/SQLRepo.h"

void tests() {
    TestTutorial tester1;
    tester1.runTests();

    testRepository tester2;
    tester2.runAllTests();

    TestService tester3;
    tester3.runAllTests();
}

int main() {

    {
        try {
            IRepository* repo = new FileRepo("repository.txt");
            Service service(repo);
            UI ui(service);
            ui.run();
        }catch (...) {
            cout << "Could not run the program !";
        }
    }

    tests();

    return 0;
}