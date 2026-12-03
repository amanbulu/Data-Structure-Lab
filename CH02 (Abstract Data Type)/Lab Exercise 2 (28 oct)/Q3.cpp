// MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092
// ADIB ASHMAN BIN HAMIDI A25CS0173

// Exercise 3 : Problem Solving, Question 3
// Reads ic.txt (format yymmdd-aa-bbbb) and displays the date of birth and the gender.
//   - The last digit of the 4 digits (bbbb) decides the gender:
//       odd number  -> male (L)
//       even number -> female (P)

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <ctime>
using namespace std;

string getMonthName(int month);
char   getGender(int lastDigit);
int    getFullYear(int yy);
bool   isValidFormat(const string& ic);

int main()
{
    ifstream file("ic.txt");

    if (!file)
    {
        cout << "Error: unable to open ic.txt\n";
        return 1;
    }

    string ic;
    int bil = 0;

    while (getline(file, ic))
    {
        // remove the extra '\r' if the file was saved on Windows
        if (!ic.empty() && ic[ic.length() - 1] == '\r')
            ic.erase(ic.length() - 1);

        if (ic.empty())
            continue;

        if (!isValidFormat(ic))
        {
            cout << "Skipped (wrong format): " << ic << endl;
            continue;
        }

        int yy = stoi(ic.substr(0, 2));
        int mm = stoi(ic.substr(2, 2));
        int dd = stoi(ic.substr(4, 2));
        int lastDigit = ic[13] - '0';

        string month = getMonthName(mm);

        if (month == "Invalid" || dd < 1 || dd > 31)
        {
            cout << "Skipped (invalid date): " << ic << endl;
            continue;
        }

        bil++;
        cout << bil << " (" << getGender(lastDigit) << "): "
             << dd << " " << month << " " << getFullYear(yy) << endl;
    }

    file.close();
    return 0;
}

// Month names in Malay, as shown in Figure 4.7
string getMonthName(int month)
{
    switch (month)
    {
        case 1:  return "Januari";
        case 2:  return "Februari";
        case 3:  return "Mac";
        case 4:  return "April";
        case 5:  return "Mei";
        case 6:  return "Jun";
        case 7:  return "Julai";
        case 8:  return "Ogos";
        case 9:  return "September";
        case 10: return "Oktober";
        case 11: return "November";
        case 12: return "Disember";
        default: return "Invalid";
    }
}

// odd last digit = male (L), even last digit = female (P)
char getGender(int lastDigit)
{
    if (lastDigit % 2 == 1)
        return 'L';
    else
        return 'P';
}

// The IC only has 2 digits for the year, so the century must be decided.
// A 2 digit year that is not later than the current year belongs to the 2000s, otherwise the 1900s.
int getFullYear(int yy)
{
    time_t now = time(0);
    int currentYear = localtime(&now)->tm_year + 1900;
    int currentYY = currentYear % 100;

    if (yy <= currentYY)
        return 2000 + yy;
    else
        return 1900 + yy;
}

// checks the pattern yymmdd-aa-bbbb (14 characters, digits and two dashes)
bool isValidFormat(const string& ic)
{
    if (ic.length() != 14)
        return false;

    for (size_t i = 0; i < ic.length(); i++)
    {
        if (i == 6 || i == 9)
        {
            if (ic[i] != '-')
                return false;
        }
        else if (!isdigit(static_cast<unsigned char>(ic[i])))
        {
            return false;
        }
    }
    return true;
}
