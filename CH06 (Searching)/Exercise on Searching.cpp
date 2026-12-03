#include <iostream>
#include <cstring>
#include <cstdio>

using namespace std;

class Person
{
public:
    int key;
    char name[30];
    char uta[30];

public:
    Person()
    {
        key = 0;
        strcpy(name, "");
        strcpy(uta, "");
    }
    Person(int key, const char name[], const char uta[])
    {
        this->key = key;
        strcpy(this->name, name);
        strcpy(this->uta, uta);
    }
};

/************** Function prototypes **************/
void display_array(Person list[], int size, const char title[]);
void QuickSort(Person list[], int first, int last);
int Divider(Person T[], int first, int last);
int SeqSearch(int key, Person list[], int size);
int Binary_Search(int key, Person list[], int size);
void pause_screen();

/*************************************************/
const int COUNT = 14;

int main(void)
{
    Person T[COUNT] = {
        Person(21, "Utada", "ichi"),
        Person(61, "Hikaru", "ni"),
        Person(11, "Ito", "san"),
        Person(31, "Yuna", "shi"),
        Person(79, "Hamasaki", "yon"),
        Person(83, "Ayumi", "go"),
        Person(68, "Koda", "roku"),
        Person(78, "Kumi", "shichi"),
        Person(96, "Namie", "nana"),
        Person(87, "Amuro", "hachi"),
        Person(57, "Otsuka", "ku"),
        Person(88, "Ai", "kyu"),
        Person(69, "Kaoru", "jyuu"),
        Person(49, "Amand", "jyuichi")
    };

    display_array(T, COUNT, "Original Array:");
    pause_screen();

    /*********** SORT ***********************/
    cout << "****** SORTING**********\n\n";
    QuickSort(T, 0, COUNT - 1);

    display_array(T, COUNT, "Sorted Array (Descending):");
    pause_screen();

    /*********** Search *********************/
    cout << "****** SEARCHING **********\n\n";
    int key; 
    int index; 

    cout << "Enter search key: ";
    cin >> key;

    index = Binary_Search(key, T, COUNT);

    cout << "\n\nSearch result:\n";
    cout << "\tIndex element: " << index << endl;

    if (index > -1)
    {
        cout << "\tKey: " << T[index].key << endl;
        cout << "\tName: " << T[index].name << endl;
        cout << "\tTitle: " << T[index].uta << endl;
    }
    else
    {
        cout << "\tRecord not found!!!" << endl;
    }

    pause_screen();
    return 0;
}

/*******************************************************
 Function: display_array
 Description: Print object Person from array
********************************************************/
void display_array(Person list[], int size, const char title[])
{
    int i;
    cout << title << endl << endl;
    cout << " Key \t Name \t\t Title \n";
    cout << "-----\t --------\t------- \n";

    for (i = 0; i < size; i++)
    {
        cout << list[i].key << "\t" << list[i].name
             << "\t\t" << list[i].uta << "\n";
    }
    cout << endl;
}

/*******************************************************
 Function: QuickSort
 Description: Execute Quick Sort Algorithm
********************************************************/
void QuickSort(Person list[], int first, int last)
{
    int cut;
    if (first < last)
    {
        cut = Divider(list, first, last);
        QuickSort(list, first, cut);
        QuickSort(list, cut + 1, last);
    }
}

int Divider(Person T[], int first, int last)
{
    int pivot;
    int loop, divide, frombottom, fromtop;
    Person temp;

    pivot = T[first].key;
    frombottom = first; 
    fromtop = last;
    loop = 1;

    while (loop)
    {
        while (T[fromtop].key < pivot) 
        {
            fromtop--;
        }

        while (T[frombottom].key > pivot) 
        {
            frombottom++;
        }

        if (frombottom < fromtop)
        {
            temp = T[frombottom];
            T[frombottom] = T[fromtop];
            T[fromtop] = temp;
        }
        else
        {
            loop = 0;
            divide = fromtop;
        }
    }
    return divide;
}

/*******************************************************
 Function: SeqSearch
 Description: Execute Sequential Search Process
              (Modified for Descending Order)
********************************************************/
int SeqSearch(int key, Person list[], int size)
{
    int i;
    for (i = 0; i < size; i++)
    {
        if (key == list[i].key)
            return i;
        

        if (key > list[i].key) 
            return -1; 
    }
    return -1;
}

/*******************************************************
 Function: Binary_Search
 Description: Execute Binary Search Process
              (Modified for Descending Order)
********************************************************/
int Binary_Search(int key, Person list[], int size)
{
    int left = 0;
    int right = size - 1;

    while (left <= right)
    {
        int middle = left + (right - left) / 2;

        if (list[middle].key == key)
            return middle;

        if (list[middle].key < key)
            right = middle - 1;
    
        else
            left = middle + 1;
    }
    return -1;
}

/*******************************************************
 Function: pause_screen
 Description: pausing the screen for a while to view output
********************************************************/
void pause_screen()
{
    cout << "\n\nPress Enter to continue...\n";
    cin.ignore(); 
    cin.get();    
}