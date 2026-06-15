// TO FIX
// - использовать имя файла filename из условия.
// - проверять деление и остаток от деления на ноль.
// - освобождать все созданные деревья при ошибке разбора.
// - не дублировать признак операции отдельным полем.
// - добавить XML-документацию ко всем функциям.
// - несоответствие имён стандарту.
//
// #include <iostream>
// #include <fstream>
// #include <stack>
// #include <string>
// #include <cctype>
// #include <stdexcept>
// 
// using namespace std;
// 
// struct Node {
//     int value;          // число или код операции
//     bool isOperation;   // true, если value — код операции
//     Node* left;
//     Node* right;
// 
//     Node(int v, bool op = false, Node* l = nullptr, Node* r = nullptr)
//         : value(v), isOperation(op), left(l), right(r) {}
// };
// 
// int operationCode(char c) {
//     switch (c) {
//         case '+': return -1;
//         case '-': return -2;
//         case '*': return -3;
//         case '/': return -4;
//         case '%': return -5;
//         default:
//             throw runtime_error("Unknown operation");
//     }
// }
// 
// int applyOperation(int op, int a, int b) {
//     switch (op) {
//         case -1: return a + b;
//         case -2: return a - b;
//         case -3: return a * b;
//         case -4: return a / b;
//         case -5: return a % b;
//         default:
//             throw runtime_error("Unknown operation code");
//     }
// }
// 
// int evaluate(Node* root) {
//     if (root == nullptr) {
//         throw runtime_error("Empty tree");
//     }
// 
//     if (!root->isOperation) {
//         return root->value;
//     }
// 
//     int leftValue = evaluate(root->left);
//     int rightValue = evaluate(root->right);
// 
//     return applyOperation(root->value, leftValue, rightValue);
// }
// 
// void deleteTree(Node* root) {
//     if (root == nullptr) return;
// 
//     deleteTree(root->left);
//     deleteTree(root->right);
//     delete root;
// }
// 
// Node* buildTreeFromFile(const string& filename) {
//     ifstream fin(filename);
// 
//     if (!fin) {
//         throw runtime_error("Cannot open file");
//     }
// 
//     stack<Node*> st;
//     char c;
// 
//     while (fin >> c) {
//         if (isdigit(c)) {
//             st.push(new Node(c - '0', false));
//         } 
//         else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%') {
//             if (st.size() < 2) {
//                 throw runtime_error("Incorrect reverse Polish notation");
//             }
// 
//             Node* right = st.top();
//             st.pop();
// 
//             Node* left = st.top();
//             st.pop();
// 
//             int code = operationCode(c);
//             st.push(new Node(code, true, left, right));
//         }
//     }
// 
//     if (st.size() != 1) {
//         throw runtime_error("Incorrect expression");
//     }
// 
//     return st.top();
// }
// 
// Node* removeMultiplication(Node* root) {
//     if (root == nullptr) return nullptr;
// 
//     if (!root->isOperation) {
//         return root;
//     }
// 
//     if (root->value == -3) {
//         int result = evaluate(root);
//         deleteTree(root);
//         return new Node(result, false);
//     }
// 
//     root->left = removeMultiplication(root->left);
//     root->right = removeMultiplication(root->right);
// 
//     return root;
// }
// 
// Node* buildAndTransformTree(const string& filename) {
//     Node* root = buildTreeFromFile(filename);
//     root = removeMultiplication(root);
//     return root;
// }
// 
// int main() {
//     string filename = "input.txt";
// 
//     try {
//         Node* root = buildAndTransformTree(filename);
// 
//         cout << "Pointer to root: " << root << endl;
// 
//         deleteTree(root);
//     }
//     catch (const exception& e) {
//         cout << "Error: " << e.what() << endl;
//     }
// 
//     return 0;
// }

#include <cwctype>
#include <fstream>
#include <iostream>
#include <locale>
#include <stack>
#include <stdexcept>
#include <string>
#include <windows.h>

using namespace std;

struct SNode {
    int Data;
    SNode* Left;
    SNode* Right;

    SNode(int _Data, SNode* _Left = nullptr, SNode* _Right = nullptr) : Data(_Data), Left(_Left), Right(_Right) {
    }
};

/// <summary>
/// Возвращает числовой код арифметической операции.
/// </summary>
/// <param name="_Operation">Символ операции.</param>
/// <returns>Код операции от -1 до -5.</returns>
inline int GetOperationCode(wchar_t _Operation) {
    switch (_Operation) {
    case L'+':
        return -1;
    case L'-':
        return -2;
    case L'*':
        return -3;
    case L'/':
        return -4;
    case L'%':
        return -5;
    default:
        throw invalid_argument("Неизвестная операция.");
    }
}

/// <summary>
/// Выполняет арифметическую операцию над двумя значениями.
/// </summary>
/// <param name="_OperationCode">Числовой код операции.</param>
/// <param name="_LeftValue">Значение левого операнда.</param>
/// <param name="_RightValue">Значение правого операнда.</param>
/// <returns>Результат операции.</returns>
inline int ApplyOperation(int _OperationCode, int _LeftValue, int _RightValue) {
    switch (_OperationCode) {
    case -1:
        return _LeftValue + _RightValue;
    case -2:
        return _LeftValue - _RightValue;
    case -3:
        return _LeftValue * _RightValue;
    case -4:
        if (_RightValue == 0) {
            throw runtime_error("Деление на ноль.");
        }
        return _LeftValue / _RightValue;
    case -5:
        if (_RightValue == 0) {
            throw runtime_error("Остаток от деления на ноль.");
        }
        return _LeftValue % _RightValue;
    default:
        throw invalid_argument("Неизвестный код операции.");
    }
}

/// <summary>
/// Рекурсивно вычисляет значение дерева выражения.
/// </summary>
/// <param name="_Root">Указатель на корень дерева или поддерева.</param>
/// <returns>Целочисленное значение выражения.</returns>
inline int EvaluateTree(const SNode* _Root) {
    if (_Root == nullptr) {
        throw invalid_argument("Пустое дерево.");
    }

    if (_Root->Data >= 0) {
        return _Root->Data;
    }

    const int LeftValue = EvaluateTree(_Root->Left);
    const int RightValue = EvaluateTree(_Root->Right);

    return ApplyOperation(_Root->Data, LeftValue, RightValue);
}

/// <summary>
/// Освобождает память, занятую деревом.
/// </summary>
/// <param name="_Root">Указатель на корень удаляемого дерева.</param>
inline void DeleteTree(SNode* _Root) {
    if (_Root == nullptr) {
        return;
    }

    DeleteTree(_Root->Left);
    DeleteTree(_Root->Right);

    delete _Root;
}

/// <summary>
/// Освобождает все отдельные деревья, находящиеся в стеке.
/// </summary>
/// <param name="_Nodes">Стек указателей на корни деревьев.</param>
inline void DeleteStackTrees(stack<SNode*>& _Nodes) {
    while (!_Nodes.empty()) {
        DeleteTree(_Nodes.top());
        _Nodes.pop();
    }
}

/// <summary>
/// Строит дерево выражения из обратной польской записи в файле.
/// </summary>
/// <param name="_FileName">Имя входного файла.</param>
/// <returns>Указатель на корень построенного дерева.</returns>
inline SNode* BuildTree(const wstring& _FileName) {
    wifstream Input(_FileName);

    Input.imbue(locale(""));

    if (!Input) {
        throw runtime_error("Не удалось открыть файл.");
    }

    stack<SNode*> Nodes;
    wchar_t Token;

    try {
        while (Input >> Token) {
            if (iswdigit(Token)) {
                Nodes.push(new SNode(Token - L'0'));
                continue;
            }

            const int OperationCode = GetOperationCode(Token);

            if (Nodes.size() < 2) {
                throw invalid_argument("Недостаточно операндов.");
            }

            SNode* RightNode = Nodes.top();
            Nodes.pop();

            SNode* LeftNode = Nodes.top();
            Nodes.pop();

            Nodes.push(new SNode(OperationCode, LeftNode, RightNode));
        }

        if (Nodes.size() != 1) {
            throw invalid_argument("Некорректная обратная польская запись.");
        }
    }
    catch (...) {
        DeleteStackTrees(Nodes);
        throw;
    }

    return Nodes.top();
}

/// <summary>
/// Заменяет каждое поддерево с операцией умножения его значением.
/// </summary>
/// <param name="_Root">Указатель на корень обрабатываемого дерева.</param>
inline void RemoveMultiplication(SNode* _Root) {
    if (_Root == nullptr || _Root->Data >= 0) {
        return;
    }

    if (_Root->Data == -3) {
        const int Value = EvaluateTree(_Root);

        DeleteTree(_Root->Left);
        DeleteTree(_Root->Right);

        _Root->Data = Value;
        _Root->Left = nullptr;
        _Root->Right = nullptr;

        return;
    }

    RemoveMultiplication(_Root->Left);
    RemoveMultiplication(_Root->Right);
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "");

    SNode* Root = nullptr;

    try {
        Root = BuildTree(L"filename");

        RemoveMultiplication(Root);

        wcout << L"Указатель на корень дерева: " << Root << L'\n';

        DeleteTree(Root);
    }
    catch (const exception& Error) {
        DeleteTree(Root);

        wcerr << L"Ошибка: " << Error.what() << L'\n';

        return 1;
    }

    return 0;
}