// Word.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <cctype>
#include<Windows.h>
using namespace std;

string NormalizeWord(const string& word) {
    string norm;
    for (char c : word) {
        if (isalpha((unsigned char)c))
            norm += tolower(c);
    }
    return norm;
}

int main() {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    ifstream input("Word.cpp");
    ofstream output("output.txt");

    if (!input.is_open()) {
        cout << "Не вдалося відкрити файл input.txt!" << endl;
        return 1;
    }

    map<string, int> WordFreq;
    string word;

    // слова з файлу
    while (input >> word) {
        string clean = NormalizeWord(word);
        if (!clean.empty())
            WordFreq[clean]++;
    }

    input.close();

    cout << "Частотний словник слів:\n";
    output << "Частотний словник слів:\n";
    for (auto& pair : WordFreq)
    {
        cout << pair.first << " : " << pair.second << endl;
        output << pair.first << " : " << pair.second << endl;
    }

 
    string mostCommon;
    int maxCount = 0;
    for (auto& pair : WordFreq)
    {
        if (pair.second > maxCount)
        {
            mostCommon = pair.first;
            maxCount = pair.second;
        }
    }

    cout << "\nНайбільш часто вживане слово: " << mostCommon
        << " (" << maxCount << " разів)\n";
    output << "\nНайбільш часто вживане слово: " << mostCommon
        << " (" << maxCount << " разів)\n";

    output.close();

}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
