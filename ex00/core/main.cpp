#include <iostream>
#include <fstream>
#include "BitcoinExchange.hpp"
#include <map>

int main(int argc, char **argv){
    if (argc != 2){
        std::cout << "Proper usage: ./btc <input.txt>" << std::endl;
        return (0);
    }

    std::ifstream data("data.csv");
    if (!data){
        std::cout << "Error opening the data file." << std::endl;
        return (1);
    }

    Btc calculator;

    if (calculator.parse(data)){
        std::cout << "Error parsing data file." << std::endl;
        return (1);
    }

    std::ifstream input(argv[1]);
    if (!input){
        std::cout << "Error opening the input file." << std::endl;
        return (1);
    }

    std::string buffer;

    if (!std::getline(input, buffer) || buffer != "date | value"){
        std::cout << "Invalid input file." << std::endl;
        return (1);
    }

    while (std::getline(input, buffer))
        calculator.calculBuffer(buffer);
        
    // std::map<int ,float> map = calculator.getmap();

    // for (std::map<int, float>::iterator it = map.begin(); it != map.end(); ++it)
    //     std::cout << it->first << " => " << it->second << std::endl;

    return (0);
}