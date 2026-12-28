#include "application.hpp"

int Application::run(std::string filePath)
{
    std::string line;
    CommandTokens lineTokens;
    std::ifstream inputFile(filePath);

    if (!inputFile.is_open()) return 2;
    
    while (std::getline(inputFile, line, ';'))
    {
        lineTokens = Lexer::CheckTokens(line);
        commands.push_back(Parser::ParseCommand(lineTokens));    
    }
    Evaluator::RunProgram(commands);
    inputFile.close();
    return 0;
};