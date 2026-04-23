#include <BitcoinExchange.hpp>
#include <iostream>
#include <sstream>
#include <ctime>
#include <cstring>

Btc::Btc(): _lowerbound(0){
}

Btc::Btc(const Btc& copy){
    if (this != &copy){
        _map = copy._map;
        _lowerbound = copy._lowerbound;
    }
}

Btc::~Btc(){
}

Btc& Btc::operator=(const Btc& copy){
    if (this != &copy){
        _map = copy._map;
        _lowerbound = copy._lowerbound;
    }
    return (*this);
}

long Btc::getTimestamp(int year, int month, int day){
    tm timestamp;
    std::memset(&timestamp, 0, sizeof(timestamp));

    timestamp.tm_year = year - 1900;
    if (timestamp.tm_year < 0 || timestamp.tm_year > 9999)
        return (-1);

    timestamp.tm_mon = month - 1;
    if (timestamp.tm_mon < 0 || timestamp.tm_mon > 11)
        return (-1);

    timestamp.tm_mday = day;
    if (day < 1 || day > 31)
        return (-1);

    long res = mktime(&timestamp);

    if (timestamp.tm_year == year - 1900 && timestamp.tm_mon == month - 1 && timestamp.tm_mday == day)
        return (res);

    return (-1);
}

std::map<int ,float> Btc::getmap(){
    return (_map);
}


int Btc::parse(std::ifstream& data){
    std::string buffer;

    if (!std::getline(data, buffer) || buffer != "date,exchange_rate"){
        return (-1);
    }

    while (std::getline(data, buffer)){
        std::istringstream ss(buffer);

        char c;
        int year, month, day;
        float value;

        ss >> year >> c;
        if (c != '-')
            return (1);

        ss >> month >> c;
        if (c != '-')
            return (1);

        ss >> day >> c;
        if (c != ',')
            return (1);

        ss >> value;

        if (ss.fail())
            return (1);

        if (ss >> c)
            return (1);

        long res = this->getTimestamp(year, month, day);

        if (res == -1 || value < 0 || value > static_cast<float>(2147483647))
            return (1);

        if (_lowerbound == 0)
            _lowerbound = res;
        _map[res] = value;
    }

    return (0);
}

void Btc::calculBuffer(std::string& buffer){
    std::istringstream ss(buffer);

    char c;
    int year, month, day;
    float value;

    ss >> year >> c;
    if (c != '-'){
        std::cout << "Error: Invalid date format -> " << buffer << std::endl;
        return;
    }

    ss >> month >> c;
    if (c != '-'){
        std::cout << "Error: Invalid date format -> " << buffer << std::endl;
        return;
    }

    ss >> day >> c;
    if (c != '|'){
        std::cout << "Error: Invalid date format -> " << buffer << std::endl;
        return;
    }

    ss >> value;

    if (ss.fail()){
        std::cout << "Error: Invalid date format -> " << buffer << std::endl;
        return;
    }

    if (ss >> c){
        std::cout << "Error: Invalid date, extra characters -> " << buffer << std::endl;
        return;
    }

    long res = this->getTimestamp(year, month, day);

    if (res == -1){
        std::cout << "Error: Invalid date values -> " << buffer << std::endl;
        return;
    }

    if (res < _lowerbound){
        std::cout << "Error: too early, no data aviable ->" << buffer << std::endl;
        return; 
    }

    std::map<int, float>::iterator it = _map.lower_bound(res);
    if (it != _map.begin() && it->first != res) {
        --it;
    }


    float res_calc = it->second * value;

    if (value < 0 || value > 1000){
        std::cout << "Error: Invalid value for " << buffer << " ->" << it->second << std::endl;
        return; 
    }

    if (res_calc < 0){
        std::cout << "Error: Invalid result ->" << res_calc << std::endl;
        return; 
    }

    buffer.replace(buffer.find("|"), 1, "=>");
    std::cout << buffer << " = " << res_calc << std::endl;
}
