#include "Test.h"
#include <iostream>

int Test::nextId = 1;

Test::Test(const std::string& testTopic) : topic(testTopic), id(nextId++) {}

void Test::addQuestion(const Question& question) {
    questions.push_back(question);
}

void Test::display() const {
    std::cout << id << ". " << topic << " (Questions: " << questions.size() << ")" << std::endl;
}

int Test::takeTest() const {
    int score = 0;
    char answer;
    
    for(size_t i = 0; i < questions.size(); i++) {
        std::cout << "\nQuestion " << (i + 1) << ":\n";
        questions[i].display();
        std::cout << "Your answer: ";
        std::cin >> answer;
        
        if(questions[i].checkAnswer(answer)) {
            score++;
            std::cout << "Correct!\n";
        } else {
            std::cout << "Wrong! Correct answer: " << questions[i].getCorrectAnswer() << std::endl;
        }
    }
    
    return score;
}