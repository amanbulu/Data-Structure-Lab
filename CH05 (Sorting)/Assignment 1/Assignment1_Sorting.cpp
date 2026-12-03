/*
 * ASSIGNMENT 1 (SORTING)
 * Student Results Manager and Comparison of Six Sorting Algorithms
 *
 * Group members:
 *   MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI    A25CS0092
 *   ADIB ASHMAN BIN HAMIDI                  A25CS0172
 *
 * What the program does
 *   Part A : Student class, 40 element array of Student objects, data read from Marks.txt
 *   Part B : six sorting algorithms (Bubble, Improved Bubble, Insertion, Selection,
 *            Merge, Quick) selected from a menu, ascending or descending by total mark
 *   Part C : option 7 of the menu runs the timing and counting experiment
 *            (10, 20 and 40 records x random, ascending, descending input)
 *            and also writes the results to Results.csv
 *
 * Compile : g++ -std=c++17 -O2 Assignment1_Sorting.cpp -o sorting
 * Run     : ./sorting        (Marks.txt should be in the same folder)
 */

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <chrono>
#include <limits>

using namespace std;

const int MAX_STUDENTS = 40;

// ======================================================================
// PART A : Student class
// ======================================================================
class Student
{
private:
    string studentName;
    string matrixNumber;
    float courseworkMark;   // out of 70
    float finalexamMark;    // out of 30

public:
    // Default arguments let the same constructor create the empty
    // elements of the Student array[40] and the real records read from file.
    Student(string name = "", string matrix = "", float coursework = 0.0f, float finalexam = 0.0f)
    {
        studentName = name;
        matrixNumber = matrix;
        courseworkMark = coursework;
        finalexamMark = finalexam;
    }

    float getTotalMark() const
    {
        return courseworkMark + finalexamMark;
    }

    string getGrade() const
    {
        // A (75-100), B (65-<75), C (55-<65), D (45-<55), E (0-<45)
        // A tiny tolerance protects marks such as 65.0 from float rounding error.
        const float EPS = 0.0001f;
        float total = getTotalMark();

        if (total >= 75.0f - EPS) return "A";
        if (total >= 65.0f - EPS) return "B";
        if (total >= 55.0f - EPS) return "C";
        if (total >= 45.0f - EPS) return "D";
        return "E";
    }

    void printResult() const
    {
        cout << left << setw(14) << studentName
             << setw(12) << matrixNumber
             << right << fixed << setprecision(1) << setw(8) << getTotalMark()
             << "    " << getGrade() << endl;
    }

    ~Student()
    {
        // nothing to release: the object only holds strings and floats
    }
};

// ======================================================================
// Counters used to measure the work done by each algorithm
//   comparisons : number of times two total marks are compared
//   swaps       : number of times two records exchange places
//   moves       : number of single record assignments (shifts and copies),
//                 used by Insertion Sort and Merge Sort
// ======================================================================
struct Counters
{
    long long comparisons = 0;
    long long swaps = 0;
    long long moves = 0;
};

// true if record a must be placed strictly before record b
inline bool before(const Student &a, const Student &b, bool asc, Counters &c)
{
    c.comparisons++;
    return asc ? (a.getTotalMark() < b.getTotalMark())
               : (a.getTotalMark() > b.getTotalMark());
}

inline void swapStudents(Student &a, Student &b, Counters &c)
{
    Student temp = a;
    a = b;
    b = temp;
    c.swaps++;
}

// ======================================================================
// PART B : the six sorting algorithms (sorted by total mark)
// ======================================================================

// 1. Bubble Sort : always makes n-1 passes
void bubbleSort(Student arr[], int n, bool asc, Counters &c)
{
    for (int pass = 0; pass < n - 1; pass++)
    {
        for (int j = 0; j < n - 1 - pass; j++)
        {
            if (before(arr[j + 1], arr[j], asc, c))
                swapStudents(arr[j], arr[j + 1], c);
        }
    }
}

// 2. Improved Bubble Sort : stops as soon as a whole pass makes no swap
void improvedBubbleSort(Student arr[], int n, bool asc, Counters &c)
{
    for (int pass = 0; pass < n - 1; pass++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++)
        {
            if (before(arr[j + 1], arr[j], asc, c))
            {
                swapStudents(arr[j], arr[j + 1], c);
                swapped = true;
            }
        }
        if (!swapped)
            break;              // early termination
    }
}

// 3. Insertion Sort
void insertionSort(Student arr[], int n, bool asc, Counters &c)
{
    for (int i = 1; i < n; i++)
    {
        Student key = arr[i];
        c.moves++;                              // copy the key out
        int j = i - 1;
        while (j >= 0 && before(key, arr[j], asc, c))
        {
            arr[j + 1] = arr[j];                // shift one place
            c.moves++;
            j--;
        }
        arr[j + 1] = key;                       // put the key in
        c.moves++;
    }
}

// 4. Selection Sort
void selectionSort(Student arr[], int n, bool asc, Counters &c)
{
    for (int i = 0; i < n - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < n; j++)
        {
            if (before(arr[j], arr[best], asc, c))
                best = j;
        }
        if (best != i)
            swapStudents(arr[i], arr[best], c);
    }
}

// 5. Merge Sort (recursive)
void mergeHalves(Student arr[], Student temp[], int first, int mid, int last, bool asc, Counters &c)
{
    int i = first;          // index in the left half
    int j = mid + 1;        // index in the right half
    int k = first;          // index in temp

    while (i <= mid && j <= last)
    {
        // take from the right half only if it is strictly before the left one (keeps the sort stable)
        if (before(arr[j], arr[i], asc, c))
            temp[k++] = arr[j++];
        else
            temp[k++] = arr[i++];
        c.moves++;
    }
    while (i <= mid)
    {
        temp[k++] = arr[i++];
        c.moves++;
    }
    while (j <= last)
    {
        temp[k++] = arr[j++];
        c.moves++;
    }
    for (k = first; k <= last; k++)             // copy back
    {
        arr[k] = temp[k];
        c.moves++;
    }
}

void mergeSortRec(Student arr[], Student temp[], int first, int last, bool asc, Counters &c)
{
    if (first < last)                           // base case: 0 or 1 element is already sorted
    {
        int mid = (first + last) / 2;
        mergeSortRec(arr, temp, first, mid, asc, c);        // sort left half
        mergeSortRec(arr, temp, mid + 1, last, asc, c);     // sort right half
        mergeHalves(arr, temp, first, mid, last, asc, c);   // combine
    }
}

void mergeSort(Student arr[], int n, bool asc, Counters &c)
{
    static Student temp[MAX_STUDENTS];          // the extra array that Merge Sort needs
    mergeSortRec(arr, temp, 0, n - 1, asc, c);
}

// 6. Quick Sort (recursive)
//    The partition follows Program 5.15 of the module (pivot = first element, bottom and top
//    pointers moving towards each other). After each swap both pointers move on, so the
//    function also works when two students have the same total mark.
enum PivotMode { PIVOT_FIRST, PIVOT_MEDIAN3 };

int partitionRecords(Student arr[], int first, int last, bool asc, Counters &c)
{
    Student pivot = arr[first];
    int bottom = first;
    int top = last;

    while (true)
    {
        while (before(pivot, arr[top], asc, c))         // arr[top] belongs after the pivot
            top--;
        while (before(arr[bottom], pivot, asc, c))      // arr[bottom] belongs before the pivot
            bottom++;

        if (bottom < top)
        {
            swapStudents(arr[bottom], arr[top], c);
            bottom++;
            top--;
        }
        else
            return top;                                 // cut point
    }
}

// moves the median of arr[first], arr[mid], arr[last] to arr[first] so it becomes the pivot
void medianOfThreeToFirst(Student arr[], int first, int last, bool asc, Counters &c)
{
    int mid = (first + last) / 2;
    int med;

    if (before(arr[first], arr[mid], asc, c))
    {
        if (before(arr[mid], arr[last], asc, c))        med = mid;
        else if (before(arr[first], arr[last], asc, c)) med = last;
        else                                            med = first;
    }
    else
    {
        if (before(arr[first], arr[last], asc, c))      med = first;
        else if (before(arr[mid], arr[last], asc, c))   med = last;
        else                                            med = mid;
    }
    if (med != first)
        swapStudents(arr[first], arr[med], c);
}

void quickSortRec(Student arr[], int first, int last, bool asc, Counters &c, PivotMode mode)
{
    if (first < last)
    {
        if (mode == PIVOT_MEDIAN3)
            medianOfThreeToFirst(arr, first, last, asc, c);

        int cut = partitionRecords(arr, first, last, asc, c);
        quickSortRec(arr, first, cut, asc, c, mode);        // left part
        quickSortRec(arr, cut + 1, last, asc, c, mode);     // right part
    }
}

void quickSort(Student arr[], int n, bool asc, Counters &c)
{
    quickSortRec(arr, 0, n - 1, asc, c, PIVOT_FIRST);
}

// extra version used only in Part C to show the effect of pivot selection
void quickSortMedian3(Student arr[], int n, bool asc, Counters &c)
{
    quickSortRec(arr, 0, n - 1, asc, c, PIVOT_MEDIAN3);
}

// ======================================================================
// Helper functions
// ======================================================================
typedef void (*SortFunction)(Student[], int, bool, Counters &);

struct SortInfo
{
    const char *name;
    SortFunction run;
};

const int MENU_ALGORITHMS = 6;      // the six algorithms of the menu
const int TEST_ALGORITHMS = 7;      // six algorithms + Quick Sort with median of three pivot

const SortInfo ALGORITHMS[TEST_ALGORITHMS] = {
    {"Bubble Sort",               bubbleSort},
    {"Improved Bubble Sort",      improvedBubbleSort},
    {"Insertion Sort",            insertionSort},
    {"Selection Sort",            selectionSort},
    {"Merge Sort",                mergeSort},
    {"Quick Sort",                quickSort},
    {"Quick Sort (median of 3)",  quickSortMedian3}
};

// reads at most MAX_STUDENTS records from the text file, returns the number of records read
int loadStudents(const string &fileName, Student students[])
{
    ifstream inFile(fileName.c_str());
    if (!inFile)
        return -1;

    string name, matrix;
    float coursework, finalexam;
    int count = 0;

    while (count < MAX_STUDENTS && inFile >> name >> matrix >> coursework >> finalexam)
    {
        if (coursework < 0 || coursework > 70 || finalexam < 0 || finalexam > 30)
        {
            cout << "Warning: marks of " << name << " are out of range, record skipped." << endl;
            continue;
        }
        students[count] = Student(name, matrix, coursework, finalexam);
        count++;
    }
    inFile.close();
    return count;
}

void displayRecords(const string &title, const Student students[], int n)
{
    cout << endl << "--- " << title << " ---" << endl;
    cout << left << setw(5) << "No." << setw(14) << "Name" << setw(12) << "Matrix No."
         << right << setw(8) << "Total" << "    Grade" << endl;
    cout << string(49, '-') << endl;
    for (int i = 0; i < n; i++)
    {
        cout << left << setw(5) << (i + 1);
        students[i].printResult();
    }
    cout << string(49, '-') << endl;
}

bool isSorted(const Student arr[], int n, bool asc)
{
    for (int i = 0; i + 1 < n; i++)
    {
        if (asc && arr[i].getTotalMark() > arr[i + 1].getTotalMark()) return false;
        if (!asc && arr[i].getTotalMark() < arr[i + 1].getTotalMark()) return false;
    }
    return true;
}

void copyRecords(const Student from[], Student to[], int n)
{
    for (int i = 0; i < n; i++)
        to[i] = from[i];
}

void showMenu()
{
    cout << endl << "==========================================" << endl;
    cout << "   STUDENT RESULTS : SORTING ALGORITHMS" << endl;
    cout << "==========================================" << endl;
    cout << "1. Bubble Sort" << endl;
    cout << "2. Improved Bubble Sort" << endl;
    cout << "3. Insertion Sort" << endl;
    cout << "4. Selection Sort" << endl;
    cout << "5. Merge Sort" << endl;
    cout << "6. Quick Sort" << endl;
    cout << "7. Run performance analysis (Part C)" << endl;
    cout << "0. Exit" << endl;
    cout << "Enter your choice: ";
}

// ======================================================================
// PART C : timing and counting experiment
// ======================================================================
typedef chrono::steady_clock Clock;
volatile float sink = 0;                // stops the compiler from removing the sorting work

const int TRIALS = 9;                   // number of trials per algorithm and dataset
const int RUNS_PER_TRIAL = 2000;        // timed runs in one trial
const int WARMUP = 300;                 // untimed runs before measuring

// Time (microseconds) of one sort of data[0..n-1].
// The test is split into TRIALS trials. The average of RUNS_PER_TRIAL runs is calculated for each
// trial and the MEDIAN of these trial averages is returned. This keeps the result stable when the
// operating system interrupts the program during a few of the trials.
double averageTime(SortFunction sortFn, const Student data[], int n, bool asc,
                   Counters &counts, bool &sortedOK, double &trialMin, double &trialMax)
{
    Student work[MAX_STUDENTS];
    Counters ignore;

    for (int w = 0; w < WARMUP; w++)
    {
        copyRecords(data, work, n);
        ignore = Counters();
        sortFn(work, n, asc, ignore);
    }

    double trialAverage[TRIALS];
    for (int t = 0; t < TRIALS; t++)
    {
        double totalMicro = 0.0;
        for (int r = 0; r < RUNS_PER_TRIAL; r++)
        {
            copyRecords(data, work, n);             // the copy is not timed
            Counters c;

            Clock::time_point t0 = Clock::now();
            sortFn(work, n, asc, c);
            Clock::time_point t1 = Clock::now();

            totalMicro += chrono::duration<double, micro>(t1 - t0).count();
            sink = sink + work[0].getTotalMark();
            if (t == 0 && r == 0)
            {
                counts = c;                         // the counts are the same in every run
                sortedOK = isSorted(work, n, asc);
            }
        }
        trialAverage[t] = totalMicro / RUNS_PER_TRIAL;
    }

    // sort the trial averages (simple insertion sort) to find the median, minimum and maximum
    for (int i = 1; i < TRIALS; i++)
    {
        double key = trialAverage[i];
        int j = i - 1;
        while (j >= 0 && trialAverage[j] > key)
        {
            trialAverage[j + 1] = trialAverage[j];
            j--;
        }
        trialAverage[j + 1] = key;
    }
    trialMin = trialAverage[0];
    trialMax = trialAverage[TRIALS - 1];
    return trialAverage[TRIALS / 2];
}

// cost of calling the clock twice with nothing in between (microseconds)
double clockOverhead()
{
    const int LOOPS = 200000;
    double total = 0.0;
    for (int i = 0; i < LOOPS; i++)
    {
        Clock::time_point t0 = Clock::now();
        Clock::time_point t1 = Clock::now();
        total += chrono::duration<double, micro>(t1 - t0).count();
    }
    return total / LOOPS;
}

void runPartC(const Student original[], int count)
{
    const int sizes[3] = {10, 20, 40};
    const char *arrangementNames[3] = {"Random order", "Already sorted (ascending)", "Reverse sorted (descending)"};

    ofstream csv("Results.csv");
    csv << "Size,Arrangement,Algorithm,TimeMicroseconds,TrialMin,TrialMax,Comparisons,Swaps,Moves" << endl;

    cout << endl << "PART C : TIME COMPLEXITY AND EFFICIENCY ANALYSIS" << endl;
    cout << "Every test sorts ASCENDING by total mark. Each test has " << TRIALS << " trials of "
         << RUNS_PER_TRIAL << " runs (after " << WARMUP << " warm-up runs)." << endl;
    cout << "Time (us) = median of the trial averages, in microseconds." << endl;
    cout << fixed << setprecision(4);
    cout << "Clock overhead (two calls of steady_clock::now): " << clockOverhead() << " microseconds" << endl;

    for (int s = 0; s < 3; s++)
    {
        int n = sizes[s] < count ? sizes[s] : count;

        for (int a = 0; a < 3; a++)
        {
            // build the dataset: random = file order, ascending / descending = sorted copies
            Student data[MAX_STUDENTS];
            copyRecords(original, data, n);
            Counters ignore;
            if (a == 1) insertionSort(data, n, true, ignore);
            if (a == 2) insertionSort(data, n, false, ignore);

            cout << endl << "n = " << n << " records, " << arrangementNames[a] << endl;
            cout << left << setw(26) << "Algorithm" << right << setw(14) << "Time (us)"
                 << setw(14) << "Comparisons" << setw(10) << "Swaps" << setw(10) << "Moves"
                 << setw(8) << "Sorted" << endl;
            cout << string(82, '-') << endl;

            for (int k = 0; k < TEST_ALGORITHMS; k++)
            {
                Counters counts;
                bool ok = false;
                double tMin = 0.0, tMax = 0.0;
                double t = averageTime(ALGORITHMS[k].run, data, n, true, counts, ok, tMin, tMax);

                cout << left << setw(26) << ALGORITHMS[k].name << right
                     << setw(14) << fixed << setprecision(4) << t
                     << setw(14) << counts.comparisons
                     << setw(10) << counts.swaps
                     << setw(10) << counts.moves
                     << setw(8) << (ok ? "yes" : "NO") << endl;

                csv << n << "," << arrangementNames[a] << "," << ALGORITHMS[k].name << ","
                    << fixed << setprecision(4) << t << "," << tMin << "," << tMax << ","
                    << counts.comparisons << "," << counts.swaps << "," << counts.moves << endl;
            }
        }
    }
    csv.close();
    cout << endl << "Results were also saved to Results.csv" << endl;
}

// ======================================================================
// main
// ======================================================================
int main()
{
    Student originalData[MAX_STUDENTS];     // the original input, never modified by a sort
    Student workData[MAX_STUDENTS];         // a fresh copy of the original for every sort

    int count = loadStudents("Marks.txt", originalData);
    if (count < 0)
    {
        cout << "Error: cannot open Marks.txt. Put it in the same folder as the program." << endl;
        return 1;
    }
    if (count == 0)
    {
        cout << "Error: Marks.txt has no valid student records." << endl;
        return 1;
    }
    cout << count << " student records loaded from Marks.txt" << endl;

    int choice;
    do
    {
        showMenu();
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number from the menu." << endl;
            choice = -1;
            continue;
        }

        if (choice >= 1 && choice <= MENU_ALGORITHMS)
        {
            int orderChoice = 0;
            while (orderChoice != 1 && orderChoice != 2)
            {
                cout << endl << "1. Ascending Order" << endl << "2. Descending Order" << endl;
                cout << "Select the order: ";
                if (!(cin >> orderChoice))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    orderChoice = 0;
                }
                if (orderChoice != 1 && orderChoice != 2)
                    cout << "Invalid choice. Enter 1 or 2." << endl;
            }
            bool asc = (orderChoice == 1);

            // every algorithm starts from the same original data
            copyRecords(originalData, workData, count);
            displayRecords("BEFORE SORTING", workData, count);

            Counters c;
            Clock::time_point t0 = Clock::now();
            ALGORITHMS[choice - 1].run(workData, count, asc, c);
            Clock::time_point t1 = Clock::now();
            double micro = chrono::duration<double, std::micro>(t1 - t0).count();

            displayRecords(string("AFTER SORTING (") + (asc ? "Ascending" : "Descending") + ")", workData, count);

            cout << endl << "Algorithm   : " << ALGORITHMS[choice - 1].name << endl;
            cout << "Order       : " << (asc ? "Ascending" : "Descending") << " by total mark" << endl;
            cout << "Comparisons : " << c.comparisons << endl;
            cout << "Swaps       : " << c.swaps << "     Moves : " << c.moves << endl;
            cout << "Time (one run) : " << fixed << setprecision(3) << micro << " microseconds" << endl;
            cout << "Check       : " << (isSorted(workData, count, asc) ? "records are correctly sorted" : "SORTING ERROR") << endl;
        }
        else if (choice == 7)
        {
            runPartC(originalData, count);
        }
        else if (choice != 0)
        {
            cout << "Invalid choice. Please select 0 to 7." << endl;
        }
    } while (choice != 0);

    cout << "Program ended. Thank you." << endl;
    return 0;
}
