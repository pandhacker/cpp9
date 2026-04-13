#include <iostream>
#include <stack>

int main(int argc, char **argv){

    if (argc != 2){
        std::cout << "Proper usage: ./RPN <calcul>" << std::endl;
        return (-1);
    }

    std::stack<int> stack;

    for(int i = 0; argv[1][i]; i++){
        switch (argv[1][i]) {
            case ' ':{
                continue;
            }
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':{
                stack.push(argv[1][i] - '0');
                break;
            }
        }
    }

    return (0);
}