// HO VA TEN: LƯU THANH TÚ
// MSSV: 26210194
// NGÀY SINH: 06/12/1998
// LỚP CN2.K2026.2CNTT

#include <iostream>

using namespace std;

class cSoPhuc {
private:
  double dThuc;
  double dAo;

public:
  cSoPhuc(double thuc = 0, double ao = 0) : dThuc(thuc), dAo(ao) {}
  ~cSoPhuc() {}

  friend istream &operator>>(istream &is, cSoPhuc &sp) {
    cout << "Nhap phan thuc: ";
    is >> sp.dThuc;
    cout << "Nhap phan ao: ";
    is >> sp.dAo;
    return is;
  }

  friend ostream &operator<<(ostream &os, const cSoPhuc &sp) {
    os << sp.dThuc;
    if (sp.dAo >= 0) {
      os << " + " << sp.dAo << "i";
    } else {
      os << " - " << -sp.dAo << "i";
    }
    return os;
  }

  friend cSoPhuc operator+(const cSoPhuc &a, const cSoPhuc &b) {
    return cSoPhuc(a.dThuc + b.dThuc, a.dAo + b.dAo);
  }

  friend cSoPhuc operator-(const cSoPhuc &a, const cSoPhuc &b) {
    return cSoPhuc(a.dThuc - b.dThuc, a.dAo - b.dAo);
  }

  friend cSoPhuc operator*(const cSoPhuc &a, const cSoPhuc &b) {
    return cSoPhuc(a.dThuc * b.dThuc - a.dAo * b.dAo,
                   a.dThuc * b.dAo + a.dAo * b.dThuc);
  }

  friend cSoPhuc operator/(const cSoPhuc &a, const cSoPhuc &b) {
    double mau = b.dThuc * b.dThuc + b.dAo * b.dAo;
    if (mau == 0) {
      cout << "Loi: Khong the chia cho so phuc 0!\n";
      return cSoPhuc();
    }
    return cSoPhuc((a.dThuc * b.dThuc + a.dAo * b.dAo) / mau,
                   (a.dAo * b.dThuc - a.dThuc * b.dAo) / mau);
  }

  friend bool operator==(const cSoPhuc &a, const cSoPhuc &b) {
    return a.dThuc == b.dThuc && a.dAo == b.dAo;
  }

  friend bool operator!=(const cSoPhuc &a, const cSoPhuc &b) {
    return !(a == b);
  }
};

int main() {
  ios_base::sync_with_stdio(false);

  cSoPhuc sp1, sp2;
  cin >> sp1 >> sp2;

  cout << "sp1 = " << sp1 << '\n';
  cout << "sp2 = " << sp2 << '\n';
  cout << "sp1 + sp2 = " << sp1 + sp2 << '\n';
  cout << "sp1 - sp2 = " << sp1 - sp2 << '\n';
  cout << "sp1 * sp2 = " << sp1 * sp2 << '\n';
  cout << "sp1 / sp2 = " << sp1 / sp2 << '\n';
  cout << "sp1 + 2.5 = " << sp1 + 2.5 << '\n';
  cout << "2.5 + sp1 = " << 2.5 + sp1 << '\n';
  cout << "sp1 == sp2: " << (sp1 == sp2 ? "Dung" : "Sai") << '\n';
  cout << "sp1 != sp2: " << (sp1 != sp2 ? "Dung" : "Sai") << '\n';

  return 0;
}
