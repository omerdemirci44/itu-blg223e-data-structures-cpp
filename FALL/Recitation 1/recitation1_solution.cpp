// BLG 223E - Data Structures
// Recitation 1 - Complete Solution (Pointers/References, Arrays, 2D Arrays, Passing Styles, Templates)
// ----------------------------------------------------------------------------------
// This program demonstrates the exact tasks described in the Recitation 1 handout:
// 1) Pointers vs References (initialization, addresses, NULL pointer, dynamic allocation)
// 2) Arrays (fixed-size, pointer indexing, unconventional indexing, dynamic array with new/delete[])
// 3) 2D Arrays (fixed-size 5x2 and dynamically allocated row x column, with full deallocation)
// 4) Passing by value vs reference vs pointer (swap examples)
// 5) Template function: get_Min for int/double/char
//
// Build:  g++ -std=c++11 recitation1_solution.cpp -o recit1
// Run:    ./recit1
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

// ---- Prototypes ----
void pointer_and_reference_demo();
void array_demo();
void pointer_arithmetic_demo();
void fixed_2d_array_demo();
void dynamic_2d_array_demo();
void pass_by_value(int a, int b);
void pass_by_reference(int& a, int& b);
void pass_by_pointer(int* a, int* b);
void pass_by_demo();

template <typename T>
T get_Min(T x, T y);

int main(){
    srand(static_cast<unsigned>(time(NULL)));
    cout << "=== Recitation 1: Full Demonstration ===\n\n";

    pointer_and_reference_demo();
    pointer_arithmetic_demo();     // extra: illustrates pre/post increment on pointers
    array_demo();
    fixed_2d_array_demo();
    dynamic_2d_array_demo();
    pass_by_demo();

    cout << "\n=== Template get_Min<T> Demonstration ===\n";
    cout << "get_Min<int>(2, 9)     = " << get_Min<int>(2, 9) << "\n";
    cout << "get_Min<double>(13.6,6.3) = " << get_Min<double>(13.6, 6.3) << "\n";
    cout << "get_Min<char>('u','s')   = " << get_Min<char>('u','s') << "\n";

    cout << "\nDone.\n";
    return EXIT_SUCCESS;
}

// ----------------------------------------------------------------------------------
// 1) Pointers & References
// ----------------------------------------------------------------------------------
void pointer_and_reference_demo(){
    cout << ">>> 1) Pointers & References\n";

    // a) Initialize an integer x = 3
    int x = 3;

    // b) Initialize a pointer ptr to x (store x's address) and a reference ref to x
    int* ptr = &x;
    int& ref = x;  // reference is an alias, same storage as x

    // c) Reassign pointer's *value* (i.e., write to x via pointer) to 15
    *ptr = 15;
    // Note: references cannot be reseated to refer to another object.

    // d) Print variable values and memory addresses
    cout << "x   = " << x   << " at &x   = " << &x   << "\n";
    cout << "ptr = " << ptr << "  *ptr   = " << *ptr << "\n";
    cout << "ref = " << ref << " at &ref = " << &ref << " (same as &x)\n";

    // e) Show that pointer can be NULL while reference cannot
    int* nullPtr = NULL;   // legal
    cout << "nullPtr = " << nullPtr << " (reference cannot be NULL)\n";

    // f) Initialize a double pointer ptr2 with new
    double* ptr2 = new double;   // dynamically allocated 1 double
    // g) Print ptr2 and ptr2+1 (addresses differ by sizeof(double))
    cout << "ptr2 = " << ptr2 << ", ptr2+1 = " << (ptr2+1) << "\n";
    // h) Assign *ptr2 = 100
    *ptr2 = 100.0;
    // i) Print (*ptr2 + 1)
    cout << "(*ptr2 + 1) = " << (*ptr2 + 1.0) << "\n";
    // j) Deallocate ptr2
    delete ptr2;

    cout << "\n";
}

// ----------------------------------------------------------------------------------
// Extra: Pointer arithmetic demo (pre/post increment) consistent with in-class example
// ----------------------------------------------------------------------------------
void pointer_arithmetic_demo(){
    cout << ">>> Extra) Pointer Arithmetic Demo\n";
    int array[4] = {1, 2, 3, 4};
    int* p = array;  // array decays to pointer to first element

    cout << "p (address)       = " << p << "\n";
    cout << "*p (first value)  = " << *p << "\n";

    int a = *++p; // pre-increment pointer, then dereference -> array[1]
    cout << "a (after *++p)    = " << a << " ; p now points to array[1]\n";

    cout << "*p++ (post-inc)   = " << *p++ << " ; returns current *p then moves p to next\n";
    cout << "*p (now)          = " << *p << " ; now points to array[2]\n";

    (*p)++; // increment the value at p (array[2] becomes 4)
    cout << "array after (*p)++: ";
    for(int i=0;i<4;i++) cout << array[i] << (i+1<4?' ':'\n');

    cout << "\n";
}

// ----------------------------------------------------------------------------------
// 2) Arrays + dynamic array with new/delete[]
// ----------------------------------------------------------------------------------
void array_demo(){
    cout << ">>> 2) Arrays\n";

    // Fixed-size arrays (with and without explicit size)
    int arr[5] = {10, 2, 3, 4, 5};
    int arr2[] = {1, 2, 3, 4, 5};

    // Pointer to arr
    int* ptr = arr;

    cout << "Address of arr (using &arr): " << &arr << "\n";
    cout << "Address of arr (using ptr) : " << ptr  << "\n\n";

    // Print elements via pointer arithmetic (no indexing on arr)
    cout << "arr via pointer arithmetic:\n";
    cout << "*(ptr+0)=" << *(ptr+0) << "  *(ptr+1)=" << *(ptr+1)
         << "  *(ptr+2)=" << *(ptr+2) << "  *(ptr+3)=" << *(ptr+3)
         << "  *(ptr+4)=" << *(ptr+4) << "\n\n";

    // Unconventional syntax (a[b] == b[a]) – educational only
    cout << "Unconventional indexing (do NOT use in assignments):\n";
    cout << "0[ptr]=" << 0[ptr] << "  1[ptr]=" << 1[ptr]
         << "  2[ptr]=" << 2[ptr] << "  3[ptr]=" << 3[ptr]
         << "  4[ptr]=" << 4[ptr] << "\n\n";

    // Traverse using pointer indexing
    cout << "Traverse arr using ptr[i]: ";
    for(int i=0;i<5;i++) cout << ptr[i] << (i+1<5?' ':'\n');

    // Dynamic array of 10 ints; fill with 10..1 and print
    int* dyn = new int[10];
    for(int i=0;i<10;i++) dyn[i] = 10 - i;

    cout << "Dynamic array (10..1): ";
    for(int i=0;i<10;i++) cout << dyn[i] << (i+1<10?' ':'\n');

    delete[] dyn;
    cout << "\n";
}

// ----------------------------------------------------------------------------------
// 2D arrays
// ----------------------------------------------------------------------------------
void fixed_2d_array_demo(){
    cout << ">>> 3) Fixed-size 2D Array (5x2)\n";
    int A[5][2] = {
        {1,5},
        {3,2},
        {7,4},
        {2,9},
        {6,3}
    };

    // Print with nested loops
    for(int i=0;i<5;i++){
        for(int j=0;j<2;j++) cout << setw(3) << A[i][j];
        cout << "\n";
    }

    // Pointer to "array of 2 ints" to print rows
    int (*rowPtr)[2];
    for(int i=0;i<5;i++){
        rowPtr = &A[i];
        cout << "Row " << i << ": ";
        for(int j=0;j<2;j++) cout << setw(3) << *(*rowPtr + j);
        cout << "\n";
    }
    cout << "\n";
}

void dynamic_2d_array_demo(){
    cout << ">>> 4) Dynamic 2D Array (row x col), with full deallocation\n";
    int row, col;
    cout << "Enter <row> <col>: ";
    if(!(cin >> row >> col)){
        cout << "Invalid input. Using 3x4.\n";
        cin.clear(); cin.ignore(1<<20, '\n');
        row = 3; col = 4;
    }
    if(row<=0) row=3;
    if(col<=0) col=4;

    // Allocate "array of pointers to row int arrays"
    int** M = new int*[row];
    for(int i=0;i<row;i++){
        M[i] = new int[col];
    }

    // Fill with random 0..9 and print
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++){
            M[i][j] = rand()%10;
        }
    }

    cout << "Matrix:\n";
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++) cout << setw(3) << M[i][j];
        cout << "\n";
    }

    // Deallocate: delete[] each row, then delete[] the row-pointer array
    for(int i=0;i<row;i++) delete[] M[i];
    delete[] M;
    cout << "(memory freed)\n\n";
}

// ----------------------------------------------------------------------------------
// 3) Passing by value vs reference vs pointer (swap demonstration)
// ----------------------------------------------------------------------------------
void pass_by_demo(){
    cout << ">>> 5) Passing Styles (swap x,y)\n";
    int x=3, y=5;

    pass_by_value(x,y);
    cout << "Outside pass_by_value   => x=" << x << " y=" << y << "\n";

    pass_by_reference(x,y);
    cout << "Outside pass_by_reference=> x=" << x << " y=" << y << "\n";

    pass_by_pointer(&x,&y);
    cout << "Outside pass_by_pointer => x=" << x << " y=" << y << "\n\n";
}

void pass_by_value(int a, int b){
    int tmp=b; b=a; a=tmp;
    cout << "Inside pass_by_value    => x=" << a << " y=" << b << "\n";
}

void pass_by_reference(int& a, int& b){
    int tmp=b; b=a; a=tmp;
    cout << "Inside pass_by_reference=> x=" << a << " y=" << b << "\n";
}

void pass_by_pointer(int* a, int* b){
    int tmp=*a; *a=*b; *b=tmp;
    cout << "Inside pass_by_pointer  => x=" << *a << " y=" << *b << "\n";
}

// ----------------------------------------------------------------------------------
// 4) Template function
// ----------------------------------------------------------------------------------
template <typename T>
T get_Min(T x, T y){
    return (x < y) ? x : y;
}
