#include "lexer.hpp"

std::vector<std::pair<TokenType, std::string>> Lexer::CheckTokens(std::string line)
{
    std::vector<std::pair<TokenType, std::string>> lineTokens;
    std::string token;
    size_t i = 0;
    while (i < line.size())
    {
        token = "";

        while (i < line.size() && INTER_CHARS.count(line[i]))
        {
            i++;
        }
        if (!(i >= line.size()))
            if (ENG_CHARS.count(line[i]))
            {
                while (i < line.size() && (ENG_CHARS.count(line[i]) || NUM_CHARS.count(line[i])))
                {
                    token += line[i];
                    i++;
                }
                lineTokens.push_back({TokenType::Variable, token});
            }
            else if (NUM_CHARS.count(line[i]))
            {
                while (i < line.size() && NUM_CHARS.count(line[i]))
                {
                    token += line[i];
                    i++;
                }
                lineTokens.push_back({TokenType::Number, token});
            }
            else if (MATH_CHARS.count(line[i]))
            {
                token = line[i];
                i++;
                lineTokens.push_back({TokenType::Operator, token});
            }
            else
            {
                lineTokens.push_back({ TokenType::Error, std::to_string(i)});
                return lineTokens;
            }
    }

    return lineTokens;
}

/*
std::vector<std::pair<TokenType, std::string>> Lexer::CheckTokens(std::string line)
{

    std::vector<std::pair<TokenType, std::string>> lineTokens;
    std::string token;
    std::vector<bool> tokenTypes(3);
    // { isVariable, isNumber, isOperator }
    size_t i = 0;
    while (i < line.size())
    {    
        token = "";
        tokenTypes = {true, true, true};

        while (i < line.size())
        {

            if (MATH_CHARS.count(line[i]))
            {
                tokenTypes[0] = false;
               tokenTypes[1] = false;
            }
            if (ENG_CHARS.count(line[i]))
            {
                tokenTypes[1] = false;
                tokenTypes[2] = false;
            }
            if (NUM_CHARS.count(line[i])) tokenTypes[2] = false;
            
            if (line[i] == ' ')
            {
                i++;
                break;
            }

            else if (!NUM_CHARS.count(line[i]) && !MATH_CHARS.count(line[i]) && !ENG_CHARS.count(line[i]))
                return { { TokenType::error, "error" } };
            if (std::count(tokenTypes.begin(), tokenTypes.end(), true) != 0)
            {
                token += line[i];
                i++;
            }
            else break;
        }
        if (token.size() > 0)
        {
            if (NUM_CHARS.count(token[0])) tokenTypes[0] = false;

            if (tokenTypes[0] == true) lineTokens.push_back({TokenType::Variable, token});
            else if (tokenTypes[1] == true) lineTokens.push_back({TokenType::Number, token});
            else if (tokenTypes[2] == true) lineTokens.push_back({TokenType::Operator, token});
            else return { { TokenType::error, token } };
        }
    }
    return lineTokens; 
};
*/