#include "User.h"
#include "TestSystem.h"
#include <iostream>
#include <limits>

extern TestSystem testSystem;

bool Admin::authenticate() {
    std::string inputPassword;
    std::cout << "Enter password: ";
    std::cin >> inputPassword;
    return inputPassword == password;
}

void Admin::createTest() {
    std::string topic;
    int questionsCount;
    
    std::cout << "Enter test topic: ";
    std::cin.ignore();
    std::getline(std::cin, topic);
    
    std::cout << "How many questions? ";
    std::cin >> questionsCount;
    
    Test test(topic);
    
    for(int i = 0; i < questionsCount; i++) {
        std::string questionText;
        std::vector<std::string> options(4);
        char correctAnswer;
        
        std::cout << "\nQuestion " << (i + 1) << ":\n";
        std::cout << "Enter question: ";
        std::cin.ignore();
        std::getline(std::cin, questionText);
        
        for(int j = 0; j < 4; j++) {
            std::cout << "Enter option " << char('a' + j) << ": ";
            std::getline(std::cin, options[j]);
        }
        
        std::cout << "Enter correct answer (a/b/c/d): ";
        std::cin >> correctAnswer;
        
        Question question(questionText, options, correctAnswer);
        test.addQuestion(question);
    }
    
    testSystem.addTest(test);
    std::cout << "Test created successfully!\n";
}

void Admin::showTests() {
    testSystem.showAllTests();
}

void Admin::deleteTest() {
    showTests();
    int testId;
    std::cout << "Enter test ID to delete: ";
    std::cin >> testId;
    testSystem.removeTest(testId);
}

void Admin::showMenu() {
    if(!authenticate()) {
        std::cout << "Wrong password!\n";
        return;
    }
    
    int choice;
    do {
        std::cout << "\n=== ADMIN MENU ===\n";
        std::cout << "1. Create test\n";
        std::cout << "2. Show tests\n";
        std::cout << "3. Delete test\n";
        std::cout << "4. Exit to user selection\n";
        std::cout << "Choice: ";
        std::cin >> choice;
        
        switch(choice) {
            case 1: createTest(); break;
            case 2: showTests(); break;
            case 3: deleteTest(); break;
            case 4: std::cout << "Returning to user selection...\n"; break;
            default: std::cout << "Invalid choice!\n";
        }
    } while(choice != 4);
}

void Guest::takeTest() {
    testSystem.showAllTests();
    
    if(testSystem.getTests().empty()) {
        std::cout << "No tests available!\n";
        return;
    }
    
    int testId;
    std::cout << "Enter test ID: ";
    std::cin >> testId;
    
    for(const auto& test : testSystem.getTests()) {
        if(test.getId() == testId) {
            int score = test.takeTest();
            std::cout << "\n=== RESULTS ===\n";
            std::cout << "Correct answers: " << score << "/" << test.getQuestionsCount() << std::endl;
            return;
        }
    }
    
    std::cout << "Test not found!\n";
}

void Guest::viewTests() {
    testSystem.showAllTests();
}

void Guest::showMenu() {
    int choice;
    do {
        std::cout << "\n=== GUEST MENU ===\n";
        std::cout << "1. Take test\n";
        std::cout << "2. View tests\n";
        std::cout << "3. Exit to user selection\n";
        std::cout << "Choice: ";
        std::cin >> choice;
        
        switch(choice) {
            case 1: takeTest(); break;
            case 2: viewTests(); break;
            case 3: std::cout << "Returning to user selection...\n"; break;
            default: std::cout << "Invalid choice!\n";
        }
    } while(choice != 3);
}