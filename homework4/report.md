# 41443128

作業四

## 1. 解題說明

本題使用 Circular Linked List 實作稀疏矩陣（Sparse Matrix）。因為矩陣中可能有許多 0，所以只儲存非零元素的列位置、欄位置及數值。

### 解題策略

1. MatrixNode 使用 row、col、value 儲存矩陣元素。
2. 使用 right 和 down 兩個指標，分別依列、欄順序連接節點，最後接回共用的 header。
3. 使用 dimension 節點記錄矩陣大小。
4. Append() 新增非零元素，Get() 取得指定位置的數值。
5. 使用 Available List 回收不用的節點，之後可以重新使用。
6. 使用運算子多載完成輸入、輸出、加法、減法和乘法，另外實作 Transpose()。
7. 使用 while 迴圈建立選單，選擇 0 才結束程式。

本程式可以輸入不同大小的矩陣。為了讓程式簡單，假設輸入的矩陣大小符合所選運算的條件，座標合法，且非零元素依照列、欄順序輸入，不重複。

例如矩陣：

$$
A=\begin{bmatrix}
0&3&0\\
0&3&0\\
0&4&0
\end{bmatrix}
$$

只要儲存 (0,1,3)、(1,1,3)、(2,1,4) 三個元素即可。座標從 0 開始計算。

## 2. Algorithm Design & Programming

### 程式實作

```cpp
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
```

### 程式說明

- Append()：若數值是 0 就不建立節點，否則將節點加入 right 串列和 down 串列。
- Get()：走過 right 串列尋找指定的 row、col，如果找不到就回傳 0。
- Copy Constructor 和 Assignment Operator：複製矩陣大小與每個非零節點，避免兩個矩陣共用資料節點。
- Destructor：將資料節點、header 和 dimension 放入 Available List。
- 加法與減法：利用兩層迴圈走過矩陣位置，將相同位置的數值相加或相減。
- 乘法：使用三層迴圈，將 A 的列與 B 的欄逐項相乘後加總。
- Transpose()：依照 down 串列取出非零元素，交換 row 和 col，加入新矩陣。

## 3. 效能分析

假設 A、B 各有 $m$、$n$ 個非零元素，結果最多包含 $t$ 個非零元素。加減法的矩陣大小為 $r\times c$，乘法的矩陣大小分別為 $r\times s$ 與 $s\times c$。

| 函式 | 時間複雜度 |
|---|---|
| GetNode() / ReturnNode() | 串列操作 $O(1)$ |
| Append() | $O(t+1)$，需尋找兩條串列中的連接位置 |
| Get() | $O(m+1)$，最差需走過矩陣的所有非零節點 |
| Copy Constructor | $O((m+1)^2)$ |
| Assignment Operator | $O(u+(m+1)^2)$，$u$ 為原本矩陣非零項數 |
| Clear() / Destructor | $O(m+1)$ |
| 加法、減法 | $O(rc(m+n+1)+t^2)$ |
| 乘法 | $O(rcs(m+n+1)+t^2)$ |
| Transpose() | $O((m+1)^2)$ |
| 輸入 | $O(u+(m+1)^2)$ |
| 輸出 | $O(rc(m+1)+r)$ |

本程式的矩陣只儲存非零元素，因此有 $m$ 個非零元素時，矩陣所需的空間為 $O(m+1)$，運算結果需要 $O(t+1)$ 的空間。Available List 會保留回收的節點，直到程式結束才釋放。

使用共用 header 可以減少各列及各欄獨立 header 的空間，但本程式採用較直觀的 Get() 與 Append()，每次搜尋位置需要走過節點，時間效率可能不如專門針對稀疏矩陣設計的演算法。

## 4. 測試與驗證

### 測試資料

```text
3 3
0 1 3
1 1 3
2 1 4
-1 -1 -1
3 3
0 0 1
0 2 2
1 1 2
2 0 3
2 2 1
-1 -1 -1
```

第一行為矩陣大小，後面每行依序輸入 row、col、value。使用 -1 -1 -1 結束一個矩陣的輸入。

### 測試結果

| 功能 | 選單 | 預期輸出（分號代表換列） | 實際輸出 |
|---|---|---|---|
| A+B | 1 | 1 3 2; 0 5 0; 3 4 1 | 相同 |
| A-B | 2 | -1 3 -2; 0 1 0; -3 4 -1 | 相同 |
| A*B | 3 | 0 6 0; 0 6 0; 0 8 0 | 相同 |
| A 轉置 | 4，再選 1 | 0 0 0; 3 3 4; 0 0 0 | 相同 |
| B 轉置 | 4，再選 2 | 1 0 3; 0 2 0; 2 0 1 | 相同 |
| 顯示 A、B | 5 | 顯示原本矩陣 | 相同 |
| 結束 | 0 | 正常結束 | 正常結束 |

另外測試 Copy Constructor、Assignment Operator、自我指定以及相減為零，結果均正確。先前使用不同大小的相容矩陣隨機測試，也確認加減乘法與轉置結果正確。

### 編譯與執行指令

在 homework4 資料夾中執行：

```shell
$ g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/homework4.cpp -o homework4
$ ./homework4
```

例如選擇乘法時，實際程式輸出如下：

```text
A * B =
0 6 0
0 6 0
0 8 0
```

## 5. 效能量測

使用額外的測試程式建立兩個同樣大小的對角矩陣，每個矩陣分別有 5、10、20 個非零元素。每種運算重複 200 次，使用 steady_clock 計算平均執行時間，編譯採用 g++、C++17、-O2。量測包含結果矩陣建立及回收，不包含輸入輸出。

| 矩陣大小（兩個矩陣各有相同非零項數） | 加法 (μs) | 減法 (μs) | 乘法 (μs) | 轉置 (μs) |
|---|---:|---:|---:|---:|
| 5×5 | 0.11 | 0.11 | 0.49 | 0.03 |
| 10×10 | 0.68 | 0.86 | 9.29 | 0.08 |
| 20×20 | 6.80 | 18.02 | 173.45 | 0.19 |

矩陣大小增加時，運算時間也會增加。乘法使用三層迴圈，增加的時間較明顯。這次僅量測對角矩陣，實際時間會受到非零元素分布及電腦效能影響。

## 6. 心得討論

這次作業與上一個多項式作業不同，矩陣節點需要同時使用 right 和 down 兩個指標，所以新增節點時必須處理兩條串列。

我將取得資料和新增資料分成 Get() 與 Append() 兩個函式，這樣加減乘法就可以直接使用熟悉的 for 迴圈完成，程式比較好理解。

使用 Available List 可以將暫時不需要的節點回收，下一次建立節點時可以先使用回收的記憶體。

目前程式以合法輸入為前提，沒有另外判斷矩陣大小是否符合運算條件。這個方式讓程式比較簡單，但在實際應用時仍可以再加入錯誤處理，也可以改善每次搜尋節點的效率。
