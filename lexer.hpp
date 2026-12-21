#include "config.cpp"

class Lexer
{
    public:
        Lexer() = delete;
        ~Lexer() = default;
        static std::vector<std::pair<TokenType, std::string>> CheckTokens(std::string line);
};
