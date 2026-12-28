#include "application.hpp"

int Application::run(std::string filePath)
{
    std::string line;
    CommandTokens lineTokens;
    std::ifstream inputFile(filePath);

    if (!inputFile.is_open()) return NULL_FILE_CODE;
    
    while (std::getline(inputFile, line, SEMICOLON_CHAR))
    {
        lineTokens = Lexer::CheckTokens(line);
        commands.push_back(Parser::ParseCommand(lineTokens));    
    }
    Evaluator::RunProgram(commands);
    commands.clear();
    inputFile.close();
    return 0;
};