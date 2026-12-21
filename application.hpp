#include "lexer.hpp"

class Application {
    public:
        Application() = delete;
        ~Application() = default;
        static int run(std::string filePath);
};
