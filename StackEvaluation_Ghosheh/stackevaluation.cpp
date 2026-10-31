
#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

bool identifyNumbers(string myToken){
    if (myToken.empty())
        return false;
    int startingValue = 0;
    if (myToken[0] == '-')
        startingValue = 1;
    if (startingValue == myToken.length())
        return false;
    for (int i = startingValue; i < myToken.length(); i++)
    {
        if (!isdigit(myToken[i]))  // https://chatgpt.com/c/6ae557a8-c934-83ea-b776-d132bc9fb8a9
        // I used ChatGPT here to understand the purpose of using isdigit when defining my own boolean function to check if there is a number 0-9
            return false;
    }

    return true;
}

int determinePrecedence(string operand){
    if (operand == "^")
        return 3;

    if (operand == "*" || operand == "/")
        return 2;

    if (operand == "+" || operand == "-")
        return 1;

    return 0;
}

int operationList(int x, int y, string operationType){
    if (operationType == "+")
        return x + y;

    if (operationType == "-")
        return x - y;

    if (operationType == "*")
        return x * y;

    if (operationType == "/"){
        int quotient = x / y;
        int quotient_remainder = x % y;

        if (quotient_remainder != 0 && ((x < 0) != (y < 0))){
            quotient--;
            // this is the case if we have a negative quotient, and the quotitent is a rounded down term to the nearst integer
        }

        return quotient;
    }

    if (operationType == "^"){
        int result = 1;

        for (int i = 0; i < y; i++){
            result *= x;
        }

        return result;
    }

    return 0;
}

void applyOperations(stack<int>& integersInStack, stack<string>& operationsInStack){
    int y = integersInStack.top();
    integersInStack.pop();
    int x = integersInStack.top();
    integersInStack.pop();

    string operationType = operationsInStack.top();
    operationsInStack.pop();
    int result = operationList(x, y, operationType);
    integersInStack.push(result);
}

int evaluateExpression(vector<string> myToken){
    stack<int> integersInStack;
    stack<string> operationerators;

    for (int i = 0; i < myToken.size(); i++){
        string newToken = myToken[i];

        if (identifyNumbers(newToken)){
            integersInStack.push(stoi(newToken)); // https://chatgpt.com/c/6ae557ea-5f8c-83ea-a63a-372875a718c7
            // I used ChatGPT to understand converting from string to integer being that we have a vector of strings, and the integers are stored as strings
        }

        else{
            while (!operationerators.empty()){
                string toperation = operationerators.top();
                // the below function is where PEMDAS occurs, which is the order of operations in a typical algebraic expression of integers
                if (determinePrecedence(toperation) > determinePrecedence(newToken) || (determinePrecedence(toperation) == determinePrecedence(newToken) && newToken != "^")){
                    applyOperations(integersInStack, operationerators);
                }
                else{
                    break;
                }
            }

            operationerators.push(newToken);
        }
    }

    while (!operationerators.empty()){
        applyOperations(integersInStack, operationerators);
    }

    return integersInStack.top();
}

int main(){
    // three vectors for the three expressions in question 1
    vector<string> firstExp = {"8", "+", "3", "*", "2", "^", "2", "-", "20", "/", "4" };
    vector<string> secondExp ={"2", "^", "3", "^", "2"};
    vector<string> thirdExp ={"-7", "/", "2" };

    cout << "First Expression: " << evaluateExpression(firstExp) << endl;
    cout << "Second Expression: " << evaluateExpression(secondExp) << endl;
    cout << "Third Expression: " << evaluateExpression(thirdExp) << endl;

    return 0;
}