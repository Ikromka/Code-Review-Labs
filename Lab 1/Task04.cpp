// TO FIX
// - привести имена, скобки и форматирование к стандарту.
// - не использовать циклы согласно условию задания.
// - убрать операции, которых нет в грамматике задания.
// - разбить вычисление на небольшие рекурсивные функции.
// - проверять корректность выражения.
//
// //Строки, определяющие выражения, не содержат пробелов. 
// //При выполнении заданий не следует использовать оператор цикла.
// //Вывести значение целочисленного выражения, заданного в виде строки S.Выражение
// //определяется следующим образом :
// //		<выражение> :: = <цифра> | <выражение> +<цифра> | <выражение> − <цифра>
// 
// #include <iostream> 
// #include <string> 
// using namespace std;
// int calc(string str);
// int element(string str)
// {
// 	if (str[0] == '(' && str[str.size() - 1] == ')')
// 		return calc(str.substr(1, str.size() - 2));
// 	return stoi(str);
// }
// int term(string str)
// {
// 	int i = str.size() - 1;
// 	int level = 0;
// 	int pos = -1;
// 	while (i >= 0)
// 	{
// 		if (str[i] == ')')
// 			level++;
// 		if (str[i] == '(')
// 			level--;
// 		if (level == 0 && str[i] == '*')
// 		{
// 			pos = i;
// 			break;
// 		}
// 		i--;
// 	}
// 	if (pos == -1)
// 		return element(str);
// 	return term(str.substr(0, pos)) * element(str.substr(pos + 1));
// }
// int calc(string str)
// {
// 	int i = str.size() - 1;
// 	int level = 0;
// 	int pos = -1;
// 	while (i >= 0)
// 	{
// 		if (str[i] == ')')
// 			level++;
// 		if (str[i] == '(')
// 			level--;
// 		if (level == 0 && (str[i] == '-' || str[i] == '+'))
// 		{
// 			pos = i;
// 			break;
// 		}
// 		i--;
// 	}
// 	if (pos == -1)
// 		return term(str);
// 	char ch = str[pos];
// 	if (ch == '+')
// 		return calc(str.substr(0, pos)) + term(str.substr(pos + 1));
// 	if (ch == '-')
// 		return calc(str.substr(0, pos)) - term(str.substr(pos + 1));
// 	return 0;
// }
// int main()
// {
// 	setlocale(LC_ALL, "Russian");
// 	cout << "Программа считает значение выражения которое вы введете" << endl;
// 	string str;
// 	cout << "Введите выражение: ";
// 	getline(cin, str);
// 	int r = calc(str);
// 	cout << "Ответ: " << r << endl;
// 	return 0;
// }

#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

inline int ApplyOperation(int _LeftValue, char _Operation, int _RightValue) {
    if (_Operation == '+') {
        return _LeftValue + _RightValue;
    }
    if (_Operation == '-') {
        return _LeftValue - _RightValue;
    }
    throw invalid_argument("Недопустимая операция.");
}

inline int EvaluateTail(
    const string& _Expression,
    size_t _Position,
    int _CurrentValue) {
    if (_Position == _Expression.size()) {
        return _CurrentValue;
    }
    if (_Position + 1 >= _Expression.size() ||
        (_Expression[_Position] != '+' && _Expression[_Position] != '-') ||
        !isdigit(static_cast<unsigned char>(_Expression[_Position + 1]))) {
        throw invalid_argument("Некорректное выражение.");
    }
    const int RightValue = _Expression[_Position + 1] - '0';
    const int NewValue =
        ApplyOperation(_CurrentValue, _Expression[_Position], RightValue);
    return EvaluateTail(_Expression, _Position + 2, NewValue);
}

inline int EvaluateExpression(const string& _Expression) {
    if (_Expression.empty() ||
        !isdigit(static_cast<unsigned char>(_Expression[0]))) {
        throw invalid_argument("Некорректное выражение.");
    }
    return EvaluateTail(_Expression, 1, _Expression[0] - '0');
}

int main() {
    string Expression;
    cout << "Введите выражение без пробелов: ";
    getline(cin, Expression);

    try {
        cout << "Ответ: " << EvaluateExpression(Expression) << '\n';
    } catch (const invalid_argument& Error) {
        cerr << Error.what() << '\n';
        return 1;
    }
    return 0;
}