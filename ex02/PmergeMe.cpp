#include "PmergeMe.hpp"

/* ************************************************************************** */
/*                               Canonical form                                */
/* ************************************************************************** */

PmergeMe::PmergeMe()
    : _input(), _sortedList(), _sortedDeque(), _listTimeUs(0.0), _dequeTimeUs(0.0)
{
}

PmergeMe::PmergeMe(const PmergeMe& other)
    : _input(other._input),
      _sortedList(other._sortedList),
      _sortedDeque(other._sortedDeque),
      _listTimeUs(other._listTimeUs),
      _dequeTimeUs(other._dequeTimeUs)
{
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
    if (this != &other)
    {
        _input = other._input;
        _sortedList = other._sortedList;
        _sortedDeque = other._sortedDeque;
        _listTimeUs = other._listTimeUs;
        _dequeTimeUs = other._dequeTimeUs;
    }
    return (*this);
}

PmergeMe::~PmergeMe()
{
}

/* ************************************************************************** */
/*                              Public program flow                            */
/* ************************************************************************** */

void PmergeMe::run(int argc, char **argv)
{
    parseInput(argc, argv);

    printBefore();
    sortWithList();
    sortWithDeque();
    printAfter();
    printTime("std::list", _listTimeUs);
    printTime("std::deque", _dequeTimeUs);
}

/* ************************************************************************** */
/*                              Parsing / checking                             */
/* ************************************************************************** */

void PmergeMe::parseInput(int argc, char **argv)
{
    if (argc < 2)
        throw std::runtime_error("Error");

    for (int i = 1; i < argc; ++i)
        _input.push_back(parsePositiveInt(argv[i]));
}

int PmergeMe::parsePositiveInt(const std::string& value) const
{
    char* end = NULL;
    long  number;

    if (value.empty())
        throw std::runtime_error("Error");

    /*
        Manual character validation avoids accepting strings like "42abc".
        The subject asks for a positive integer sequence, so negative signs,
        plus signs and decimal points are rejected here.
    */
    for (std::size_t i = 0; i < value.size(); ++i)
    {
        if (value[i] < '0' || value[i] > '9')
            throw std::runtime_error("Error");
    }

    number = std::strtol(value.c_str(), &end, 10);
    if (*end != '\0' || number < 0 || number > INT_MAX)
        throw std::runtime_error("Error");

    return (static_cast<int>(number));
}

/* ************************************************************************** */
/*                                  Printing                                   */
/* ************************************************************************** */

void PmergeMe::printBefore() const
{
    std::cout << C_BOLD << C_CYAN << "Before: " << C_RESET;
    for (std::deque<int>::const_iterator it = _input.begin(); it != _input.end(); ++it)
        std::cout << *it << " ";
    std::cout << std::endl;
}

void PmergeMe::printAfter() const
{
    std::cout << C_BOLD << C_GREEN << "After:  " << C_RESET;
    for (std::deque<int>::const_iterator it = _sortedDeque.begin(); it != _sortedDeque.end(); ++it)
        std::cout << *it << " ";
    std::cout << std::endl;
}

void PmergeMe::printTime(const std::string& containerName, double timeUs) const
{
    std::cout << C_BOLD << C_YELLOW
              << "Time to process a range of " << _input.size()
              << " elements with " << containerName << " : "
              << C_RESET << std::fixed << std::setprecision(5)
              << timeUs << " us" << std::endl;
}

/* ************************************************************************** */
/*                            Shared helper logic                              */
/* ************************************************************************** */

bool PmergeMe::comparePairByBigValue(const std::pair<int, int>& a,
                                     const std::pair<int, int>& b)
{
    return (a.second < b.second);
}

/* ************************************************************************** */
/*                              std::list version                              */
/* ************************************************************************** */

void PmergeMe::sortWithList()
{
    clock_t start = clock();

    std::list< std::pair<int, int> > pairs;
    bool hasOddValue = false;
    int oddValue = 0;

    createPairsList(_input, pairs, hasOddValue, oddValue);
    normalizePairsList(pairs);
    mergeSortPairsList(pairs.begin(), pairs.end(), 0);
    buildMainChainList(pairs, _sortedList);
    insertPendingList(pairs, _sortedList, hasOddValue, oddValue);

    clock_t end = clock();
    _listTimeUs = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
}

void PmergeMe::createPairsList(const std::deque<int>& input,
                               std::list< std::pair<int, int> >& pairs,
                               bool& hasOddValue,
                               int& oddValue)
{
    for (std::size_t i = 0; i < input.size(); i += 2)
    {
        if (i + 1 < input.size())
            pairs.push_back(std::make_pair(input[i], input[i + 1]));
        else
        {
            hasOddValue = true;
            oddValue = input[i];
        }
    }
}

void PmergeMe::normalizePairsList(std::list< std::pair<int, int> >& pairs)
{
    for (std::list< std::pair<int, int> >::iterator it = pairs.begin(); it != pairs.end(); ++it)
    {
        if (it->first > it->second)
            std::swap(it->first, it->second);
    }
}

void PmergeMe::mergeSortPairsList(std::list< std::pair<int, int> >::iterator start,
                                  std::list< std::pair<int, int> >::iterator end,
                                  std::size_t size)
{
    if (size == 0 && start != end)
        size = std::distance(start, end);
    if (size <= 1)
        return;

    std::size_t leftSize = size / 2;
    std::size_t rightSize = size - leftSize;
    std::list< std::pair<int, int> >::iterator middle = start;

    std::advance(middle, leftSize);
    mergeSortPairsList(start, middle, leftSize);
    mergeSortPairsList(middle, end, rightSize);
    std::inplace_merge(start, middle, end, &PmergeMe::comparePairByBigValue);
}

void PmergeMe::buildMainChainList(const std::list< std::pair<int, int> >& pairs,
                                  std::list<int>& mainChain)
{
    for (std::list< std::pair<int, int> >::const_iterator it = pairs.begin(); it != pairs.end(); ++it)
        mainChain.push_back(it->second);

    /*
        The first smaller partner can be inserted at the front immediately,
        because it is guaranteed to be <= its paired larger value.
    */
    if (!pairs.empty())
        mainChain.push_front(pairs.begin()->first);
}

void PmergeMe::insertValueList(std::list<int>& mainChain,
                               std::list<int>::iterator end,
                               int value)
{
    std::list<int>::iterator pos = std::lower_bound(mainChain.begin(), end, value);
    mainChain.insert(pos, value);
}

void PmergeMe::insertPendingList(const std::list< std::pair<int, int> >& pairs,
                                 std::list<int>& mainChain,
                                 bool hasOddValue,
                                 int oddValue)
{
    const std::size_t jacobsthal[] = {
        1, 3, 5, 11, 21, 43, 85, 171, 341, 683,
        1365, 2731, 5461, 10923, 21845, 43691
    };
    std::size_t jacobIndex = 1;
    std::list< std::pair<int, int> >::const_iterator lastJacob = pairs.begin();

    /*
        Insert pend elements in Jacobsthal order.
        For each smaller value, we only search until its paired bigger value.
    */
    while (jacobIndex < sizeof(jacobsthal) / sizeof(jacobsthal[0])
           && jacobsthal[jacobIndex] <= pairs.size())
    {
        std::list< std::pair<int, int> >::const_iterator pairIt = pairs.begin();
        std::advance(pairIt, jacobsthal[jacobIndex] - 1);
        lastJacob = pairIt;

        std::size_t inserted = 0;
        while (jacobsthal[jacobIndex] - inserted > jacobsthal[jacobIndex - 1])
        {
            std::list<int>::iterator limit = std::find(mainChain.begin(), mainChain.end(), pairIt->second);
            insertValueList(mainChain, limit, pairIt->first);
            --pairIt;
            ++inserted;
        }
        ++jacobIndex;
    }

    if (!pairs.empty())
    {
        std::list< std::pair<int, int> >::const_iterator pairIt = pairs.end();
        --pairIt;
        while (pairIt != lastJacob)
        {
            std::list<int>::iterator limit = std::find(mainChain.begin(), mainChain.end(), pairIt->second);
            insertValueList(mainChain, limit, pairIt->first);
            --pairIt;
        }
    }

    if (hasOddValue)
        insertValueList(mainChain, mainChain.end(), oddValue);
}

/* ************************************************************************** */
/*                              std::deque version                             */
/* ************************************************************************** */

void PmergeMe::sortWithDeque()
{
    clock_t start = clock();

    std::deque< std::pair<int, int> > pairs;
    bool hasOddValue = false;
    int oddValue = 0;

    createPairsDeque(_input, pairs, hasOddValue, oddValue);
    normalizePairsDeque(pairs);
    mergeSortPairsDeque(pairs.begin(), pairs.end(), 0);
    buildMainChainDeque(pairs, _sortedDeque);
    insertPendingDeque(pairs, _sortedDeque, hasOddValue, oddValue);

    clock_t end = clock();
    _dequeTimeUs = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
}

void PmergeMe::createPairsDeque(const std::deque<int>& input,
                                std::deque< std::pair<int, int> >& pairs,
                                bool& hasOddValue,
                                int& oddValue)
{
    for (std::size_t i = 0; i < input.size(); i += 2)
    {
        if (i + 1 < input.size())
            pairs.push_back(std::make_pair(input[i], input[i + 1]));
        else
        {
            hasOddValue = true;
            oddValue = input[i];
        }
    }
}

void PmergeMe::normalizePairsDeque(std::deque< std::pair<int, int> >& pairs)
{
    for (std::deque< std::pair<int, int> >::iterator it = pairs.begin(); it != pairs.end(); ++it)
    {
        if (it->first > it->second)
            std::swap(it->first, it->second);
    }
}

void PmergeMe::mergeSortPairsDeque(std::deque< std::pair<int, int> >::iterator start,
                                   std::deque< std::pair<int, int> >::iterator end,
                                   std::size_t size)
{
    if (size == 0 && start != end)
        size = std::distance(start, end);
    if (size <= 1)
        return;

    std::size_t leftSize = size / 2;
    std::size_t rightSize = size - leftSize;
    std::deque< std::pair<int, int> >::iterator middle = start + leftSize;

    mergeSortPairsDeque(start, middle, leftSize);
    mergeSortPairsDeque(middle, end, rightSize);
    std::inplace_merge(start, middle, end, &PmergeMe::comparePairByBigValue);
}

void PmergeMe::buildMainChainDeque(const std::deque< std::pair<int, int> >& pairs,
                                   std::deque<int>& mainChain)
{
    for (std::deque< std::pair<int, int> >::const_iterator it = pairs.begin(); it != pairs.end(); ++it)
        mainChain.push_back(it->second);

    if (!pairs.empty())
        mainChain.push_front(pairs.begin()->first);
}

void PmergeMe::insertValueDeque(std::deque<int>& mainChain,
                                std::deque<int>::iterator end,
                                int value)
{
    std::deque<int>::iterator pos = std::lower_bound(mainChain.begin(), end, value);
    mainChain.insert(pos, value);
}

void PmergeMe::insertPendingDeque(const std::deque< std::pair<int, int> >& pairs,
                                  std::deque<int>& mainChain,
                                  bool hasOddValue,
                                  int oddValue)
{
    const std::size_t jacobsthal[] = {
        1, 3, 5, 11, 21, 43, 85, 171, 341, 683,
        1365, 2731, 5461, 10923, 21845, 43691
    };
    std::size_t jacobIndex = 1;
    std::size_t lastJacobIndex = 0;

    while (jacobIndex < sizeof(jacobsthal) / sizeof(jacobsthal[0])
           && jacobsthal[jacobIndex] <= pairs.size())
    {
        std::size_t pairIndex = jacobsthal[jacobIndex] - 1;
        lastJacobIndex = pairIndex;

        std::size_t inserted = 0;
        while (jacobsthal[jacobIndex] - inserted > jacobsthal[jacobIndex - 1])
        {
            std::deque<int>::iterator limit = std::find(mainChain.begin(), mainChain.end(), pairs[pairIndex].second);
            insertValueDeque(mainChain, limit, pairs[pairIndex].first);
            --pairIndex;
            ++inserted;
        }
        ++jacobIndex;
    }

    if (!pairs.empty())
    {
        std::size_t pairIndex = pairs.size() - 1;
        while (pairIndex != lastJacobIndex)
        {
            std::deque<int>::iterator limit = std::find(mainChain.begin(), mainChain.end(), pairs[pairIndex].second);
            insertValueDeque(mainChain, limit, pairs[pairIndex].first);
            --pairIndex;
        }
    }

    if (hasOddValue)
        insertValueDeque(mainChain, mainChain.end(), oddValue);
}
