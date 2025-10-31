#include "Question.h"
#include <iostream>

Question::Question(const std::string& qText, const std::vector<std::string>& opts, char correct) 
    : text(qText), options(opts), correctAnswer(correct) {}

bool Question::checkAnswer(char answer) const {
    return std::tolower(answer) == std::tolower(correctAnswer);
}

void Question::display() const {
    std::cout << text << std::endl;
    char optionChar = 'a';
    for(const auto& option : options) {
        std::cout << optionChar << ") " << option << std::endl;
        optionChar++;
    }
}