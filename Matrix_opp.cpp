#include <iostream> //librarys input outout
#include <fstream> // files
#include <iomanip> // for setw
#include <string> // for strings
// #include <vector>

class Matrix { // matrix class
private: 
    int size; // size of the matrix
    int** data; // pointer to a 2D array

public: 
    Matrix(int n) : size(n) { // creates a matrix of size n x n 
        data = new int*[size]; // allocate memory for rows
        for (int i = 0; i < size; ++i) // loops through each row to get the colums
            data[i] = new int[size]; 
    }

    
    // needed becuase we are not using vectors
    ~Matrix() { // destructor to free memory
        for (int i = 0; i < size; ++i) // loops through each row to delete the columns
            delete[] data[i]; // delete each row
        delete[] data; // delete the array of row pointers
    }

    
    // copy constructor
    Matrix(const Matrix& other) : size(other.size) { // creates a new matrix that is a copy of another matrix
        data = new int*[size]; // allocate memory for rows
        for (int i = 0; i < size; ++i) { // loops through each row to get the colums
            data[i] = new int[size]; // allocate memory for columns
            for (int j = 0; j < size; ++j) // loops through each column to copy the values
                data[i][j] = other.data[i][j]; // copy the value from the other matrix
        }
    }

    void set(int row, int col, int value) { // sets the value at a specific row and column
        data[row][col] = value; 
    }

    int get(int row, int col) const { // gets the value at a specific row and column
        return data[row][col];
    }

    void display() const { // displays the matrix
        const int width = 4; // width 
        for (int i = 0; i < size; ++i) { // loops through each row
            for (int j = 0; j < size; ++j)  // loops through each column
                std::cout << std::setw(width) << data[i][j]; // prints the value 
            std::cout << '\n'; //next line
        }
    }

    static std::pair<Matrix*, Matrix*> loadfile(const std::string& filename) { // creates 2 matrices from a file
        std::ifstream infile(filename); // open the file
        if (!infile) { // check if the file opened successfully
            std::cerr << "Error opening file: " << filename << '\n'; 
            exit(1);
        }

        int N; // size of the matrices
        infile >> N; // read the size of the matrices

        Matrix* m1 = new Matrix(N); // create the first matrix
        Matrix* m2 = new Matrix(N); // create the second matrix

        for (int i = 0; i < N; ++i) // loops through each row
            for (int j = 0; j < N; ++j) { // loops through each column
                int val; // temporary variable to hold the value
                infile >> val; // read the value from the file
                m1->set(i, j, val); // set the value in the first matrix
            }

        for (int i = 0; i < N; ++i) // loops through each row
            for (int j = 0; j < N; ++j) { // loops through each column
                int val; // temporary variable to hold the value
                infile >> val; // read the value from the file
                m2->set(i, j, val); // set the value in the second matrix
            }

        infile.close(); // close the file
        return {m1, m2}; // return the two matrices
    }

    // overload operator for +
    Matrix* operator+(const Matrix& other) const { // returntype operator symbol(arguments)
        if (size != other.size) { // check if the sizes of the matrices are the same
            std::cerr << "Matrix sizes do not match!\n"; 
            return nullptr; // returns null
        }

        Matrix* result = new Matrix(size); // create a new matrix to hold the result
        for (int i = 0; i < size; ++i) // loops through each row
            for (int j = 0; j < size; ++j)  // loops through each column
                result->set(i, j, this->get(i, j) + other.get(i, j)); // sets the val of the value at a point in the matrix

        return result;
    }
    
    // overload operator for *
    Matrix* operator*(const Matrix& other) const { // returntype operator symbol(arguments)
        if (size != other.size) { // check if the sizes of the matrices are the same
            std::cerr << "Matrix sizes do not match!\n"; 
            return nullptr; // returns null
        }

        Matrix* result = new Matrix(size); // create a new matrix to hold the result
        for (int i = 0; i < size; ++i) { // loops through each row
            for (int j = 0; j < size; ++j) { // loops through each column
                int sum = 0; // temporary variable to hold the sum
                for (int k = 0; k < size; ++k) // loops through each element in the row and column
                    sum += this->get(i, k) * other.get(k, j); // multiplies value at a point and then adds it to the sum
                result->set(i, j, sum);
            }
        }
        return result;

    }

    void diagsums() const { //defines a diagonal sum function
    int mainSum = 0; //holds main sum value
    int secondarySum = 0; // holds secondary sum value

    for (int i = 0; i < size; ++i) { // loops through each row
        mainSum += data[i][i]; // adds the value at the main diagonal to the main sum
        secondarySum += data[i][size - 1 - i]; // adds the value at the secondary diagonal to the secondary sum
    }

    std::cout << "Main diagonal sum: " << mainSum << '\n'; // print funcitons
    std::cout << "Secondary diagonal sum: " << secondarySum << '\n';
}

// getter for size
int getSize() const {
    return size;
}


};

void swaprows(Matrix m, int r1 = 0, int r2 = 1) { // function to swap rows
    int size = m.getSize(); // gets the size of the matrix

    if (r1 < 0 || r2 < 0 || r1 >= size || r2 >= size) { // checks if the row indices are valid
        std::cerr << "Invalid row indices: " << r1 << ", " << r2 << '\n';
        return;
    }

    for (int j = 0; j < size; ++j) { // loops through each column
        int temp = m.get(r1, j); // stores the value at the first row and current column
        m.set(r1, j, m.get(r2, j)); // sets the value of one row to the other
        m.set(r2, j, temp); // sets the value of the other row to the temp value
    }

    std::cout << "Matrix after swapping rows:\n";
    m.display();
}


void swapcols(Matrix m, int c1 = 0, int c2 = 1) { // function to swap columns
    int size = m.getSize(); // gets the size of the matrix

    if (c1 < 0 || c2 < 0 || c1 >= size || c2 >= size) { // checks if the column indices are valid
        std::cerr << "Invalid column indices: " << c1 << ", " << c2 << '\n';
        return;
    }

    for (int i = 0; i < size; ++i) { // loops through each row
        int temp = m.get(i, c1); // stores the value at the current row and first column
        m.set(i, c1, m.get(i, c2)); // sets the value of one column to the other
        m.set(i, c2, temp); // sets the value of the other column to the temp value
    }

    std::cout << "Matrix after swapping columns:\n";
    m.display();
}

void updatematrix(Matrix m, int row, int col, int newValue = 100) {
    int size = m.getSize(); // gets the size of the matrix

    if (row < 0 || col < 0 || row >= size || col >= size) { // checks if the row and column indices are valid
        std::cerr << "Invalid indices: (" << row << ", " << col << ")\n";
        return;
    }

    m.set(row, col, newValue); // updates the value at the specified row and column

    std::cout << "Matrix after updating:\n";
    m.display();
}
int main() {
    //file
    std::string filename;
    std::cout << "Enter input file name: ";
    std::cin >> filename;
    Matrix* A;
    Matrix* B;
    std::tie(A, B) = Matrix::loadfile(filename);

    // Matrix display
    std::cout << "\nMatrix A:\n";
    A->display();

    std::cout << "\nMatrix B:\n";
    B->display();

    // Matrix add
    Matrix* C = *A + *B;
    if (C) {
        std::cout << "\nMatrix A + B:\n";
        C->display();
        delete C;
    }

    // Matrix multiply
    Matrix* D = *A * *B;
    if (D) {
        std::cout << "\nMatrix A * B:\n";
        D->display();
        delete D;
    }

    // Diagonal sums
    std::cout << "\nDiagonal sums for Matrix A:\n";
    A->diagsums();

    std::cout << "\nDiagonal sums for Matrix B:\n";
    B->diagsums();

    // Row swap
    int r1, r2;
    std::cout << "\nEnter two row indices to swap(0-i): ";
    std::cin >> r1 >> r2;

    char m;
    std::cout << "\nEnter a matrix to swap rows in (A/B): ";
    std::cin >> m;
    m = std::toupper(m);  // normalize input

    if (m == 'A') {
        swaprows(*A, r1, r2);  //pass a copy of Matrix A
    } else if (m == 'B') {
        swaprows(*B, r1, r2);  //pass a copy of Matrix B
    } else {
        std::cerr << "Invalid matrix choice. Please enter A or B.\n";
    }

    // Column swap
    int c1, c2;
    std::cout << "\nEnter two columns indices to swap(0-i): ";
    std::cin >> c1 >> c2;

    char m2;
    std::cout << "\nEnter a matrix to swap columns in (A/B): ";
    std::cin >> m2;
    m2 = std::toupper(m2);  // normalize input

    if (m2 == 'A') {
        swapcols(*A, c1, c2);  //pass a copy of Matrix A
    } else if (m2 == 'B') {
        swapcols(*B, c1, c2);  //pass a copy of Matrix B
    } else {
        std::cerr << "Invalid matrix choice. Please enter A or B.\n";
    }

    // Update matrix
    int row, col, value;
    std::cout << "\nEnter row, column, and new value: ";
    std::cin >> row >> col >> value;

    char m3;
    std::cout << "Choose matrix to update (A/B): ";
    std::cin >> m3;
    m3 = std::toupper(m3);

    if (m3 == 'A') {
        updatematrix(*A, row, col, value);
    } else if (m3 == 'B') {
        updatematrix(*B, row, col, value);
    } else {
        std::cerr << "Invalid matrix choice.\n";
    }

    delete A;
    delete B;

    return 0;
}