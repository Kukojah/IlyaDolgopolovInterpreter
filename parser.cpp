#include "parser.hpp"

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
            commandError.errorMessage = "lexical issue in the line";
            return commandError;
        }

    if (lineTokens.size() >= 3)
        if (lineTokens[0].first == TokenType::Variable && lineTokens[1].first == TokenType::Assign)
        {
            CommandTokens expTokens(lineTokens.begin() + 2, lineTokens.end());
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
                commandError.errorPos = 3;
                commandError.errorMessage = "expression in assignation written incorrectly";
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
        commandError.errorMessage = "expression written incorrectly";
        return commandError;
    }
};

Exp Parser::ParseExpression(const CommandTokens& tokens)
{
    size_t pos = 0;
    Exp result = ParseAddSub(tokens, pos);

    if (pos < tokens.size())
    {
        throw std::runtime_error("Unexpected token at index " + std::to_string(pos));
    }

    return result;
}

Exp Parser::ParseAddSub(const CommandTokens& tokens, size_t& pos)
{
    Exp left = ParseMulDiv(tokens, pos);

    while (pos < tokens.size() &&
           tokens[pos].first == TokenType::Operator &&
           (tokens[pos].second == "+" || tokens[pos].second == "-"))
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
           (tokens[pos].second == "*" || tokens[pos].second == "/"))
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
        (tokens[pos].second == "+" || tokens[pos].second == "-"))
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
        throw std::runtime_error("Unexpected end of expression");
    }

    const auto& [type, value] = tokens[pos];

    if (type == TokenType::Number)
    {
        pos++;
        return std::stoi(value);
    }

    if (type == TokenType::Variable)
    {
        pos++;
        return value;
    }

    if (type == TokenType::LParen)
    {
        pos++; // пропускаем '('
        Exp inner = ParseAddSub(tokens, pos);

        if (pos >= tokens.size() || tokens[pos].first != TokenType::RParen)
        {
            throw std::runtime_error("Expected ')' at index " + std::to_string(pos));
        }

        pos++; // пропускаем ')'
        return inner;
    }

    throw std::runtime_error("Unexpected token '" + value + "' at index " + std::to_string(pos));
}