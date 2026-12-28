#include "parser.hpp"

bool Parser::IsOverflow(std::string sNum)
{
    size_t num = 0, digit = 0;
    for (size_t i = 0; i < sNum.size(); i++)
    {
        digit = CHAR_NUM_MAP.at(sNum[i]);
        if (num > MAX_INT / 10 || (num == MAX_INT / 10 && digit > MAX_INT % 10))
        {
            return true;
        }
        num = num * 10 + digit;
    }
    return false;
};

Command Parser::ParseCommand(CommandTokens& lineTokens)
{
    if (lineTokens.size() < 1)
    {
        EmptyLine emptyline;
        return (Command)emptyline;
    }

    for (size_t i = 0; i < lineTokens.size(); i++)
        if (lineTokens[i].first == TokenType::Error)
        {
            CommandError commandError;
            commandError.errorPos = std::stoi(lineTokens[i].second);
            commandError.errorMessage = BAD_TOKEN_ERR;
            return commandError;
        }

    if (lineTokens.size() >= MIN_ASGN_SIZE)
        if (lineTokens[0].first == TokenType::Variable && lineTokens[1].first == TokenType::Assign)
        {
            CommandTokens expTokens(lineTokens.begin() + MIN_ASGN_SIZE - 1, lineTokens.end());
            Assignment assignment;
            assignment.assignedTo = lineTokens[0].second;
            try
            {
                assignment.assignment = ParseExpression(expTokens);
                return assignment;
            }
            catch (std::runtime_error& e)
            {
                CommandError commandError;
                commandError.errorPos = MIN_ASGN_SIZE;
                commandError.errorMessage = BAD_ASGN_ERR;
                return commandError;
            }
            }
    
    try
    {
    return ParseExpression(lineTokens);
    }
    catch (std::runtime_error& e)
    {
        CommandError commandError;
        commandError.errorPos = 0;
        commandError.errorMessage = BAD_EXPR_ERR;
        return commandError;
    }
};

Exp Parser::ParseExpression(const CommandTokens& tokens)
{
    size_t pos = 0;
    Exp result = ParseAddSub(tokens, pos);

    if (pos < tokens.size())
    {
        throw std::runtime_error(UNEXP_TKN_ERR + std::to_string(pos));
    }

    return result;
}

Exp Parser::ParseAddSub(const CommandTokens& tokens, size_t& pos)
{
    Exp left = ParseMulDiv(tokens, pos);

    while (pos < tokens.size() &&
           tokens[pos].first == TokenType::Operator &&
           (tokens[pos].second == std::to_string(ADD_CHAR) || tokens[pos].second == std::to_string(SUB_CHAR)))
    {
        std::string op = tokens[pos].second;
        pos++;

        Exp right = ParseMulDiv(tokens, pos);

        std::shared_ptr<Expression> node = std::make_shared<Expression>();
        node->expressions = { std::move(left), std::move(right) };
        node->theOperator = std::move(op);
        left = node;
    }

    return left;
}

Exp Parser::ParseMulDiv(const CommandTokens& tokens, size_t& pos)
{
    Exp left = ParseUnary(tokens, pos);

    while (pos < tokens.size() &&
           tokens[pos].first == TokenType::Operator &&
           (tokens[pos].second == std::to_string(MUL_CHAR) || tokens[pos].second == std::to_string(DIV_CHAR)))
    {
        std::string op = tokens[pos].second;
        pos++;

        Exp right = ParseUnary(tokens, pos);

        std::shared_ptr<Expression> node = std::make_shared<Expression>();
        node->expressions = { std::move(left), std::move(right) };
        node->theOperator = std::move(op);
        left = node;
    }

    return left;
}

Exp Parser::ParseUnary(const CommandTokens& tokens, size_t& pos)
{
    if (pos < tokens.size() &&
        tokens[pos].first == TokenType::Operator &&
        (tokens[pos].second == std::to_string(ADD_CHAR) || tokens[pos].second == std::to_string(SUB_CHAR)))
    {
        std::string op = tokens[pos].second;
        pos++;

        Exp operand = ParseUnary(tokens, pos);

        std::shared_ptr<UnExpression> node = std::make_shared<UnExpression>();
        node->expression = std::move(operand);
        node->theOperator = std::move(op);
        return node;
    }

    return ParseParen(tokens, pos);
}


Exp Parser::ParseParen(const CommandTokens& tokens, size_t& pos)
{
    if (pos >= tokens.size())
    {
        throw std::runtime_error(UNEXP_EXPR_END_ERR);
    }

    const TokenType& type = tokens[pos].first;
    const std::string& value = tokens[pos].second;

    if (type == TokenType::Number)
    {
        pos++;
        if (IsOverflow(value)) throw std::runtime_error(INT_OVERFLOW_ERR);
        
        return std::stoi(value);
    }

    if (type == TokenType::Variable)
    {
        pos++;
        return value;
    }

    if (type == TokenType::LParen)
    {
        pos++;
        Exp inner = ParseAddSub(tokens, pos);

        if (pos >= tokens.size() || tokens[pos].first != TokenType::RParen)
        {
            throw std::runtime_error(LOST_PAR_ERR + std::to_string(pos));
        }

        pos++;
        return inner;
    }

    throw std::runtime_error(UNEXP_TKN_ERR + std::to_string(pos));
}