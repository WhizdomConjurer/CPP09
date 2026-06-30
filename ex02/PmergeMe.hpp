#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <algorithm>   // std::find, std::inplace_merge, std::lower_bound
# include <climits>     // INT_MAX
# include <ctime>       // clock_t, clock, CLOCKS_PER_SEC
# include <cstdlib>     // std::strtol
# include <deque>       // std::deque
# include <exception>   // std::exception
# include <iomanip>     // std::fixed, std::setprecision
# include <iostream>    // std::cout, std::cerr
# include <list>        // std::list
# include <sstream>     // std::ostringstream
# include <stdexcept>   // std::runtime_error
# include <string>      // std::string
# include <utility>     // std::pair

/*
    Small ANSI color helper macros.
    They only affect terminal output and are safe for C++98.
*/
# define C_RESET   "\033[0m"
# define C_BOLD    "\033[1m"
# define C_RED     "\033[31m"
# define C_GREEN   "\033[32m"
# define C_YELLOW  "\033[33m"
# define C_BLUE    "\033[34m"
# define C_MAGENTA "\033[35m"
# define C_CYAN    "\033[36m"


/*
    PmergeMe
    --------
    This class owns the full program flow:
    - parse and validate the command-line arguments
    - print the input sequence once
    - sort the same input with std::list
    - sort the same input with std::deque
    - print the sorted sequence once
    - print the processing time for both containers

    The actual sorting idea is Ford-Johnson / merge-insert sort:
    1. Build pairs from the input numbers.
    2. Sort each pair internally so pair.first <= pair.second.
    3. Sort the pairs by their larger value, pair.second.
    4. Build a main chain from the larger values.
    5. Insert the smaller values into the correct position by binary insertion.
    6. Insert a possible leftover value if the input count was odd.
*/
class PmergeMe
{
public:
    PmergeMe();
    PmergeMe(const PmergeMe& other);
    PmergeMe& operator=(const PmergeMe& other);
    ~PmergeMe();

    void run(int argc, char **argv);

private:
    std::deque<int> _input;
    std::list<int>  _sortedList;
    std::deque<int> _sortedDeque;
    double          _listTimeUs;
    double          _dequeTimeUs;

    void parseInput(int argc, char **argv);
    int  parsePositiveInt(const std::string& value) const;

    void printBefore() const;
    void printAfter() const;
    void printTime(const std::string& containerName, double timeUs) const;

    void sortWithList();
    void sortWithDeque();

    static bool comparePairByBigValue(const std::pair<int, int>& a,
                                      const std::pair<int, int>& b);

    static void createPairsList(const std::deque<int>& input,
                                std::list< std::pair<int, int> >& pairs,
                                bool& hasOddValue,
                                int& oddValue);
    static void normalizePairsList(std::list< std::pair<int, int> >& pairs);
    static void mergeSortPairsList(std::list< std::pair<int, int> >::iterator start,
                                   std::list< std::pair<int, int> >::iterator end,
                                   std::size_t size);
    static void buildMainChainList(const std::list< std::pair<int, int> >& pairs,
                                   std::list<int>& mainChain);
    static void insertValueList(std::list<int>& mainChain,
                                std::list<int>::iterator end,
                                int value);
    static void insertPendingList(const std::list< std::pair<int, int> >& pairs,
                                  std::list<int>& mainChain,
                                  bool hasOddValue,
                                  int oddValue);

    static void createPairsDeque(const std::deque<int>& input,
                                 std::deque< std::pair<int, int> >& pairs,
                                 bool& hasOddValue,
                                 int& oddValue);
    static void normalizePairsDeque(std::deque< std::pair<int, int> >& pairs);
    static void mergeSortPairsDeque(std::deque< std::pair<int, int> >::iterator start,
                                    std::deque< std::pair<int, int> >::iterator end,
                                    std::size_t size);
    static void buildMainChainDeque(const std::deque< std::pair<int, int> >& pairs,
                                    std::deque<int>& mainChain);
    static void insertValueDeque(std::deque<int>& mainChain,
                                 std::deque<int>::iterator end,
                                 int value);
    static void insertPendingDeque(const std::deque< std::pair<int, int> >& pairs,
                                   std::deque<int>& mainChain,
                                   bool hasOddValue,
                                   int oddValue);
};

#endif
