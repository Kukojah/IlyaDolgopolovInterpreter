#include "lexer.hpp"

class Parser
{
    public:
        Parser() = delete;
        ~Parser() = default;
        static Command ParseCommand(CommandTokens& lineTokens);
        static Exp ParseExpression(const CommandTokens& tokens);
    private:
        static Exp ParseAddSub(const CommandTokens& tokens, size_t& pos);
        static Exp ParseMulDiv(const CommandTokens& tokens, size_t& pos);
        static Exp ParseUnary(const CommandTokens& tokens, size_t& pos);
        static Exp ParseParen(const CommandTokens& tokens, size_t& pos);
        static bool IsOverflow(std::string sNum);
    };
