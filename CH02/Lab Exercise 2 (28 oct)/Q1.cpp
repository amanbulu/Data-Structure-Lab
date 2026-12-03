// MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092
// ADIB ASHMAN BIN HAMIDI A25CS0173

// Exercise 3 : Problem Solving, Question 1
// A menu driven program that lets the user either WRITE or READ.
//   Write : the user types a sentence (e.g. an address). The program separates it into
//           strings.txt (letters), symbols.txt (symbols) and numbers.txt (digits).
//   Read  : the program reads the content of each text file and displays it on the screen.

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <limits>
using namespace std;

const string STRING_FILE = "strings.txt";
const string SYMBOL_FILE = "symbols.txt";
const string NUMBER_FILE = "numbers.txt";

void displayMenu();
void writeSentence();
void readFiles();
void displayFile(const string& fileName, const string& title);
void addToken(string& line, const string& token);
int  charType(char c);

int main()
{
    int choice;

    do
    {
        displayMenu();
        cin >> choice;

        if (cin.eof())              // input stream closed, stop the program
            break;
        if (cin.fail())             // user typed something that is not a number
        {
            cin.clear();
            choice = 0;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
            case 1:
                writeSentence();
                break;
            case 2:
                readFiles();
                break;
            case 3:
                cout << "\nProgram ended. Thank you!\n";
                break;
            default:
                cout << "\nInvalid option. Please select 1, 2 or 3.\n";
        }
    } while (choice != 3);

    return 0;
}

void displayMenu()
{
    cout << "\n===== MENU =====\n";
    cout << "1. Write a sentence\n";
    cout << "2. Read the text files\n";
    cout << "3. Exit\n";
    cout << "Select option: ";
}

// returns 1 for a letter, 2 for a digit and 3 for a symbol
int charType(char c)
{
    if (isalpha(static_cast<unsigned char>(c)))
        return 1;
    else if (isdigit(static_cast<unsigned char>(c)))
        return 2;
    else
        return 3;
}

// adds a token to the end of a line, separated from the previous token by a space
void addToken(string& line, const string& token)
{
    if (!line.empty())
        line += ' ';
    line += token;
}

void writeSentence()
{
    string sentence;

    cout << "\nEnter a sentence: ";
    getline(cin, sentence);

    if (sentence.empty())
    {
        cout << "Nothing was entered.\n";
        return;
    }

    string strings, symbols, numbers;   // one line of text for each output file
    string token;                       // current group of characters of the same kind
    int tokenType = 0;                  // 0 = no token yet, 1 = letters, 2 = digits, 3 = symbols

    // i == length is used as an extra "space" so that the last token is saved too
    for (size_t i = 0; i <= sentence.length(); i++)
    {
        char c = (i < sentence.length()) ? sentence[i] : ' ';
        int type = isspace(static_cast<unsigned char>(c)) ? 0 : charType(c);

        if (type != tokenType)
        {
            // the kind of character has changed, so save the token collected so far
            if (tokenType == 1)
                addToken(strings, token);
            else if (tokenType == 2)
                addToken(numbers, token);
            else if (tokenType == 3)
                addToken(symbols, token);

            token = "";
            tokenType = type;
        }

        if (type != 0)
            token += c;
    }

    // ios::app keeps the earlier sentences, every sentence is stored on its own line
    ofstream fString(STRING_FILE.c_str(), ios::app);
    ofstream fSymbol(SYMBOL_FILE.c_str(), ios::app);
    ofstream fNumber(NUMBER_FILE.c_str(), ios::app);

    if (!fString || !fSymbol || !fNumber)
    {
        cout << "Error: unable to open the output files.\n";
        return;
    }

    fString << strings << endl;
    fSymbol << symbols << endl;
    fNumber << numbers << endl;

    cout << "\nSentence saved to " << STRING_FILE << ", "
         << SYMBOL_FILE << " and " << NUMBER_FILE << ".\n";
}

void readFiles()
{
    displayFile(STRING_FILE, "STRINGS");
    displayFile(SYMBOL_FILE, "SYMBOLS");
    displayFile(NUMBER_FILE, "NUMBERS");
}

void displayFile(const string& fileName, const string& title)
{
    ifstream file(fileName.c_str());

    cout << "\n" << title << " (" << fileName << ")\n";
    cout << "----------------------------------------\n";

    if (!file)
    {
        cout << "File not found. Please write a sentence first.\n";
        return;
    }

    string line;
    int count = 0;

    while (getline(file, line))
    {
        count++;
        cout << count << ". " << line << endl;
    }

    if (count == 0)
        cout << "(empty)\n";

    file.close();
}
