#include "../ui.h"
#include <utility>
#include <windows.h>
#include "CSVWatchListFile.h"
#include "HTMLWatchListFile.h"

UI::UI(Service& service) : service(service) {}

void UI::printMenu() {
    cout << "1. Add Tutorial\n";
    cout << "2. Remove Tutorial\n";
    cout << "3. Update Tutorial\n";
    cout << "4. Show All Tutorials\n";
    cout << "0. Exit\n";
}

void printUser() {
    cout << "1. Start browsing!\n";
    cout << "2. See your watchlist\n";
    cout << "3. Delete a tutorial from your watchlist\n";
    cout << "4. Show WatchList File\n";
    cout << "0. Exit\n";
}

void UI::printTutorials() const {
    vector<Tutorial> tutorials = service.getAllTutorials();
    for (const auto & tutorial : tutorials) {
        tutorial.display();
        cout<<"\n";
    }
}

void UI::run() {
    {
        cout << "Choose watch list file type:\n1. CSV\n2. HTML\n";
        int fileChoice;
        while (true) {
            cout<<"Enter your choice: ";
            cin >> fileChoice;
            if (fileChoice == 1) {
                service.setWatchList(new CSVWatchListFile("watchlist.csv"));
                cout << "Option saved\n";
                break;
            }
            else if (fileChoice == 2) {
                service.setWatchList(new HTMLWatchListFile("watchlist.html"));
                cout << "Option saved\n";
                break;
            }
            else {
                cout << "Choose a valid option\n";
            }
        }
        int optiune;
        while (true) {
            try {
                cout << "1. Admin Mode\n2. User Mode\n0. Exit\n";
                cout << "Enter option: ";
                cin >> optiune;
                cin.ignore();

                if (optiune == 1) {
                    cout << "ADMIN MODE" << endl;

                    while (true) {
                        printMenu();
                        cout << "Enter option: ";
                        int option;
                        cin >> option;
                        cin.ignore();

                        if (option == 0) break;

                        try {
                            if (option == 1) {
                                char title[100], presenter[100], link[200];
                                int minutes, seconds, likes;

                                cout << "Enter title: ";
                                cin.getline(title, 100);
                                cout << "Enter presenter: ";
                                cin.getline(presenter, 100);
                                cout << "Enter duration (minutes & seconds): ";
                                cin >> minutes >> seconds;
                                cout << "Enter likes: ";
                                cin >> likes;
                                cin.ignore();
                                cout << "Enter link: ";
                                cin.getline(link, 200);

                                if (service.addTutorial(title, presenter, minutes, seconds, likes, link) == 0) {
                                    cout << "Tutorial added\n";
                                } else {
                                    cout << "Could not add tutorial\n";
                                }
                            } else if (option == 2) {
                                char title[100];
                                cout << "Enter the title of the tutorial to remove: ";
                                cin.getline(title, 100);

                                if (service.removeTutorial(title) == 0) {
                                    cout << "Tutorial removed\n";
                                } else {
                                    cout << "Could not remove tutorial\n";
                                }
                            } else if (option == 3) {
                                char title[100], newTitle[100], newPresenter[100] = "", newLink[200] = "";
                                int newMinutes = -1, newSeconds = -1, newLikes = -1;

                                cout << "Enter the title of the tutorial to update: ";
                                cin.getline(title, 100);

                                bool ok = false;
                                Tutorial oldTutorial;
                                vector<Tutorial> t = service.getAllTutorials();
                                for (const auto& i : t) {
                                    if (strcmp(i.getTitle(), title) == 0) {
                                        ok = true;
                                        oldTutorial = i;
                                        break;
                                    }
                                }
                                if (ok) {
                                    cout << "Enter new title (leave empty to keep current): ";
                                    cin.getline(newTitle, 100);
                                    if (strlen(newTitle) == 0) strcpy(newTitle, oldTutorial.getTitle());

                                    cout << "Enter new presenter (leave empty to keep current): ";
                                    cin.getline(newPresenter, 100);
                                    if (strlen(newPresenter) == 0) strcpy(newPresenter, oldTutorial.getPresenter());

                                    cout << "Enter new duration in minutes (-1 to keep current): ";
                                    cin >> newMinutes;
                                    cin.ignore();
                                    if (newMinutes == -1) newMinutes = oldTutorial.getMinutes();
                                    cout << "Enter new duration in seconds (-1 to keep current): ";
                                    cin >> newSeconds;
                                    cin.ignore();
                                    if (newSeconds == -1) newSeconds = oldTutorial.getSeconds();

                                    cout << "Enter new likes (-1 to keep current): ";
                                    cin >> newLikes;
                                    cin.ignore();
                                    if (newLikes == -1) newLikes = oldTutorial.getLikes();

                                    cout << "Enter new link (leave empty to keep current): ";
                                    cin.getline(newLink, 200);
                                    if (strlen(newLink) == 0) strcpy(newLink, oldTutorial.getLink());

                                    if (service.updateTutorial(title, newTitle, newPresenter, newMinutes, newSeconds, newLikes, newLink) == 0) {
                                        cout << "Tutorial updated\n";
                                    } else {
                                        cout << "Could not update tutorial\n";
                                    }
                                } else {
                                    cout << "Tutorial not found\n";
                                }
                            } else if (option == 4) {
                                printTutorials();
                            } else {
                                cout << "Invalid option. Try again.\n";
                            }
                        } catch (const std::exception& e) {
                            cout << "An error occurred: " << e.what() << "\n";
                        }
                    }
                } else if (optiune == 2) {
                    cout << "USER MODE\n";
                    service.getWatchListPointer()->saveToFile(service.getWatchList());
                    while (true) {
                        try {
                            printUser();
                            cout << "Enter your option: ";
                            int opte;
                            cin >> opte;
                            cin.ignore();

                            if (opte == 1) {
                                vector<Tutorial> list = service.getTutorialNotInWatchList();
                                cout << "Enter the name of the presenter: ";
                                char pres[100];
                                fgets(pres, 100, stdin);
                                pres[strcspn(pres, "\n")] = 0;
                                list = service.filterByPresenter(pres, list);

                                if (list.empty()) {
                                    cout << "Tutorials not found\n";
                                } else {
                                    int k = 0;
                                    while (k < list.size()) {
                                        list[k].display();
                                        cout << "\n";
                                        ShellExecute(0, 0, list[k].getLink(), 0, 0, SW_SHOW);
                                        cout << "1. Add to watchlist!\n2. Go next!\n3. Exit\n";
                                        int opts;
                                        cout << "Enter option: ";
                                        cin >> opts;
                                        cin.ignore();
                                        if (opts == 1) {
                                            service.addToWatch(list[k]);
                                            service.getWatchListPointer()->saveToFile(service.getWatchList());
                                            k = (k + 1) % list.size();
                                        } else if (opts == 2) {
                                            k = (k + 1) % list.size();
                                        } else if (opts == 3) {
                                            break;
                                        } else {
                                            cout << "Invalid option. Try again.\n";
                                        }
                                    }
                                }
                            } else if (opte == 2) {
                                if (service.getWatchList().empty()) {
                                    cout << "Your Watchlist is empty!\n\n";
                                } else {
                                    cout << "Your Watchlist:\n";
                                    vector<Tutorial> list = service.getWatchList();
                                    for (const auto& i : list) {
                                        i.display();
                                        cout << "\n";
                                    }
                                }
                            } else if (opte == 3) {
                                cout << "Enter the name of the tutorial you wish to remove: ";
                                char name[100];
                                cin.getline(name, 100);

                                if (service.removeFromWatch(name) == 0) {
                                    cout << "Tutorial removed\n";
                                    service.getWatchListPointer()->saveToFile(service.getWatchList());
                                    while (true) {
                                        cout << "Liked it? 1->Yes / 2->No : ";
                                        int like;
                                        cin >> like;
                                        cin.ignore();
                                        if (like == 1) {
                                            Tutorial t = service.getTutorialByName(name);
                                            service.updateTutorial(name, name, t.getPresenter(), t.getMinutes(), t.getSeconds(), t.getLikes() + 1, t.getLink());
                                            cout << "You liked the tutorial!\n";
                                            break;
                                        } else if (like == 2) {
                                            cout << "We're sorry to hear that you did not like the tutorial.\n";
                                            break;
                                        } else {
                                            cout << "Invalid option. Try again.\n";
                                        }
                                    }
                                } else {
                                    cout << "Tutorial not found!\n";
                                }
                            } else if (opte == 0) {
                                break;
                            } else if (opte == 4) {
                                service.getWatchListPointer()->openInApp();
                            }else {
                                cout << "Invalid option.\n";
                            }
                        } catch (const std::exception& e) {
                            cout << "An error occurred: " << e.what() << "\n";
                        }
                    }
                } else if (optiune == 0) {
                    break;
                } else {
                    cout << "Invalid option!\n";
                }
            } catch (const std::exception& e) {
                cout << "An unexpected error occurred: " << e.what() << "\n";
            }
        }
    }
    std::remove("watchlist.html");
    std::remove("watchlist.csv");
}
