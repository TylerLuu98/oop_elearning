// HO VA TEN: LƯU THANH TÚ
// MSSV: 26210194
// NGÀY SINH: 06/12/1998
// LỚP CN2.K2026.2CNTT

#include <iostream>
#include <vector>

using namespace std;

class CMatrix;

class CVector {
private:
  int n;
  vector<double> v;

public:
  CVector(int n = 0) : n(n), v(n, 0) {}
  ~CVector() {}

  friend istream &operator>>(istream &is, CVector &x) {
    cout << "Nhap so chieu: ";
    is >> x.n;
    x.v.resize(x.n, 0);
    for (int i = 0; i < x.n; i++) {
      cout << "v[" << i << "] = ";
      is >> x.v[i];
    }

    return is;
  }

  friend ostream &operator<<(ostream &os, const CVector &x) {
    os << "(";
    for (int i = 0; i < x.n; i++) {
      os << x.v[i];
      if (i < x.n - 1)
        os << ", ";
    }

    os << ")";
    return os;
  }

  friend CVector operator+(const CVector &a, const CVector &b) {
    if (a.n != b.n) {
      cout << "Khong cung so chieu!\n";
      return CVector();
    }
    CVector kq(a.n);
    for (int i = 0; i < a.n; i++) {
      kq.v[i] = a.v[i] + b.v[i];
    }
    return kq;
  }

  friend double operator*(const CVector &a, const CVector &b) {
    if (a.n != b.n) {
      cout << "Khong cung so chieu!\n";
      return 0;
    }
    double kq = 0;
    for (int i = 0; i < a.n; i++) {
      kq += a.v[i] * b.v[i];
    }
    return kq;
  }

  friend CVector operator*(const CMatrix &m, const CVector &x);
};

class CMatrix {
private:
  int dong, cot;
  vector<vector<double>> a;

public:
  CMatrix(int d = 0, int c = 0) : dong(d), cot(c), a(d, vector<double>(c, 0)) {}
  ~CMatrix() {}

  friend istream &operator>>(istream &is, CMatrix &m) {
    cout << "Nhap so dong:";
    is >> m.dong;
    cout << "Nhap so cot: ";
    is >> m.cot;

    m.a.assign(m.dong, vector<double>(m.cot, 0));
    for (int i = 0; i < m.dong; i++) {
      for (int j = 0; j < m.cot; j++) {
        cout << "a[" << i << "][" << j << "] = ";
        is >> m.a[i][j];
      }
    }
    return is;
  }

  friend ostream &operator<<(ostream &os, const CMatrix &m) {
    for (int i = 0; i < m.dong; i++) {
      for (int j = 0; j < m.cot; j++) {
        os << m.a[i][j] << '\t';
      }
      os << '\n';
    }
    return os;
  }

  friend CMatrix operator*(const CMatrix &m1, const CMatrix &m2) {
    if (m1.cot != m2.dong) {
      cout << "Khong nhan duoc!\n";
      return CMatrix();
    }
    CMatrix kq(m1.dong, m2.cot);
    for (int i = 0; i < m1.dong; i++) {
      for (int j = 0; j < m2.cot; j++) {
        for (int k = 0; k < m1.cot; k++) {
          kq.a[i][j] += m1.a[i][k] * m2.a[k][j];
        }
      }
    }
    return kq;
  }

  friend CVector operator*(const CMatrix &m, const CVector &x);
};

CVector operator*(const CMatrix &m, const CVector &x) {
  if (m.cot != x.n) {
    cout << "Khong nhan duoc!\n";
    return CVector();
  }
  CVector kq(m.dong);
  for (int i = 0; i < m.dong; i++) {
    for (int j = 0; j < m.cot; j++) {
      kq.v[i] += m.a[i][j] * x.v[j];
    }
  }
  return kq;
}

int main() {
  ios_base::sync_with_stdio(false);

  CVector v1, v2;
  cin >> v1 >> v2;
  cout << v1;
  cout << '\n';
  cout << v2;
  cout << '\n';
  cout << "v1 + v2 = " << v1 + v2 << '\n';
  cout << "v1 * v2 = " << v1 * v2 << '\n';

  CMatrix m1, m2;
  cin >> m1 >> m2;
  cout << "m1:\n" << m1;
  cout << "m2:\n" << m2;
  cout << "m1 * m2:\n" << m1 * m2;
  cout << "m1 * v1 = " << m1 * v1 << '\n';

  return 0;
}
