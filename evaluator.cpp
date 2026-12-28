#include "evaluator.hpp"
#include <iostream>
#include <variant>

void Evaluator::RunProgram(const std::vector<Command>& commands)
{
    vars.clear();

    for (size_t i = 0; i < commands.size(); i++)
    {
        try
        {
            std::visit([](const auto& cmd) { Execute(cmd); }, commands[i]);
        }
        catch (const std::runtime_error& e)
        {
            std::cerr << "Error at line " << (i + 1) << ": " << e.what() << '\n';
            return;
        }
    }
}

// --- Выполнение команд ---

void Evaluator::Execute(const EmptyLine&)
{
}

void Evaluator::Execute(const CommandError& err)
{
    throw std::runtime_error(
        "syntax error (pos " + std::to_string(err.errorPos) + "): " + err.errorMessage
    );
}

void Evaluator::Execute(const Assignment& assign)
{
    vars[assign.assignedTo] = EvalExp(assign.assignment);
}

void Evaluator::Execute(const Exp& exp)
{
    std::cout << EvalExp(exp) << '\n';
}

// --- Вычисление выражений ---

int Evaluator::EvalExp(const Exp& exp)
{
    return std::visit([](const auto& node) -> int { return EvalNode(node); }, exp);
}

int Evaluator::EvalNode(int value)
{
    return value;
}

int Evaluator::EvalNode(const std::string& varName)
{
    auto it = vars.find(varName);
    if (it == vars.end())
    {
        throw std::runtime_error("use of undeclared variable '" + varName + "'");
    }
    return it->second;
}

int Evaluator::EvalNode(const std::shared_ptr<UnExpression>& unExpr)
{
    if (!unExpr)
    {
        throw std::runtime_error("null unary expression node");
    }

    int val = EvalExp(unExpr->expression);

    if (unExpr->theOperator == "+")
    {
        return val;
    }
    if (unExpr->theOperator == "-")
    {
        return -val;
    }

    throw std::runtime_error("unknown unary operator '" + unExpr->theOperator + "'");
}

int Evaluator::EvalNode(const std::shared_ptr<Expression>& binExpr)
{
    if (!binExpr)
    {
        throw std::runtime_error("null binary expression node");
    }

    int left = EvalExp(binExpr->expressions.first);
    int right = EvalExp(binExpr->expressions.second);

    if (binExpr->theOperator == "+")
    {
        return left + right;
    }
    if (binExpr->theOperator == "-")
    {
        return left - right;
    }
    if (binExpr->theOperator == "*")
    {
        return left * right;
    }
    if (binExpr->theOperator == "/")
    {
        if (right == 0)
        {
            throw std::runtime_error("division by zero");
        }
        return left / right;
    }

    throw std::runtime_error("unknown binary operator '" + binExpr->theOperator + "'");
}
