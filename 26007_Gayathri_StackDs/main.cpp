#include <stdio.h>
#include <iostream>
#include <algorithm> // For reverse() function

using namespace std;

// Stack class using array - stores characters
class stack
{
    char arr[100]; // Array to store stack elements, max size 100
    int top;       // Index of top element

    public:
        // Constructor - initialize empty stack
        stack()
        {
            top = -1; // -1 means stack is empty
        }

        // Check if stack is empty
        bool isEmpty()
        {
            return top == -1;
        }

        // Check if stack is full
        bool isfull()
        {
            return top == 99; // Last index of array size 100
        }

        // Push with message - for menu operations
        void push(char x)
        {
            if(isfull())
            {
                cout << "Stack is overflow!\n"; // No space to insert
            }
            else
            {
                arr[++top] = x; // Increment top and store value
                cout << "pushed: " << x << endl;
            }
        }

        // Pop with message - for menu operations
        void pop()
        {
            if(isEmpty())
            {
                cout << "stack is empty!\n"; // Nothing to remove
            }
            else
            {
                cout << "popped : " << arr[top--] << endl; // Print and decrement top
            }
        }

        // Peek with message - show top element
        void peek()
        {
            if(isEmpty())
            {
                cout << "stack is empty!\n";
            }
            else
            {
                cout << "Top Element: " << arr[top] << endl;
            }
        }

        // Display all elements from top to bottom
        void display()
        {
            if(isEmpty())
            {
                cout << "stack is Empty!\n";
                return;
            }
            cout << "stack: ";
            for(int i = top; i >= 0; i--) // Loop from top to bottom
            {
                cout << arr[i] << " ";
            }
            cout << endl;
        }

        // Push without message - for Infix/Postfix conversion 
        void push2(char x)
        {
            arr[++top] = x;
        }

        // Pop without message - returns popped character
        char pop2()
        {
            return arr[top--];
        }

        // Peek without message - returns top character
        char peek2()
        {
            return arr[top];
        }
};

// Function to return precedence of operators

int precedence(char op)
{
    if(op == '+' || op == '-')
        return 1; // Lowest precedence
    if(op == '*' || op == '/')
        return 2; // Medium precedence
    if(op == '^')
        return 3; // Highest precedence
    return 0; // For '(' or invalid characters
}

// Convert Infix expression to Postfix expression
// Example: A+B*C -> ABC*+
string infixToPostfix(string infix)
{
    stack s;
    string result = ""; // Stores final postfix result

    for(char c : infix) // Read each character one by one
    {
        // If character is operand (A-Z, a-z, 0-9), add directly to result
        if(isalnum(c))
        {
            result += c;
        }
        // If '(' push into stack
        else if(c == '(')
        {
            s.push2(c);
        }
        // If ')' pop until '(' is found
        else if(c == ')')
        {
            while(!s.isEmpty() && s.peek2() != '(')
            {
                result += s.pop2(); // Add popped operators to result
            }
            s.pop2(); // Remove '(' from stack, don't add to result
        }
        // If operator (+, -, *, /, ^)
        else
        {
            // Pop operators with higher or equal precedence and add to result
            while(!s.isEmpty() && precedence(s.peek2()) >= precedence(c))
            {
                result += s.pop2();
            }
            s.push2(c); // Push current operator into stack
        }
    }

    // Pop remaining operators in stack and add to result
    while(!s.isEmpty())
    {
        result += s.pop2();
    }
    return result;
}

// Convert Infix expression to Prefix expression
// Example: A+B*C -> +A*BC
// Logic: Reverse Infix -> Convert to Postfix -> Reverse Result
string infixToPrefix(string infix)
{
    // Step 1: Reverse the infix expression
    reverse(infix.begin(), infix.end());

    // Step 2: Swap '(' with ')' and vice versa after reversing
    for(int i = 0; i < infix.length(); i++)
    {
        if(infix[i] == '(')
            infix[i] = ')';
        else if(infix[i] == ')')
            infix[i] = '(';
    }

    // Step 3: Convert reversed infix to postfix
    string postfix = infixToPostfix(infix);

    // Step 4: Reverse postfix to get prefix
    reverse(postfix.begin(), postfix.end());
    return postfix;
}

// Evaluate Postfix expression
// Example: 23*5+ -> (2*3)+5 = 11
int evaluatePostfix(string postfix)
{
    int st[100]; // Integer stack for evaluation
    int top = -1;

    for(char c : postfix) // Scan from left to right
    {
        // If digit, convert char to int and push
        if(isdigit(c))
        {
            st[++top] = c - '0'; // '2' - '0' = 2
        }
        // If operator, pop two operands and apply operation
        else
        {
            int b = st[top--]; // Second operand
            int a = st[top--]; // First operand
            if(c == '+')
                st[++top] = a + b;
            if(c == '-')
                st[++top] = a - b;
            if(c == '*')
                st[++top] = a * b;
            if(c == '/')
                st[++top] = a / b;
        }
    }
    return st[top]; // Final result is at top
}

// Evaluate Prefix expression
// Example: +*235 -> (2*3)+5 = 11
int evaluatePrefix(string prefix)
{
    int st[100];
    int top = -1;

    // Scan from right to left for prefix
    for(int i = prefix.length() - 1; i >= 0; i--)
    {
        char c = prefix[i];

        // If digit, push to stack
        if(isdigit(c))
        {
            st[++top] = c - '0';
        }
        // If operator, pop two operands
        else
        {
            int a = st[top--]; // First operand
            int b = st[top--]; // Second operand
            if(c == '+')
                st[++top] = a + b;
            if(c == '-')
                st[++top] = a - b;
            if(c == '*')
                st[++top] = a * b;
            if(c == '/')
                st[++top] = a / b;
        }
    }
    return st[top]; // Final result
}

int main()
{
    stack s;
    int choice;
    char val;
    string expr;

    // Infinite loop for menu - runs until user selects Exit
    while(1)
    {
        // Display menu options
        cout << "1. PUSH\n";
        cout << "2. POP\n";
        cout << "3. PEEK\n";
        cout << "4. DISPLAY\n";
        cout << "5. Infix->Postfix\n";
        cout << "6. Infix->Prefix\n";
        cout << "7. Postfix Evaluation\n";
        cout << "8. Prefix Evaluation\n";
        cout << "9. Exit\n";

        cout << "Enter Choice";
        cin >> choice;

        // Choice 1: Push element into stack
        if(choice == 1)
        {
            cout <<"Enter Push value: ";
            cin >> val;
            s.push(val);
        }
        // Choice 2: Pop element from stack
        else if(choice == 2)
        {
            s.pop();
        }
        // Choice 3: Show top element
        else if(choice == 3)
        {
            s.peek();
        }
        // Choice 4: Display all elements
        else if(choice == 4)
        {
            s.display();
        }
        // Choice 5: Convert Infix to Postfix
        else if(choice == 5)
        {
            cout << "Infix (ex: A+B*C): ";
            cin >> expr;
            cout << "postfix: " << infixToPostfix(expr) << endl;
        }
        // Choice 6: Convert Infix to Prefix
        else if(choice == 6)
        {
            cout << "Infix (ex: A+B*C): ";
            cin >> expr;
            cout << "prefix: " << infixToPrefix(expr) << endl;
        }
        // Choice 7: Evaluate Postfix expression
        else if(choice == 7)
        {
            cout << "Postfix (ex: 23*5+): ";
            cin >> expr;
            cout << "Output: " << evaluatePostfix(expr) << endl;
        }
        // Choice 8: Evaluate Prefix expression
        else if(choice == 8)
        {
            cout << "Prefix (ex: 23*5+): ";
            cin >> expr;
            cout << "Output: " << evaluatePrefix(expr) << endl;
        }
        // Choice 9: Exit program
        else if(choice == 9)
        {
            cout << "Exit";
            break; // Break loop and end program
        }
    }

    return 0;
}