#include "evaluator.hpp"

class Application {
    public:
        Application() = delete;
        ~Application() = default;
        static int run(std::string filePath);
    private:
        inline static std::vector<Command> commands;
};
