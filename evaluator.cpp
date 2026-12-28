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
            std::visit([]<typename T>(const T& cmd) { Execute(cmd); }, commands[i]);
        }
        catch (const std::runtime_error& e)
        {
            std::cerr << LINE_ERR << (i + 1) << COLON_CHAR << e.what() << N_LINE_CHAR;
            return;
        }
    }
}

void Evaluator::Execute(const EmptyLine&)
{
}

void Evaluator::Execute(const CommandError& err)
{
    throw std::runtime_error(
        SYNTAX_ERR + std::to_string(err.errorPos) + R_PAR_CHAR + COLON_CHAR + err.errorMessage
    );
}

void Evaluator::Execute(const Assignment& assign)
{
    vars[assign.assignedTo] = EvalExp(assign.assignment);
}

void Evaluator::Execute(const Exp& exp)
{
    std::cout << EvalExp(exp) << N_LINE_CHAR;
}

int Evaluator::EvalExp(const Exp& exp)
{
    return std::visit([]<typename T>(const T& node) -> int { return EvalNode(node); }, exp);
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
        throw std::runtime_error(MISS_VAR_ERR + varName);
    }
    return it->second;
}

int Evaluator::EvalNode(const std::shared_ptr<UnExpression>& unExpr)
{
    if (!unExpr)
    {
        throw std::runtime_error(NULL_UN_EXPR_ERR);
    }

    int val = EvalExp(unExpr->expression);

    if (unExpr->theOperator == std::to_string(ADD_CHAR))
    {
        return val;
    }
    if (unExpr->theOperator == std::to_string(SUB_CHAR))
    {
        return -val;
    }

    throw std::runtime_error(UNKNW_UN_OPR_ERR + unExpr->theOperator);
}

int Evaluator::EvalNode(const std::shared_ptr<Expression>& binExpr)
{
    if (!binExpr)
    {
        throw std::runtime_error(NULL_BIN_EXPR_ERR);
    }

    int left = EvalExp(binExpr->expressions.first);
    int right = EvalExp(binExpr->expressions.second);

    if (binExpr->theOperator == std::to_string(ADD_CHAR))
    {
        return left + right;
    }
    if (binExpr->theOperator == std::to_string(SUB_CHAR))
    {
        return left - right;
    }
    if (binExpr->theOperator == std::to_string(MUL_CHAR))
    {
        return left * right;
    }
    if (binExpr->theOperator == std::to_string(DIV_CHAR))
    {
        if (right == 0)
        {
            throw std::runtime_error(DIV_BY_ZERO_ERR);
        }
        return left / right;
    }

    throw std::runtime_error(UNKNW_BIN_EXPR_ERR + binExpr->theOperator);
}
