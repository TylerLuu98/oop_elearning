// HO VA TEN: LƯU THANH TÚ
// MSSV: 26210194
// NGÀY SINH: 06/12/1998
// LỚP CN2.K2026.2CNTT

#include <iostream>
#include <vector>

using namespace std;

class cPhanSo {
private:
  int iTu;
  int iMau;

public:
  cPhanSo(int tu = 0, int mau = 1) : iTu(tu), iMau(mau) {}
  ~cPhanSo() {}

  friend istream &operator>>(istream &is, cPhanSo &ps) {
    cout << "Tu so: ";
    is >> ps.iTu;
    cout << "Mau so: ";
    is >> ps.iMau;
    return is;
  }

  friend ostream &operator<<(ostream &os, const cPhanSo &ps) {
    os << ps.iTu << "/" << ps.iMau;
    return os;
  }

  friend cPhanSo operator+(const cPhanSo &ps1, const cPhanSo &ps2) {
    cPhanSo kq;
    kq.iTu = ps1.iTu * ps2.iMau + ps1.iMau * ps2.iTu;
    kq.iMau = ps1.iMau * ps2.iMau;

    return kq;
  }

  friend cPhanSo operator-(const cPhanSo &ps1, const cPhanSo &ps2) {
    cPhanSo kq;
    kq.iTu = ps1.iTu * ps2.iMau - ps1.iMau * ps2.iTu;
    kq.iMau = ps1.iMau * ps2.iMau;

    return kq;
  }

  friend cPhanSo operator*(const cPhanSo &ps1, const cPhanSo &ps2) {
    cPhanSo kq;
    kq.iTu = ps1.iTu * ps2.iTu;
    kq.iMau = ps1.iMau * ps2.iMau;
    return kq;
  }

  friend cPhanSo operator/(const cPhanSo &ps1, const cPhanSo &ps2) {
    cPhanSo kq;
    kq.iTu = ps1.iTu * ps2.iMau;
    kq.iMau = ps1.iMau * ps2.iTu;

    return kq;
  }

  friend bool operator==(const cPhanSo &ps1, const cPhanSo &ps2) {
    return ps1.iTu * ps2.iMau == ps2.iTu * ps1.iMau;
  }
  friend bool operator>(const cPhanSo &ps1, const cPhanSo &ps2) {
    return ps1.iTu * ps2.iMau > ps2.iTu * ps1.iMau;
  }

  friend bool operator<(const cPhanSo &ps1, const cPhanSo &ps2) {
    return ps1.iTu * ps2.iMau < ps2.iTu * ps1.iMau;
  }

  int getTuSo() const { return iTu; }

  bool laTuSoNguyenTo() const {
    if (iTu < 2)
      return false;
    for (int i = 2; i * i <= iTu; i++) {
      if (iTu % 2 == 0)
        return false;
    }
    return true;
  }
};

class cDSPhanSo {
private:
  vector<cPhanSo> ds;

public:
  cDSPhanSo() {}
  ~cDSPhanSo() {}

  friend istream &operator>>(istream &is, cDSPhanSo &dsPs) {
    int n;
    cout << "Nhap so luong phan so: ";
    is >> n;
    dsPs.ds.resize(n);

    for (int i = 0; i < n; i++) {
      cout << "Phan so thu " << i + 1 << ":\n";
      is >> dsPs.ds[i];
    }

    return is;
  }
  friend ostream &operator<<(ostream &os, const cDSPhanSo &dsPs) {
    os << "Danh sach cac phan so: ";
    for (int i = 0; i < dsPs.ds.size(); i++) {
      os << dsPs.ds[i] << '\t';
    }
    os << '\n';
    return os;
  }

  cPhanSo tinhTongPs() const {
    cPhanSo tong = {0, 1};
    for (int i = 0; i < ds.size(); i++) {
      tong = tong + ds[i];
    }

    return tong;
  }

  cPhanSo timPsMax() const {
    if (ds.empty())
      return cPhanSo();
    cPhanSo maxPs = ds[0];

    for (int i = 0; i < ds.size(); i++) {
      if (ds[i] > maxPs)
        maxPs = ds[i];
    }

    return maxPs;
  }

  cPhanSo timPsMin() const {
    if (ds.empty())
      return cPhanSo();
    cPhanSo minPs = ds[0];

    for (int i = 0; i < ds.size(); i++) {
      if (ds[i] < minPs)
        minPs = ds[i];
    }

    return minPs;
  }

  bool timTuSoLaSoNguyenToMax(cPhanSo &psX) const {
    bool found = false;
    for (int i = 0; i < ds.size(); i++) {
      if (ds[i].laTuSoNguyenTo()) {
        if (!found || ds[i].getTuSo() > psX.getTuSo()) {
          psX = ds[i];
          found = true;
        }
      }
    }

    return found;
  }

  void selectionSort_tangdan() {
    int n = ds.size();
    for (int i = 0; i < n - 1; i++) {
      int minIdx = i;
      for (int j = i + 1; j < n; j++) {
        if (ds[j] < ds[minIdx]) {
          minIdx = j;
        }
      }

      if (minIdx != i) {
        cPhanSo tmp = ds[i];
        ds[i] = ds[minIdx];
        ds[minIdx] = tmp;
      }
    }
  }

  void selectionSort_giamdan() {
    int n = ds.size();
    for (int i = 0; i < n - 1; i++) {
      int maxIdx = i;
      for (int j = 0; j < n; j++) {
        if (ds[j] > ds[maxIdx]) {
          maxIdx = j;
        }
      }

      if (maxIdx != i) {
        cPhanSo tmp = ds[i];
        ds[i] = ds[maxIdx];
        ds[maxIdx] = tmp;
      }
    }
  }
};

int main() {
  ios_base::sync_with_stdio(false);
  cDSPhanSo dsPs;
  cPhanSo ps1, ps2;

  cin >> ps1 >> ps2;

  cPhanSo kq_phepcong = ps1 + ps2;
  cout << "\nKet qua cua phep + 2 phan so la: ";
  cout << kq_phepcong << '\n';

  cPhanSo kq_pheptru = ps1 - ps2;
  cout << "\nKet qua cua phep - 2 phan so la: ";
  cout << kq_pheptru << '\n';

  cPhanSo kq_phepnhan = ps1 * ps2;
  cout << "\nKet qua cua phep * 2 phan so la: ";
  cout << kq_phepnhan << '\n';

  cPhanSo kq_phepchia = ps1 / ps2;
  cout << "\nKet qua cua phep / 2 phan so la: ";
  cout << kq_phepchia << '\n';

  cout << "===SO SANH 2 PHAN SO===\n";
  if (ps1 == ps2) {
    cout << "2 phan so = nhau\n";
  } else if (ps1 > ps2) {
    cout << ps1 << ">" << ps2 << '\n';
  } else if (ps1 < ps2) {
    cout << ps1 << "<" << ps2 << '\n';
  }

  cout << "=================================\n";

  cin >> dsPs;
  cout << dsPs;
  cout << "Tong cac phan so trong day vector = " << dsPs.tinhTongPs() << '\n';

  cout << "Ps MAX = " << dsPs.timPsMax() << '\n';
  cout << "Ps MIN = " << dsPs.timPsMin() << '\n';

  cPhanSo X;

  if (dsPs.timTuSoLaSoNguyenToMax(X)) {
    cout << "Phan so co tu so la so nguyen to lon nhat: " << X << '\n';
  } else {
    cout << "Khong co phan so nao co tu so la so nguyen to.\n";
  }

  cout << "Mang truoc khi sap xep tang dan: " << dsPs << '\n';
  dsPs.selectionSort_tangdan();
  cout << "Mang sau khi sap xep tang dan: " << dsPs << '\n';

  cout << "Mang truoc khi sap xep giam dan: " << dsPs << '\n';
  dsPs.selectionSort_giamdan();
  cout << "Mang sau khi sap xep giam dan: " << dsPs << '\n';
  return 0;
}
