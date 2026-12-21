#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <set>

enum class TokenType
{
    Variable,
    Number,
    Operator,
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
    '+', '-', '/', '*', '='
};

const std::set<char> INTER_CHARS = {
    ' ', '\n', '\r'
};
