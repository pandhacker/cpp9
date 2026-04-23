#include <iostream>
#include <stack>

int calcul(std::stack<int> &stack, char operand);

int main(int argc, char **argv){

    if (argc != 2){
        std::cout << "Proper usage: ./RPN <calcul>" << std::endl;
        return (-1);
    }

    std::stack<int> stack;

    for(int i = 0; argv[1][i]; i++){
        if (argv[1][i] <= '9' && argv[1][i] >= '0')
            stack.push(argv[1][i] - '0');
        else if (argv[1][i] == ' ')
            continue;
        else if (argv[1][i] == '/' || argv[1][i] == '+' || argv[1][i] == '*' || argv[1][i] == '-'){
            if (calcul(stack, argv[1][i]))
                return (-1);
        }
        else {
            std::cout << "Error: invalid character." << std::endl;
            return (-1);
        }
    }

    if (stack.size() != 1){
        std::cout << "Error: invalid calculation." << std::endl;
        return (-1);
    }

    std::cout << stack.top() << std::endl;

    return (0);
}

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