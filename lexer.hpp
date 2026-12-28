#include "config.hpp"

class Lexer
{
    public:
        Lexer() = delete;
        ~Lexer() = default;
        static CommandTokens CheckTokens(std::string line);
};
