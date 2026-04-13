#ifndef BITCOINEXCHANGE_HPP

# define BITCOINEXCHANGE_HPP

# include <map>
# include <fstream>

class Btc{
    private:
        std::map<int, float>  _map;
        int                 _lowerbound;

        long getTimestamp(int year, int month, int day);

    public:
        Btc();
        Btc(const Btc& copy);
        ~Btc();
        Btc& operator=(const Btc& copy);

        int parse(std::ifstream& data);
        void calculBuffer(std::string& buffer);
        std::map<int ,float> getmap();
};

#endif