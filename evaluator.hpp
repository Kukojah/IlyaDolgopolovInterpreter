#include "parser.hpp"

class Evaluator
{
public:
    Evaluator() = delete;
    ~Evaluator() = delete;

    static void RunProgram(const std::vector<Command>& commands);

private:
    static inline std::map<std::string, int> vars;

    static void Execute(const EmptyLine&);
    static void Execute(const CommandError& err);
    static void Execute(const Assignment& assign);
    static void Execute(const Exp& exp);
    
    static int EvalExp(const Exp& exp);
    static int EvalNode(int value);
    static int EvalNode(const std::string& varName);
    static int EvalNode(const std::shared_ptr<UnExpression>& unExpr);
    static int EvalNode(const std::shared_ptr<Expression>& binExpr);
};
