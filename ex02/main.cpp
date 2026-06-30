#include "PmergeMe.hpp"

int main(int argc, char **argv)
{
    if (argc > 1)
    {
        PmergeMe sorter;

        try
        {
            sorter.run(argc, argv);
        }
        catch (const std::exception &e)
        {
            std::cerr << C_RED << e.what() << C_RESET << std::endl;
        }
        return (0);
    }

    std::cout << C_CYAN
              << "========================================\n"
              << "      DEFAULT TEST SUITE - PmergeMe\n"
              << "========================================"
              << C_RESET << std::endl;

    const char *tests[][12] =
    {
        {"./PmergeMe", "3", "5", "9", "7", "4", NULL},
        {"./PmergeMe", "5", "4", "3", "2", "1", NULL},
        {"./PmergeMe", "1", "2", "3", "4", "5", NULL},
        {"./PmergeMe", "42", NULL},
        {"./PmergeMe", "8", "2", "7", "5", "1", NULL},
        {"./PmergeMe", "12", "8", "4", "15", "7", "9", "1", "2", NULL}
    };

    const int testCount = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < testCount; i++)
    {
        std::cout << C_YELLOW
                  << "\n============= TEST "
                  << i + 1
                  << " ============="
                  << C_RESET << std::endl;

        int fakeArgc = 0;
        while (tests[i][fakeArgc])
            fakeArgc++;

        char **fakeArgv = const_cast<char **>(tests[i]);

        try
        {
            PmergeMe sorter;
            sorter.run(fakeArgc, fakeArgv);
        }
        catch (const std::exception &e)
        {
            std::cerr << C_RED << e.what() << C_RESET << std::endl;
        }
    }

    return (0);
}
