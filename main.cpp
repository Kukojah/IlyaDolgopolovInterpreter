#include "application.hpp"

int main (int argc, char* argv[])
{
    return (argc > 1) ? Application::run(argv[1]) : 1;
    
}