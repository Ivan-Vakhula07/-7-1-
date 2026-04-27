#include <iostream>
#include <stack>
#include <fstream>
#include <iterator>
#include <string>
#include <stdexcept>
#include <windows.h>

using namespace std;

// Клас StringStack для роботи зі стеком рядків
class StringStack {
private:
    stack<string> stack;

public:
    void push(const string& str) {
        stack.push(str);
    }

    string pop() {
        if (stack.empty()) return "";
        string top = stack.top();
        stack.pop();
        return top;
    }

    void clear() {
        while (!stack.empty()) stack.pop();
    }

    bool empty() const {
        return stack.empty();
    }
};

// Клас FileHandler для роботи з файлами через ітератори
class FileHandler {
public:
    static void readFile(const string& filename, StringStack& stack) {
        ifstream file(filename);
        if (!file) throw runtime_error("Не вдалося відкрити файл");

        string line;
        while (getline(file, line)) {
            stack.push(line);
        }
    }

    static void writeFile(const string& filename, StringStack& stack) {
        ofstream file(filename);
        if (!file) throw runtime_error("Не вдалося відкрити файл");

        int lineNumber = 1;
        while (!stack.empty()) {
            file << lineNumber++ << ". " << stack.pop() << "\n";
        }
    }
};

// Клас FileCopier, що створює копії файлів із перенумерацією рядків
class FileCopier : public StringStack, public FileHandler {
public:
    void copyWithLineNumbers(const string& inputFile, const string& outputFile) {
        readFile(inputFile, *this);
        writeFile(outputFile, *this);
    }
};

// Функція для пошуку текстових файлів у директорії
void findTextFiles() {
    WIN32_FIND_DATA findFileData;
    HANDLE hFind = FindFirstFile(L"*.txt", &findFileData);

    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (!(findFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                char fileName[MAX_PATH];
                wcstombs(fileName, findFileData.cFileName, MAX_PATH);
                cout << fileName << endl;
            }
        } while (FindNextFile(hFind, &findFileData));
        FindClose(hFind);
    }
}

int main() {
    FileCopier copier;
    string inputFile = "input.txt";
    string outputFile = "output.txt";

    try {
        copier.copyWithLineNumbers(inputFile, outputFile);
        cout << "Файл скопійовано з перенумерацією рядків.\n";
    }
    catch (const exception& e) {
        cerr << "Помилка: " << e.what() << endl;
    }

    return 0;
}
