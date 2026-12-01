// Lab_8_1_string.cpp
// Лабораторна робота № 8.1, варіант 29 (стандартні функції C++ для string)
// Дано літерний рядок, який містить послідовність символів s[0], ..., s[n], ...
// 1. Вияснити, чи є серед цих символів четвірка сусідніх однакових символів.
// 2. Замінити кожну четвірку сусідніх однакових символів парою зірочок "**".
#include <iostream>
#include <string>
using namespace std;

// Повертає кінцеву позицію (за останнім символом) групи однакових
// символів, що починається в позиції pos
size_t RunEnd(const string& s, size_t pos)
{
    size_t end = s.find_first_not_of(s[pos], pos);
    if (end == string::npos)
        end = s.length();
    return end;
}

// Повертає true, якщо в рядку s є четвірка сусідніх однакових символів
bool HasFourEqual(const string& s)
{
    size_t pos = 0;
    while (pos < s.length())
    {
        size_t end = RunEnd(s, pos);
        if (end - pos >= 4)
            return true;
        pos = end;
    }
    return false;
}

// Повертає копію рядка s, в якій кожну четвірку сусідніх
// однакових символів замінено на "**"
string Change(const string& s)
{
    string result;
    size_t pos = 0;
    while (pos < s.length())
    {
        size_t end = RunEnd(s, pos);
        size_t run = end - pos;
        result.append(run / 4 * 2, '*');    // кожна четвірка -> "**"
        result.append(run % 4, s[pos]);     // решта символів групи
        pos = end;
    }
    return result;
}

int main()
{
    string str;
    cout << "Enter string:" << endl;
    getline(cin, str);

    if (HasFourEqual(str))
        cout << "String contains four equal neighbouring characters" << endl;
    else
        cout << "String does not contain four equal neighbouring characters" << endl;

    string dest = Change(str);
    cout << "Modified string (result): " << dest << endl;
    return 0;
}
