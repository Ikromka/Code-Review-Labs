#include <iostream>
#include <fstream>
#include <stack>
#include <string>
#include <cctype>
#include <stdexcept>

using namespace std;

struct Node {
    int value;          // число или код операции
    bool isOperation;   // true, если value — код операции
    Node* left;
    Node* right;

    Node(int v, bool op = false, Node* l = nullptr, Node* r = nullptr)
        : value(v), isOperation(op), left(l), right(r) {}
};

int operationCode(char c) {
    switch (c) {
        case '+': return -1;
        case '-': return -2;
        case '*': return -3;
        case '/': return -4;
        case '%': return -5;
        default:
            throw runtime_error("Unknown operation");
    }
}

int applyOperation(int op, int a, int b) {
    switch (op) {
        case -1: return a + b;
        case -2: return a - b;
        case -3: return a * b;
        case -4: return a / b;
        case -5: return a % b;
        default:
            throw runtime_error("Unknown operation code");
    }
}

int evaluate(Node* root) {
    if (root == nullptr) {
        throw runtime_error("Empty tree");
    }

    if (!root->isOperation) {
        return root->value;
    }

    int leftValue = evaluate(root->left);
    int rightValue = evaluate(root->right);

    return applyOperation(root->value, leftValue, rightValue);
}

void deleteTree(Node* root) {
    if (root == nullptr) return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

Node* buildTreeFromFile(const string& filename) {
    ifstream fin(filename);

    if (!fin) {
        throw runtime_error("Cannot open file");
    }

    stack<Node*> st;
    char c;

    while (fin >> c) {
        if (isdigit(c)) {
            st.push(new Node(c - '0', false));
        } 
        else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%') {
            if (st.size() < 2) {
                throw runtime_error("Incorrect reverse Polish notation");
            }

            Node* right = st.top();
            st.pop();

            Node* left = st.top();
            st.pop();

            int code = operationCode(c);
            st.push(new Node(code, true, left, right));
        }
    }

    if (st.size() != 1) {
        throw runtime_error("Incorrect expression");
    }

    return st.top();
}

Node* removeMultiplication(Node* root) {
    if (root == nullptr) return nullptr;

    if (!root->isOperation) {
        return root;
    }

    if (root->value == -3) {
        int result = evaluate(root);
        deleteTree(root);
        return new Node(result, false);
    }

    root->left = removeMultiplication(root->left);
    root->right = removeMultiplication(root->right);

    return root;
}

Node* buildAndTransformTree(const string& filename) {
    Node* root = buildTreeFromFile(filename);
    root = removeMultiplication(root);
    return root;
}

int main() {
    string filename = "input.txt";

    try {
        Node* root = buildAndTransformTree(filename);

        cout << "Pointer to root: " << root << endl;

        deleteTree(root);
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}