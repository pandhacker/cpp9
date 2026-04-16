#ifndef PMERGME_HPP

# define PMERGME_HPP

# include <vector>
# include <deque>
# include <fstream>

class Pmerge{
    private:
        long unsigned int _pairLength;
        std::vector<int>  _vector;
        std::deque<int>   _deque;

    public:
        Pmerge();
        Pmerge(const Pmerge& copy);
        ~Pmerge();
        Pmerge& operator=(const Pmerge& copy);

        int    fillVector(char **argv);
        int    fillDeque(char **argv);

        void   sortPairsVector();
        void   sortPairsDeque();

        void   sortVector();
        void   sortDeque();

        void   printVector();
        void   printDeque();

        int     vectLength();
        int     deqLength();

        int     diff();
};

#endif