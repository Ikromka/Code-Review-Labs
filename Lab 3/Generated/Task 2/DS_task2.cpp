#include <iostream>
#include <fstream>
#include <string>
#include <stack>
#include <cstdlib>

using namespace std;

// Структура узла дерева
struct Node {
    int data;          // значение: число от 0 до 9 или код операции (-1..-5)
    Node* left;        // левый потомок
    Node* right;       // правый потомок
    
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// Функция для вычисления значения поддерева
int evaluate(Node* root) {
    if (root == nullptr) return 0;
    
    // Если это операнд (число 0-9)
    if (root->data >= 0 && root->data <= 9) {
        return root->data;
    }
    
    // Вычисляем значения левого и правого поддеревьев
    int leftVal = evaluate(root->left);
    int rightVal = evaluate(root->right);
    
    // Применяем операцию
    switch (root->data) {
        case -1: return leftVal + rightVal;  // сложение
        case -2: return leftVal - rightVal;  // вычитание
        case -3: return leftVal * rightVal;  // умножение
        case -4: 
            if (rightVal == 0) {
                cout << "Ошибка: деление на ноль" << endl;
                return 0;
            }
            return leftVal / rightVal;  // деление нацело
        case -5:
            if (rightVal == 0) {
                cout << "Ошибка: деление на ноль" << endl;
                return 0;
            }
            return leftVal % rightVal;  // остаток от деления
        default:
            return 0;
    }
}

// Функция для удаления поддерева и освобождения памяти
void deleteSubtree(Node* node) {
    if (node == nullptr) return;
    deleteSubtree(node->left);
    deleteSubtree(node->right);
    delete node;
}

// Функция для замены умножения на вычисленное значение
void replaceMultiplication(Node* root) {
    if (root == nullptr) return;
    
    // Рекурсивно обрабатываем левое и правое поддеревья
    replaceMultiplication(root->left);
    replaceMultiplication(root->right);
    
    // Если нашли операцию умножения
    if (root->data == -3) {
        // Вычисляем значение поддерева
        int value = evaluate(root);
        
        // Удаляем левое и правое поддеревья
        deleteSubtree(root->left);
        deleteSubtree(root->right);
        root->left = nullptr;
        root->right = nullptr;
        
        // Заменяем операцию на вычисленное значение
        root->data = value;
    }
}

// Функция для построения дерева из обратной польской записи
Node* buildTree(const string& expression) {
    stack<Node*> st;
    
    for (int i = 0; i < expression.length(); i++) {
        char ch = expression[i];
        
        if (ch == ' ') continue;  // пропускаем пробелы
        
        if (ch >= '0' && ch <= '9') {
            // Операнд - создаем узел с числом
            st.push(new Node(ch - '0'));
        } else {
            // Оператор - создаем узел операции
            Node* node = nullptr;
            
            switch (ch) {
                case '+': node = new Node(-1); break;
                case '-': node = new Node(-2); break;
                case '*': node = new Node(-3); break;
                case '/': node = new Node(-4); break;
                case '%': node = new Node(-5); break;
                default:
                    cout << "Неизвестный оператор: " << ch << endl;
                    continue;
            }
            
            // Извлекаем операнды из стека
            if (st.size() < 2) {
                cout << "Ошибка: недостаточно операндов" << endl;
                delete node;
                continue;
            }
            
            Node* right = st.top(); st.pop();
            Node* left = st.top(); st.pop();
            
            node->left = left;
            node->right = right;
            
            st.push(node);
        }
    }
    
    if (st.size() != 1) {
        cout << "Ошибка: некорректное выражение" << endl;
        return nullptr;
    }
    
    return st.top();
}

// Функция для вывода дерева (для отладки)
void printTree(Node* root, int level = 0) {
    if (root == nullptr) return;
    
    printTree(root->right, level + 1);
    
    for (int i = 0; i < level; i++) {
        cout << "    ";
    }
    
    if (root->data >= 0 && root->data <= 9) {
        cout << root->data << endl;
    } else {
        string op;
        switch (root->data) {
            case -1: op = "+"; break;
            case -2: op = "-"; break;
            case -3: op = "*"; break;
            case -4: op = "/"; break;
            case -5: op = "%"; break;
        }
        cout << op << "(" << root->data << ")" << endl;
    }
    
    printTree(root->left, level + 1);
}

// Функция для рекурсивного вывода дерева в обратную польскую запись
void printRPN(Node* root) {
    if (root == nullptr) return;
    
    printRPN(root->left);
    printRPN(root->right);
    
    if (root->data >= 0 && root->data <= 9) {
        cout << root->data << " ";
    } else {
        string op;
        switch (root->data) {
            case -1: op = "+"; break;
            case -2: op = "-"; break;
            case -3: op = "*"; break;
            case -4: op = "/"; break;
            case -5: op = "%"; break;
        }
        cout << op << " ";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    
    // Открываем файл
    ifstream file("filename");
    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл filename" << endl;
        return 1;
    }
    
    // Читаем выражение из файла
    string expression;
    getline(file, expression);
    file.close();
    
    if (expression.empty()) {
        cout << "Ошибка: файл пуст" << endl;
        return 1;
    }
    
    cout << "Исходное выражение: " << expression << endl;
    
    // Строим дерево
    Node* root = buildTree(expression);
    
    if (root == nullptr) {
        cout << "Ошибка при построении дерева" << endl;
        return 1;
    }
    
    cout << "\nДерево до преобразования:" << endl;
    printTree(root);
    cout << "\nВыражение в ОПЗ до преобразования: ";
    printRPN(root);
    cout << endl;
    
    // Заменяем операции умножения
    replaceMultiplication(root);
    
    cout << "\nДерево после преобразования:" << endl;
    printTree(root);
    cout << "\nВыражение в ОПЗ после преобразования: ";
    printRPN(root);
    cout << endl;
    
    // Вычисляем значение всего выражения
    int result = evaluate(root);
    cout << "\nЗначение выражения: " << result << endl;
    
    // Выводим указатель на корень
    cout << "\nУказатель на корень дерева: " << root << endl;
    
    // Очищаем память
    deleteSubtree(root);
    
    return 0;
}


// Выводит дерево - лишняя работа.