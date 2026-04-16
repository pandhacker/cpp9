#include "PmergeMe.hpp"
#include <iostream>
#include <sstream>
#include <cstring> 
#include <cmath>

Pmerge::Pmerge(): _pairLength(1){
}

Pmerge::Pmerge(const Pmerge& copy): _pairLength(copy._pairLength), _vector(copy._vector), _deque(copy._deque){
}

Pmerge::~Pmerge(){
}

Pmerge& Pmerge::operator=(const Pmerge& copy){
    if (this != &copy){
        _pairLength = copy._pairLength;
        _vector = copy._vector;
        _deque = copy._deque;
    }
    return (*this);
}

int Pmerge::vectLength(){
    return (_vector.size());
}

int Pmerge::deqLength(){
    return (_deque.size());
}

int Pmerge::fillVector(char **argv){
    std::stringstream ss;

    for (int i = 1; argv[i]; i++){
        int value;
        char extra;
        ss.str(argv[i]);

        if (!(ss >> value) || ss >> extra){
            std::cout << "Error: Invalid input detected." << std::endl;
            return (1);
        }

        if (value < 0){
            std::cout << "Error: Negative number detected." << std::endl;
            return (1);
        }
        _vector.push_back(value);
        ss.clear();
    }

    if (_vector.size() == 2 && _vector[0] > _vector[1])
        std::swap(_vector[0], _vector[1]);

    return (0);
}

int Pmerge::fillDeque(char **argv){
    std::stringstream ss;

    for (int i = 1; argv[i]; i++){
        int value;
        char extra;
        ss.str(argv[i]);

        if (!(ss >> value) || ss >> extra){
            std::cout << "Error: Invalid input detected." << std::endl;
            return (1);
        }

        if (value < 0){
            std::cout << "Error: Negative number detected." << std::endl;
            return (1);
        }
        _deque.push_back(value);
        ss.clear();
    }

    if (_deque.size() == 2 && _deque[0] > _deque[1])
        std::swap(_deque[0], _deque[1]);
    return (0);
}

void Pmerge::sortPairsVector(){
    if (_pairLength * 2 >= _vector.size()){
        _pairLength /= 2;
        return;
    }
    for(long unsigned int tmp = _pairLength + _pairLength - 1; tmp < _vector.size(); tmp += 2 * _pairLength)
        if (_vector[tmp - _pairLength] > _vector[tmp])
            std::swap_ranges(_vector.begin() + tmp - _pairLength - (_pairLength - 1), _vector.begin() + tmp - _pairLength + 1, _vector.begin() + tmp - _pairLength + 1);
    _pairLength *= 2;
    this->sortPairsVector();
}

void Pmerge::sortPairsDeque(){
    if (_pairLength * 2 >= _deque.size()){
        _pairLength /= 2;
        return;
    }

    for(long unsigned int tmp = _pairLength + _pairLength - 1; tmp < _deque.size(); tmp += 2 * _pairLength)
        if (_deque[tmp - _pairLength] > _deque[tmp])
            std::swap_ranges(_deque.begin() + tmp - _pairLength - (_pairLength - 1), _deque.begin() + tmp - _pairLength + 1, _deque.begin() + tmp - _pairLength + 1);
    _pairLength *= 2;
    this->sortPairsDeque();
}

static inline int jacobsthal(int n) {
    return ((2 << n) + (n % 2 == 0 ? 1 : -1)) / 3;
}

template <typename T>
static int binaryInsert(T& sorted, int value, int maxBlock, int _plength){
    int left = 0;
    int right = (maxBlock - 1) * _plength;
    int mid = left + (right - left) / 2;
    while (left <= right){
        mid = left + (right - left) / 2;
        mid = mid - (mid % _plength);
        if (sorted[mid + _plength - 1] == value)
            return (mid);
        else if (sorted[mid + _plength - 1] < value)
            left = mid + _plength;
        else
            right = mid - _plength;
    }
    return (left);
}

void Pmerge::sortVector(){
    int nbBlocks = _vector.size() / _pairLength;
    int jacobsNumber = 1;
    int lastJacob = 0;
    int jacobsresult = 1;
    std::vector<int> sorted;

    sorted.reserve(_vector.size());

    for (int i = nbBlocks - 1 - (nbBlocks % 2); i > 0; i-=2){
        sorted.insert(sorted.begin(), _vector.begin() + i * _pairLength, _vector.begin() + i * _pairLength + _pairLength);
    }

    sorted.insert(sorted.begin(), _vector.begin(), _vector.begin() + _pairLength);

    if (nbBlocks > 2){
        while(1){
            lastJacob = jacobsresult;
            jacobsNumber++;
            jacobsresult = std::min(jacobsthal(jacobsNumber), (nbBlocks + 1) / 2);
            if (lastJacob >= (nbBlocks + 1) / 2)
                break;
            for (int j = jacobsresult; j > lastJacob; j--){
                int res = binaryInsert(sorted, _vector[(j - 1) * 2 * _pairLength + _pairLength - 1], std::min((2 << (jacobsNumber - 1)) - 1, (int)(sorted.size() / _pairLength)), _pairLength);
                sorted.insert(sorted.begin() + res, _vector.begin() + (j - 1) * 2 * _pairLength, _vector.begin() + (j - 1) * 2 * _pairLength + _pairLength);
            }
        }
    }


    for (long unsigned int i = nbBlocks * _pairLength; i < _vector.size(); i++){
        sorted.push_back(_vector[i]);
    }

    _vector = sorted;
    if (_pairLength <= 1)
        return;
    _pairLength /= 2;
    Pmerge::sortVector();
}

void Pmerge::sortDeque(){
   int nbBlocks = _vector.size() / _pairLength;
    int jacobsNumber = 1;
    int lastJacob = 0;
    int jacobsresult = 1;
    std::deque<int> sorted;

    for (int i = nbBlocks - 1 - (nbBlocks % 2); i > 0; i-=2){
        sorted.insert(sorted.begin(), _deque.begin() + i * _pairLength, _deque.begin() + i * _pairLength + _pairLength);
    }

    sorted.insert(sorted.begin(), _deque.begin(), _deque.begin() + _pairLength);

    if (nbBlocks > 2){
        while(1){
            lastJacob = jacobsresult;
            jacobsNumber++;
            jacobsresult = std::min(jacobsthal(jacobsNumber), (nbBlocks + 1) / 2);
            if (lastJacob >= (nbBlocks + 1) / 2)
                break;
            for (int j = jacobsresult; j > lastJacob; j--){
                int res = binaryInsert(sorted, _deque[(j - 1) * 2 * _pairLength + _pairLength - 1], std::min((2 << (jacobsNumber - 1)) - 1, (int)(sorted.size() / _pairLength)), _pairLength);
                sorted.insert(sorted.begin() + res, _deque.begin() + (j - 1) * 2 * _pairLength, _deque.begin() + (j - 1) * 2 * _pairLength + _pairLength);
            }
        }
    }


    for (long unsigned int i = nbBlocks * _pairLength; i < _deque.size(); i++){
        sorted.push_back(_deque[i]);
    }

    _deque = sorted;
    if (_pairLength <= 1)
        return;
    _pairLength /= 2;
    Pmerge::sortDeque();
}

void Pmerge::printVector(){
    for (size_t i = 0; i < _vector.size(); i++){
        std::cout << _vector[i] << " ";
    }
    std::cout << std::endl;
}

void Pmerge::printDeque(){
    for (size_t i = 0; i < _deque.size(); i++){
        std::cout << _deque[i] << " ";
    }
    std::cout << std::endl;
}

int Pmerge::diff(){
    if (_vector.size() != _deque.size())
        return (1);
    for (size_t i = 0; i < _vector.size(); i++){
        if (_vector[i] != _deque[i])
            return (1);
    }
    return (0);
}