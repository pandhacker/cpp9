#include "RPN.hpp"

int calcul(std::stack<int> &stack, char operand){
    if (stack.size() < 2){
        std::cout << "Error: not enough elements." << std::endl;
        return (-1);
    }

    int a = stack.top();
    stack.pop();
    int b = stack.top();
    stack.pop();

    switch (operand){
        case '+':
            stack.push(b + a);
            break;
        case '-':
            stack.push(b - a);
            break;
        case '*':
            stack.push(b * a);
            break;
        case '/':
            if (a == 0){
                std::cout << "Error: division by zero." << std::endl;
                return (-1);
            }
            stack.push(b / a);
            break;
    }
    return (0);
}