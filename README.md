# 📺 C++ Tutorial Watchlist Manager

A robust desktop application developed in C++ designed to help users manage and organize programming tutorials. The application features a clean Layered Architecture and supports multiple persistence methods, including SQLite and local files.

## 🚀 Key Features

* **Advanced CRUD Operations:** Seamlessly add, remove, and update programming tutorials.
* **Watchlist Management:** Users can add tutorials to a personalized watchlist and filter them by presenter.
* **Multiple Persistence Strategies:** 
  * In-Memory storage for quick testing.
  * File-based storage (`.txt`).
  * Relational Database storage using **SQLite**.
* **Data Export:** Export the generated watchlist directly into **CSV** or **HTML** formats and open them natively in the browser/spreadsheet app.
* **Custom Exception Handling:** Implemented specific classes for repository and validation errors to ensure application stability.
* **Fully Tested:** Comprehensive unit tests covering the Domain, Repository, and Service layers.

## 🛠️ Tech Stack & Concepts

* **Language:** C++14/17
* **Database:** SQLite3
* **Concepts:** Object-Oriented Programming (OOP), Polymorphism, Operator Overloading, Layered Architecture, Memory Management.

## 🧠 What I Learned

Building this application cemented my knowledge of C++ memory management and OOP principles. I learned how to use polymorphic behavior to switch between different repository types dynamically (Memory, File, SQL) without changing the core business logic. I also gained hands-on experience integrating a third-party library (SQLite) into a C++ project.