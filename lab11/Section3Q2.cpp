#include <iostream>
#include <string>
#include <sstream>
#include <cctype>

using namespace std;

// We can reuse the node setup manually or implement a quick template stack
template <class T>
class DynStack
{
private:
    struct StackNode
    {
        T value;
        StackNode *next;
        StackNode(T val, StackNode *nxt = nullptr) : value(val), next(nxt) {}
    };
    StackNode *top;

public:
    DynStack() { top = nullptr; }
    ~DynStack() { clear(); }

    void push(T val) { top = new StackNode(val, top); }
    
    T pop() 
    {
        if (isEmpty()) 
        {
            cout << "Stack Underflow Error!" << endl;
            exit(1);
        }
        T val = top->value;
        StackNode *temp = top;
        top = top->next;
        delete temp;
        return val;
    }

    bool isEmpty() const { return top == nullptr; }

    void clear() 
    {
        while (!isEmpty()) { pop(); }
    }
};

int main()
{
    string line;
    cout << "Enter postfix expressions (Press Enter on an empty line to quit):\n\n";

    while (getline(cin, line))
    {
        // Terminate on a blank line
        if (line.empty()) 
            break;

        stringstream ss(line);
        string token;
        DynStack<double> stack; // Using double to handle divisions safely
        bool validExpression = true;

        while (ss >> token)
        {
            // Case 1: Token is an operator
            if (token == "+" || token == "-" || token == "*" || token == "/")
            {
                if (stack.isEmpty()) { validExpression = false; break; }
                double operand2 = stack.pop(); // First out is the second operand
                
                if (stack.isEmpty()) { validExpression = false; break; }
                double operand1 = stack.pop(); // Second out is the first operand

                double result = 0;
                if (token == "+")      result = operand1 + operand2;
                else if (token == "-") result = operand1 - operand2;
                else if (token == "*") result = operand1 * operand2;
                else if (token == "/") 
                {
                    if (operand2 == 0)
                    {
                        cout << "Error: Division by zero." << endl;
                        validExpression = false;
                        break;
                    }
                    result = operand1 / operand2;
                }
                stack.push(result);
            }
            // Case 2: Token is a number
            else
            {
                try 
                {
                    double num = stod(token);
                    stack.push(num);
                }
                catch (...)
                {
                    cout << "Error: Invalid token '" << token << "'" << endl;
                    validExpression = false;
                    break;
                }
            }
        }

        if (validExpression)
        {
            if (!stack.isEmpty())
            {
                double finalResult = stack.pop();
                
                // If there are still numbers left on the stack, the input format was invalid
                if (!stack.isEmpty()) 
                    cout << "Error: Malformed postfix expression." << endl;
                else 
                    cout << "Result: " << finalResult << endl;
            }
            else
            {
                cout << "Error: Empty expression." << endl;
            }
        }
        cout << endl;
    }

    return 0;
}