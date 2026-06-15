#include <iostream>
#include <fstream>
#include <string>
#include <stack>
#include <cctype>
#include <stdexcept>

// Структура узла бинарного дерева
struct Node {
    int value;    // Число от 0 до 9 или код операции (от -1 до -5)
    Node* left;   // Указатель на левое поддерево
    Node* right;  // Указатель на правое поддерево

    Node(int val) : value(val), left(nullptr), right(nullptr) {}
};

// Функция сопоставления символа операции с её числовым кодом
int getOpCode(char ch) {
    switch (ch) {
        case '+': return -1;
        case '-': return -2;
        case '*': return -3;
        case '/': return -4;
        case '%': return -5;
        default: return 0;
    }
}

// Функция для безопасного удаления дерева из памяти
void clearTree(Node* root) {
    if (!root) return;
    clearTree(root->left);
    clearTree(root->right);
    delete root;
}

// Построение дерева из ОПЗ выражения
Node* buildTreeFromRPN(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }

    std::stack<Node*> st;
    char ch;

    // Читаем файл посимвольно (игнорируя пробелы)
    while (file >> ch) {
        if (std::isdigit(ch)) {
            // Если цифра, создаем лист дерева
            st.push(new Node(ch - '0'));
        } else {
            // Если операция, извлекаем два операнда из стека
            int opCode = getOpCode(ch);
            if (opCode == 0) continue; // Игнорируем неизвестные символы

            if (st.size() < 2) {
                // Очистка памяти в случае некорректного выражения
                while (!st.empty()) { delete st.top(); st.pop(); }
                throw std::runtime_error("Некорректное выражение в формате ОПЗ.");
            }

            Node* rightNode = st.top(); st.pop();
            Node* leftNode = st.top(); st.pop();

            Node* opNode = new Node(opCode);
            opNode->left = leftNode;
            opNode->right = rightNode;

            st.push(opNode);
        }
    }

    if (st.size() != 1) {
        while (!st.empty()) { delete st.top(); st.pop(); }
        throw std::runtime_error("Некорректное выражение (остались лишние элементы в стеке).");
    }

    return st.top();
}

// Вспомогательная функция для полного вычисления значения поддерева
int evaluate(Node* root) {
    if (!root) return 0;
    if (root->value >= 0) return root->value; // Лист (число)

    int leftVal = evaluate(root->left);
    int rightVal = evaluate(root->right);

    switch (root->value) {
        case -1: return leftVal + rightVal;
        case -2: return leftVal - rightVal;
        case -3: return leftVal * rightVal;
        case -4: 
            if (rightVal == 0) throw std::runtime_error("Деление на ноль!");
            return leftVal / rightVal;
        case -5: 
            if (rightVal == 0) throw std::runtime_error("Деление на ноль (%)!");
            return leftVal % rightVal;
        default: return 0;
    }
}

// Преобразование дерева: свертка всех поддеревьев, содержащих операцию умножения (-3)
Node* transformTree(Node* root) {
    if (!root) return nullptr;

    // Сначала рекурсивно обрабатываем левое и правое поддеревья
    root->left = transformTree(root->left);
    root->right = transformTree(root->right);

    // Проверяем, является ли текущая операция умножением,
    // ИЛИ есть ли операция умножения где-то глубже в поддеревьях
    bool hasMultiplication = (root->value == -3) || 
                             (root->left && root->left->value == -3) || 
                             (root->right && root->right->value == -3);

    if (hasMultiplication) {
        // Вычисляем итоговое целочисленное значение всего текущего поддерева
        int result = evaluate(root);
        
        // Удаляем старые дочерние узлы поддерева, так как они больше не нужны
        clearTree(root->left);
        clearTree(root->right);
        
        // Превращаем текущий узел в лист со значением результата
        root->value = result;
        root->left = nullptr;
        root->right = nullptr;
    }

    return root;
}

// Функция для наглядного вывода дерева в консоль (инфиксная форма)
void printInorder(Node* root) {
    if (!root) return;
    if (root->value < 0) std::cout << "(";
    printInorder(root->left);
    
    if (root->value >= 0) {
        std::cout << root->value;
    } else {
        if (root->value == -1) std::cout << " + ";
        if (root->value == -2) std::cout << " - ";
        if (root->value == -3) std::cout << " * ";
        if (root->value == -4) std::cout << " / ";
        if (root->value == -5) std::cout << " % ";
    }
    
    printInorder(root->right);
    if (root->value < 0) std::cout << ")";
}

int main() {
    std::string filename = "input.txt"; // Замените на ваше имя файла при необходимости

    try {
        // 1. Построение дерева
        Node* root = buildTreeFromRPN(filename);
        std::cout << "Исходное дерево (инфиксный вид): ";
        printInorder(root);
        std::cout << std::endl;

        // 2. Преобразование дерева (удаление умножения)
        root = transformTree(root);

        // 3. Вывод указателя на корень результирующего дерева
        std::cout << "Указатель на корень полученного дерева: " << root << std::endl;
        
        std::cout << "Преобразованное дерево (инфиксный вид): ";
        printInorder(root);
        std::cout << std::endl;

        // Освобождение памяти
        clearTree(root);
    } 
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

// Лишний вывод.