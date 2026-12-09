// HO VA TEN: LƯU THANH TÚ
// MSSV: 26210194
// NGÀY SINH: 06/12/1998
// LỚP CN2.K2026.2CNTT

#include <iostream>
#include <ostream>
#include <vector>
// agy --conversation=0958380c-360d-4d5c-8d0a-553845171118
using namespace std;

class cDaThuc {
private:
  int bac;
  vector<double> heSo;

public:
  cDaThuc(int b = 0) : bac(b), heSo(b + 1, 0) {}
  ~cDaThuc() {}

  friend istream &operator>>(istream &is, cDaThuc &dt) {
    cout << "Nhap bac cho da thuc: ";
    is >> dt.bac;

    dt.heSo.resize(dt.bac + 1);
    cout << "Nhap cac he so cho da thuc bac " << dt.bac << ":\n";
    for (int i = 0; i <= dt.bac; i++) {
      cout << "He so cua x" << i << " la: ";
      cin >> dt.heSo[i];
    }

    return is;
  }

  friend ostream &operator<<(ostream &os, const cDaThuc &dt) {
    for (int i = dt.bac; i >= 0; i--) {
      cout << dt.heSo[i] << "x^" << i;
      if (i > 0)
        cout << " + ";
      else if (i < 0)
        cout << " - ";
      else
        cout << "";
    }

    return os;
  }

  friend cDaThuc operator+(const cDaThuc &a, const cDaThuc &b) {
    cDaThuc kq = a;

    if (b.bac > kq.bac) {
      kq.bac = b.bac;
      kq.heSo.resize(kq.bac + 1, 0);
    }

    for (int i = 0; i <= b.bac; i++) {
      kq.heSo[i] += b.heSo[i];
    }

    return kq;
  }

  friend cDaThuc operator-(const cDaThuc &a, const cDaThuc &b) {
    cDaThuc kq = a;

    if (b.bac > kq.bac) {
      kq.bac = b.bac;
      kq.heSo.resize(kq.bac + 1, 0);
    }

    for (int i = 0; i <= b.bac; i++) {
      kq.heSo[i] -= b.heSo[i];
    }

    return kq;
  }

  friend cDaThuc operator*(const cDaThuc &a, const cDaThuc &b) {
    cDaThuc kq(a.bac + b.bac);
    for (int i = 0; i <= a.bac; i++) {
      for (int j = 0; j <= b.bac; j++) {
        kq.heSo[i + j] += a.heSo[i] * b.heSo[j];
      }
    }
    return kq;
  }

  double tinhGiaTri(double x) const {
    double kq = 0;
    double luyThua = 1;
    for (int i = 0; i <= bac; i++) {
      kq += heSo[i] * luyThua;
      luyThua *= x;
    }
    return kq;
  }
};

int main() {
  ios_base::sync_with_stdio(false);
  cDaThuc dt, dt1, dt2;
  cin >> dt1 >> dt2;
  cout << dt1;
  cout << '\n';
  cout << dt2;
  cout << '\n';
  cout << "Tong: " << dt1 + dt2 << '\n';
  cout << "Hieu: " << dt1 - dt2 << '\n';
  cout << "Tich: " << dt1 * dt2 << '\n';

  double x;
  cout << "Nhap x: ";
  cin >> x;
  cout << "Gia tri dt1(" << x << ") = " << dt1.tinhGiaTri(x) << '\n';

  return 0;
}
