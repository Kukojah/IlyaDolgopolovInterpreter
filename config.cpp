#include <iostream>
#include <initializer_list>
#include <string>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <set>
#include <variant>
#include <memory>
#include <algorithm>

enum class TokenType
{
    Variable,
    Number,
    Operator,
    Assign,
    LParen,
    RParen,
    Error,
};

const std::set<char> NUM_CHARS = {
    '0', '1', '2', '3', '4',
    '5', '6', '7', '8', '9'    
};

const std::set<char> ENG_CHARS = {
    'A','B','C','D','E','F','G','H','I','J','K','L','M',
    'N','O','P','Q','R','S','T','U','V','W','X','Y','Z',
    'a','b','c','d','e','f','g','h','i','j','k','l','m',
    'n','o','p','q','r','s','t','u','v','w','x','y','z'
};

const std::set<char> MATH_CHARS = {
    '+', '-', '/', '*', '=', '(', ')'
};

const std::set<char> INTER_CHARS = {
    ' ', '\n', '\r'
};

struct Expression;
struct UnExpression;

using Exp = std::variant<int, std::string, std::shared_ptr<Expression>, std::shared_ptr<UnExpression>>;

struct Expression {
    std::pair<Exp, Exp> expressions;
    std::string theOperator;
};

struct UnExpression
{
    Exp expression;
    std::string theOperator;
};

struct Assignment {
    std::string assignedTo;
    Exp assignment;
};

struct EmptyLine {};

struct CommandError {
    std::string errorMessage;
    size_t errorPos;
};

using Command = std::variant<Exp, Assignment, EmptyLine, CommandError>;

using CommandTokens = std::vector<std::pair<TokenType, std::string>>;

/*
struct Expression;
struct UnExpression;

using Exp = std::variant<int, std::string, std::shared_ptr<Expression>, std::shared_ptr<UnExpression>>;

struct Expression {
    std::pair<Exp, Exp> expressions;
    char theOperator;
};

struct UnExpression
{
    Exp expression;
    char theOperator;
};

struct Assignment {
    std::string assignedTo;
    Exp assignment;
};

using Command = std::variant<Expression, Assignment>;

using CommandTokens = std::vector<std::pair<TokenType, std::string>>;
*/