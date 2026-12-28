#include "lexer.hpp"

CommandTokens Lexer::CheckTokens(std::string line)
{
    CommandTokens lineTokens;
    std::string token;
    size_t i = 0;

    while (i < line.size())
    {
        token = EMPTY;

        while (i < line.size() && INTER_CHARS.count(line[i]))
        {
            i++;
        }
        if (i < line.size())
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
                switch (line[i])
                {
                    case EQ_CHAR:
                        lineTokens.push_back({TokenType::Assign, token});
                        break;
                    case L_PAR_CHAR:
                        lineTokens.push_back({TokenType::LParen, token});
                        break;
                    case R_PAR_CHAR:
                        lineTokens.push_back({TokenType::RParen, token});
                        break;
                    default:
                        lineTokens.push_back({TokenType::Operator, token});
                        break;
                }
                i++;
            }
            else
            {
                lineTokens.push_back({ TokenType::Error, std::to_string(i)});
                i++;
            }
    }

    return lineTokens;
};
