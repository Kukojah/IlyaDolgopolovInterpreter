#include "application.hpp"

int Application::run(std::string filePath)
{
    std::string line;
    std::vector<std::pair<TokenType, std::string>> lineTokens;
    std::ifstream inputFile(filePath);

    if (!inputFile.is_open()) return 2;
    
    while (std::getline(inputFile, line, ';'))
    {
        lineTokens = Lexer::CheckTokens(line);
        for (std::pair<TokenType, std::string> token : lineTokens)
        {
            std::cout << "*" << token.second << "*";
            switch (token.first)
            {
                case TokenType::Operator:
                    std::cout << " - operator\n";
                    break;
                case TokenType::Number:
                    std::cout << " - number\n";
                    break;
                case TokenType::Variable:
                    std::cout << " - variable\n";
                    break;
                default:
                    std::cout << " - mistake\n";
                    break;
            }    
        }
    }

    inputFile.close();
    return 0;
};