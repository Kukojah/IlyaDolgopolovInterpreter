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
#include <limits>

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

const std::map<char, size_t> CHAR_NUM_MAP = {
    { '0', 0 },
    { '1', 1 },
    { '2', 2 },
    { '3', 3 },
    { '4', 4 },
    { '5', 5 },
    { '6', 6 },
    { '7', 7 },
    { '8', 8 },
    { '9', 9 }    
};

const std::set<char> ENG_CHARS = {
    'A','B','C','D','E','F','G','H','I','J','K','L','M',
    'N','O','P','Q','R','S','T','U','V','W','X','Y','Z',
    'a','b','c','d','e','f','g','h','i','j','k','l','m',
    'n','o','p','q','r','s','t','u','v','w','x','y','z'
};

const char ADD_CHAR = '+';
const char SUB_CHAR = '-';
const char MUL_CHAR = '*';
const char DIV_CHAR = '/';
const char EQ_CHAR = '=';
const char L_PAR_CHAR = '(';
const char R_PAR_CHAR = ')';
const char N_LINE_CHAR = '\n';
const char COLON_CHAR = ':';
const char SEMICOLON_CHAR = ';';

const std::set<char> MATH_CHARS = {
    ADD_CHAR, SUB_CHAR, MUL_CHAR, DIV_CHAR, EQ_CHAR, L_PAR_CHAR, R_PAR_CHAR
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

const std::string EMPTY = "";

const std::string BAD_TOKEN_ERR = "lexical issue in the line";
const std::string BAD_ASGN_ERR = "expression in assignation written incorrectly";
const std::string BAD_EXPR_ERR = "expression written incorrectly";
const std::string UNEXP_TKN_ERR = "Unexpected token at index ";
const std::string UNEXP_EXPR_END_ERR = "Unexpected end of expression";
const std::string LOST_PAR_ERR = "Expected ')' at index ";
const std::string LINE_ERR = "Error at line ";
const std::string SYNTAX_ERR = "syntax error in pos ";
const std::string MISS_VAR_ERR = "use of undeclared variable: ";
const std::string NULL_UN_EXPR_ERR = "null unary expression node";
const std::string UNKNW_UN_OPR_ERR = "unknown unary operator: ";
const std::string NULL_BIN_EXPR_ERR = "null binary expression node";
const std::string DIV_BY_ZERO_ERR = "division by zero";
const std::string UNKNW_BIN_EXPR_ERR = "unknown binary operator: ";
const std::string INT_OVERFLOW_ERR = "One of the numbers exceeds maximum int size";

const size_t NULL_FILE_CODE = 2;
const size_t MIN_ASGN_SIZE = 3;
const size_t MAX_INT = std::numeric_limits<int>::max();
