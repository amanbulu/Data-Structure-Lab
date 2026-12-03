//LAB 5

//ADIB ASHMAN BIN HAMIDI A25CS0172
//MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092

// program 2.30
// subject2.cpp - function that return a class

#include <iostream>
#include <string>
using namespace std;

class subject {
private:
    string subjectName;
    string kod;
    int credit;

public:
    subject(string a = "Unknown",
            string b = "Unknown",
            int x = 3) {
        subjectName = a;
        kod = b;
        credit = x;
    }

     ~subject() {
        cout << "DESTROY OBJECT" << endl;
    }

    void getDetail() {
        cout << "Subject Name: " << subjectName << endl;
        cout << "Subject Code: " << kod << endl;
        cout << "Credit Hours: " << credit << endl;
    }

    void changeDetail(string a, string b, int x) {
        subjectName = a;
        kod = b;
        credit = x;
    }
};

subject changeSubject() {
    subject s;


    cout << "Get new information for the subject." << endl;
    cout << "Insert new subject name: Mathematics" << endl;

    s.changeDetail("Mathematics", "SCSM1013", 3);

    cout << "Insert new subject code: SCSM1013" << endl;

    return s;
}

int main() {
    subject s1("Struktur Data C++", "SCSJ2013", 3);

    s1.getDetail();

    subject s2 = changeSubject();

    cout << "\nSubject information after return to main():" << endl;
    s2.getDetail();

    return 0;
}