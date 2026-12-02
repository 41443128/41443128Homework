#include <iostream>
using namespace std;

class Polynomial;

class Term {
public:
    int coef;
    int exp;
    Term(int c = 0, int e = 0) {
        coef = c;
        exp = e;
    }
};

template <class T>
class ChainNode {
private:
    T data;
    ChainNode<T>* link;
public:
    ChainNode(T d = T()) {
        data = d;
        link = nullptr;
    }
    template <class U>
    friend class Chain;
    template <class U>
    friend class ChainIterator;
    friend class Polynomial;
};

template <class T>
class ChainIterator {
private:
    ChainNode<T>* current;
public:
    ChainIterator(ChainNode<T>* p = nullptr) {
        current = p;
    }
    T& operator*() {
        return current->data;
    }
    ChainIterator<T>& operator++() {
        current = current->link;
        return *this;
    }
    bool operator!=(const ChainIterator<T>& other) const {
        return current != other.current;
    }
};

template <class T>
class Chain {
private:
    ChainNode<T>* header;
public:
    typedef ChainIterator<T> iterator;
    Chain() {
        header = new ChainNode<T>();
        header->link = header;
    }
    ~Chain() {
        Clear();
        delete header;
    }
    void Clear() {
        ChainNode<T>* current = header->link;
        while (current != header) {
            ChainNode<T>* temp = current;
            current = current->link;
            delete temp;
        }
        header->link = header;
    }
    iterator Begin() {
        return iterator(header->link);
    }
    iterator End() {
        return iterator(header);
    }
    friend class Polynomial;
};

class Polynomial {
private:
    Chain<Term> poly;
    int terms;
public:
    Polynomial() {
        terms = 0;
    }
    Polynomial(const Polynomial& a);
    Polynomial& operator=(const Polynomial& a);
    ~Polynomial();
    void NewTerm(int coef, int exp);
    Polynomial operator+(const Polynomial& b) const;
    Polynomial operator-(const Polynomial& b) const;
    Polynomial operator*(const Polynomial& b) const;
    float Evaluate(float x) const;
    friend istream& operator>>(istream& in, Polynomial& p);
    friend ostream& operator<<(ostream& out, const Polynomial& p);
};

void Polynomial::NewTerm(int coef, int exp) {
    if (coef == 0) return;

    ChainNode<Term>* previous = poly.header;
    ChainNode<Term>* current = poly.header->link;

    while (current != poly.header && current->data.exp > exp) {
        previous = current;
        current = current->link;
    }

    if (current != poly.header && current->data.exp == exp) {
        current->data.coef += coef;
        if (current->data.coef == 0) {
            previous->link = current->link;
            delete current;
            terms--;
        }
        return;
    }

    ChainNode<Term>* newNode = new ChainNode<Term>(Term(coef, exp));
    newNode->link = current;
    previous->link = newNode;
    terms++;
}

Polynomial::Polynomial(const Polynomial& a) {
    terms = 0;
    ChainNode<Term>* current = a.poly.header->link;
    while (current != a.poly.header) {
        NewTerm(current->data.coef, current->data.exp);
        current = current->link;
    }
}

Polynomial& Polynomial::operator=(const Polynomial& a) {
    if (this == &a) return *this;

    poly.Clear();
    terms = 0;

    ChainNode<Term>* current = a.poly.header->link;
    while (current != a.poly.header) {
        NewTerm(current->data.coef, current->data.exp);
        current = current->link;
    }

    return *this;
}

Polynomial::~Polynomial() {
}

Polynomial Polynomial::operator+(const Polynomial& b) const {
    Polynomial c;

    ChainNode<Term>* current = poly.header->link;
    while (current != poly.header) {
        c.NewTerm(current->data.coef, current->data.exp);
        current = current->link;
    }

    current = b.poly.header->link;
    while (current != b.poly.header) {
        c.NewTerm(current->data.coef, current->data.exp);
        current = current->link;
    }

    return c;
}

Polynomial Polynomial::operator-(const Polynomial& b) const {
    Polynomial c;

    ChainNode<Term>* current = poly.header->link;
    while (current != poly.header) {
        c.NewTerm(current->data.coef, current->data.exp);
        current = current->link;
    }

    current = b.poly.header->link;
    while (current != b.poly.header) {
        c.NewTerm(-current->data.coef, current->data.exp);
        current = current->link;
    }

    return c;
}

Polynomial Polynomial::operator*(const Polynomial& b) const {
    Polynomial c;

    ChainNode<Term>* aCurrent = poly.header->link;
    while (aCurrent != poly.header) {
        ChainNode<Term>* bCurrent = b.poly.header->link;

        while (bCurrent != b.poly.header) {
            int newCoef = aCurrent->data.coef * bCurrent->data.coef;
            int newExp = aCurrent->data.exp + bCurrent->data.exp;
            c.NewTerm(newCoef, newExp);
            bCurrent = bCurrent->link;
        }

        aCurrent = aCurrent->link;
    }

    return c;
}

float Polynomial::Evaluate(float x) const {
    float answer = 0;
    ChainNode<Term>* current = poly.header->link;

    while (current != poly.header) {
        float power = 1;

        for (int i = 0; i < current->data.exp; i++) {
            power *= x;
        }

        answer += current->data.coef * power;
        current = current->link;
    }

    return answer;
}

istream& operator>>(istream& in, Polynomial& p) {
    p.poly.Clear();
    p.terms = 0;

    int n;
    in >> n;

    for (int i = 0; i < n; i++) {
        int coef;
        int exp;
        in >> coef >> exp;
        p.NewTerm(coef, exp);
    }

    return in;
}

ostream& operator<<(ostream& out, const Polynomial& p) {
    out << p.terms;

    ChainNode<Term>* current = p.poly.header->link;
    while (current != p.poly.header) {
        out << " " << current->data.coef << " " << current->data.exp;
        current = current->link;
    }

    return out;
}

int main() {
    Polynomial A;
    Polynomial B;

    cout << "輸入多項式 A: ";
    cin >> A;

    cout << "輸入多項式 B: ";
    cin >> B;

    cout << '\n';
    cout << "A = " << A << '\n';
    cout << "B = " << B << '\n';

    int choice;

    while (true) {
        cout << "\n==========選單==========" << '\n';
        cout << "1. A + B" << '\n';
        cout << "2. A - B" << '\n';
        cout << "3. A * B" << '\n';
        cout << "4. 帶入 x" << '\n';
        cout << "5. 結束" << '\n';
        cout << "請選擇: ";
        cin >> choice;

        if (choice == 1) {
            Polynomial C = A + B;
            cout << "A + B = " << C << '\n';
        }
        else if (choice == 2) {
            Polynomial C = A - B;
            cout << "A - B = " << C << '\n';
        }
        else if (choice == 3) {
            Polynomial C = A * B;
            cout << "A * B = " << C << '\n';
        }
        else if (choice == 4) {
            float x;
            cout << "輸入 x: ";
            cin >> x;

            cout << "A(" << x << ") = " << A.Evaluate(x) << '\n';
            cout << "B(" << x << ") = " << B.Evaluate(x) << '\n';
        }
        else if (choice == 5) {
            break;
        }
        else {
            cout << "輸入錯誤" << '\n';
        }
    }

    return 0;
}
