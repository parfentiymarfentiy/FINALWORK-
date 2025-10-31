#include "TestSystem.h"
#include <iostream>

TestSystem testSystem;

void TestSystem::showUserSelection() {
    int choice;
    do {
        std::cout << "\n=== USER SELECTION ===\n";
        std::cout << "1. Admin\n";
        std::cout << "2. Guest\n";
        std::cout << "3. Exit\n";
        std::cout << "Choice: ";
        choice = getIntInput();
        
        std::unique_ptr<User> user;
        switch (choice) {
            case 1: user = std::make_unique<Admin>(); break;
            case 2: user = std::make_unique<Guest>(); break;
            case 3: std::cout << "Goodbye!\n"; return;
            default: std::cout << "Invalid choice!\n"; continue;
        }
        
        if (user) {
            user->showMenu();
        }
    } while (choice != 3);
}

void TestSystem::clearInputBuffer() {
    for(int i = 0; i < 100; i++) {
        if(std::cin.get() == '\n') break;
    }
}

int TestSystem::getIntInput() {
    char buffer[100];
    int result = 0;
    bool valid = false;
    
    while(!valid) {
        std::cin >> buffer;
        result = 0;
        valid = true;
        
        for(int i = 0; buffer[i] != '\0'; i++) {
            if(buffer[i] < '0' || buffer[i] > '9') {
                valid = false;
                break;
            }
            result = result * 10 + (buffer[i] - '0');
        }
        
        if(!valid) {
            std::cout << "Invalid input! Enter a number: ";
        }
    }
    return result;
}

void TestSystem::run() {
    showUserSelection();
}

void TestSystem::addTest(const Test& test) {
    tests.push_back(test);
}

void TestSystem::removeTest(int testId) {
    bool found = false;
    for(size_t i = 0; i < tests.size(); i++) {
        if(tests[i].getId() == testId) {
            for(size_t j = i; j < tests.size() - 1; j++) {
                tests[j] = tests[j + 1];
            }
            tests.pop_back();
            found = true;
            break;
        }
    }
    
    if(found) {
        std::cout << "Test deleted successfully!\n";
    } else {
        std::cout << "Test not found!\n";
    }
}

void TestSystem::showAllTests() const {
    if(tests.empty()) {
        std::cout << "No tests available.\n";
        return;
    }
    
    std::cout << "\n=== AVAILABLE TESTS ===\n";
    for(const auto& test : tests) {
        test.display();
    }
}