#include <iostream>
using namespace std;

struct MatrixNode {
    int row, col, value;
    MatrixNode *right, *down;
};

class Matrix {
private:
    MatrixNode *header, *dimension;

    // Nodes that can be reused.
    struct AvailableList {
        MatrixNode* first = nullptr;
        ~AvailableList() {
            while (first != nullptr) {
                MatrixNode* p = first;
                first = first->right;
                delete p;
            }
        }
    };
    static AvailableList available;

    static MatrixNode* GetNode(int r, int c, int v) {
        MatrixNode* p = available.first;
        if (p == nullptr)
            p = new MatrixNode;
        else
            available.first = p->right;
        p->row = r;
        p->col = c;
        p->value = v;
        p->right = p->down = nullptr;
        return p;
    }

    static void ReturnNode(MatrixNode* p) {
        p->right = available.first;
        p->down = nullptr;
        available.first = p;
    }

    int Rows() const { return dimension->row; }
    int Cols() const { return dimension->col; }

    void Clear() {
        MatrixNode* p = header->right;
        while (p != header) {
            MatrixNode* next = p->right;
            ReturnNode(p);
            p = next;
        }
        header->right = header->down = header;
    }

    // Insert nonzero elements in row-major order.
    void Append(int r, int c, int v) {
        if (v == 0)
            return;
        MatrixNode* p = GetNode(r, c, v);

        // right: append to the row-ordered list.
        MatrixNode* q = header;
        while (q->right != header)
            q = q->right;
        p->right = header;
        q->right = p;

        // down: insert in column order.
        q = header;
        while (q->down != header && q->down->col <= c)
            q = q->down;
        p->down = q->down;
        q->down = p;
    }

    // Find a value. An absent node means zero.
    int Get(int r, int c) const {
        for (MatrixNode* p = header->right; p != header; p = p->right)
            if (p->row == r && p->col == c)
                return p->value;
        return 0;
    }

public:
    Matrix(int r = 0, int c = 0) {
        header = GetNode(0, 0, 0);
        dimension = GetNode(r, c, 0);
        dimension->right = dimension->down = header;
        header->right = header->down = header;
    }

    Matrix(const Matrix& b) : Matrix() {
        *this = b;
    }

    Matrix& operator=(const Matrix& b) {
        if (this != &b) {
            Clear();
            dimension->row = b.Rows();
            dimension->col = b.Cols();
            for (MatrixNode* p = b.header->right; p != b.header; p = p->right)
                Append(p->row, p->col, p->value);
        }
        return *this;
    }

    ~Matrix() {
        Clear();
        ReturnNode(header);
        ReturnNode(dimension);
    }

    Matrix operator+(const Matrix& b) const {
        Matrix c(Rows(), Cols());
        for (int i = 0; i < Rows(); i++)
            for (int j = 0; j < Cols(); j++)
                c.Append(i, j, Get(i, j) + b.Get(i, j));
        return c;
    }

    Matrix operator-(const Matrix& b) const {
        Matrix c(Rows(), Cols());
        for (int i = 0; i < Rows(); i++)
            for (int j = 0; j < Cols(); j++)
                c.Append(i, j, Get(i, j) - b.Get(i, j));
        return c;
    }

    Matrix operator*(const Matrix& b) const {
        Matrix c(Rows(), b.Cols());
        for (int i = 0; i < Rows(); i++) {
            for (int j = 0; j < b.Cols(); j++) {
                int sum = 0;
                for (int k = 0; k < Cols(); k++)
                    sum += Get(i, k) * b.Get(k, j);
                c.Append(i, j, sum);
            }
        }
        return c;
    }

    Matrix Transpose() const {
        Matrix c(Cols(), Rows());
        for (MatrixNode* p = header->down; p != header; p = p->down)
            c.Append(p->col, p->row, p->value);
        return c;
    }

    friend istream& operator>>(istream& in, Matrix& m) {
        m.Clear();
        in >> m.dimension->row >> m.dimension->col;
        int r, c, v;
        while (in >> r >> c >> v) {
            if (r == -1 && c == -1 && v == -1)
                break;
            m.Append(r, c, v);
        }
        return in;
    }

    friend ostream& operator<<(ostream& out, const Matrix& m) {
        for (int i = 0; i < m.Rows(); i++) {
            for (int j = 0; j < m.Cols(); j++)
                out << m.Get(i, j) << " ";
            out << '\n';
        }
        return out;
    }
};

Matrix::AvailableList Matrix::available;

int main() {
    Matrix A, B;
    cout << "Input matrix A:\n";
    if (!(cin >> A)) return 0;
    cout << "Input matrix B:\n";
    if (!(cin >> B)) return 0;
    cout << "\nA =\n" << A << "B =\n" << B;

    int choice;
    while (true) {
        cout << "\n========== Menu ==========\n";
        cout << "1. A + B\n";
        cout << "2. A - B\n";
        cout << "3. A * B\n";
        cout << "4. Transpose\n";
        cout << "5. Show A and B\n";
        cout << "0. Exit\n";
        cout << "Choose: ";
        if (!(cin >> choice)) return 0;

        if (choice == 1)
            cout << "A + B =\n" << A + B;
        else if (choice == 2)
            cout << "A - B =\n" << A - B;
        else if (choice == 3)
            cout << "A * B =\n" << A * B;
        else if (choice == 4) {
            int num;
            cout << "1. Matrix A\n2. Matrix B\nChoose matrix: ";
            if (!(cin >> num)) return 0;
            if (num == 1)
                cout << A.Transpose();
            else if (num == 2)
                cout << B.Transpose();
            else
                cout << "Wrong choice!\n";
        }
        else if (choice == 5)
            cout << "A =\n" << A << "B =\n" << B;
        else if (choice != 0)
            cout << "Wrong choice!\n";

        if (choice == 0)
            break;
    }
    return 0;
}
