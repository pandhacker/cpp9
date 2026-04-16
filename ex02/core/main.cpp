#include <iostream>
#include <fstream>
#include "Pmerge.hpp"

//./Pmerge 11 2 17 0 16 8 6 15 10 3 21 1 18 9 14 19 12 5 4 20 13 7

// for i in $(seq 1 100); do     n=$((RANDOM % 10000 + 1));     max=$((RANDOM % 1000000 + n));     shuf -i 1-$max -n $n | tr '\n' ' ' > input.txt && ./Pmerge $(cat input.txt) > a.out && cat a.out | tr ' ' '\n' | sort -n -c && echo "OK n=$n max=$max"; done

int main(int argc, char **argv){
    if (argc < 2){
        std::cout << "Proper usage: ./Pmerge <numbers>" << std::endl;
        return (0);
    }

    Pmerge tri;

    if (tri.fillVector(argv))
        return (1);

    if (tri.vectLength() > 2){
        tri.sortPairsVector();
        tri.sortVector();
    }

    tri.printVector();

    if (tri.fillDeque(argv))
        return (1);

    if (tri.deqLength() > 2){
        tri.sortPairsDeque();
        tri.sortDeque();
    }

    tri.printDeque();

    return (0);
}