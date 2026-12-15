#include <iostream>
#include <string>
#include <stack>

class Postfix {
    private:
        std::string exp;
        std::stack<char> stk;
        std::string ans;

        int precedence(char x) {
            if (x == '^') {
                return 3;
            }
            else if (x == '/' || x == '*') {
                return 2;
            }
            else if (x == '+' || x == '-') {
                return 1;
            }
            return 0;
        }
        void pop_func(int i) {
            while(!stk.empty() && precedence(stk.top()) >= i) {
                ans.push_back(stk.top());
                stk.pop();
            }
        }
    
    public:
        Postfix(std::string s) {
            exp = s;
        }

        void convert() {
            int i = 0;
            while (i < exp.length()) {
                if (precedence(exp.at(i)) == 0) {
                    ans.push_back(exp.at(i));
                }
                else {
                    switch(precedence(exp.at(i))) {
                        case 1:
                            pop_func(1);
                            stk.push(exp.at(i));
                            break;
                        case 2:
                            pop_func(2);
                            stk.push(exp.at(i));
                            break;
                        case 3:
                            pop_func(3);
                            stk.push(exp.at(i));
                            break;
                    }
                }
                i++;
            }
            while (!stk.empty()) {
                ans.push_back(stk.top());
                stk.pop();
            }
            std::cout << ans;
        }
};

int main() {
    std::string str;
    std::cout << "Enter a string:";
    std::cin >> str;
    Postfix infix(str);
    infix.convert();
    return 0;
}
