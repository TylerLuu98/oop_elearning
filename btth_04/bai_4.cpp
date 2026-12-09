// HO VA TEN: LƯU THANH TÚ
// MSSV: 26210194
// NGÀY SINH: 06/12/1998
// LỚP CN2.K2026.2CNTT

#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

class cDate {
private:
  int iNgay;
  int iThang;
  int iNam;

  bool laNamNhuan(int n) const {
    if ((n % 4 == 0 && n % 100 != 0) || (n % 400 == 0))
      return true;
    return false;
  }

  int soNgayTrongThang(int th, int n) const {
    switch (th) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
      return 31;
    case 4:
    case 6:
    case 9:
    case 11:
      return 30;
    case 2:
      if (laNamNhuan(n))
        return 29;
      return 28;
    default:
      return 0;
    }
  }

  bool hopLe() const {
    if (iNam >= 1 && (iThang >= 1 && iThang <= 12) &&
        (iNgay >= 1 && iNgay <= soNgayTrongThang(iThang, iNam)))
      return true;
    return false;
  }

  void tangMotNgay() {
    iNgay++;
    if (iNgay > soNgayTrongThang(iThang, iNam)) {
      iNgay = 1;
      iThang++;
      if (iThang > 12) {
        iThang = 1;
        iNam++;
      }
    }
  }
  void giamMotNgay() {
    iNgay--;
    if (iNgay < 1) {
      iThang--;
      if (iThang < 1) {
        iThang = 12;
        iNam--;
      }

      iNgay = soNgayTrongThang(iThang, iNam);
    }
  }

  long long tongSoNgay() const {
    long long tong = 0;
    for (int y = 1; y < iNam; y++) {
      tong += laNamNhuan(y) ? 366 : 365;
    }
    for (int m = 1; m < iThang; m++) {
      tong += soNgayTrongThang(m, iNam);
    }
    tong += iNgay;
    return tong;
  }

public:
  cDate() : iNgay(1), iThang(1), iNam(2000) {}
  cDate(int ng, int th, int n) : iNgay(ng), iThang(th), iNam(n) {
    if (!hopLe()) {
      iNgay = 1;
      iThang = 1;
      iNam = 2000;
    }
  }
  ~cDate() {}

  friend istream &operator>>(istream &is, cDate &d) {
    do {
      cout << "Nhap ngay: ";
      is >> d.iNgay;
      cout << "Nhap thang: ";
      is >> d.iThang;
      cout << "Nhap nam: ";
      is >> d.iNam;
      if (!d.hopLe())
        cout << "Dinh dang nhap ngay, thang, nam khong hop le, nhap lai.\n";
    } while (!d.hopLe());

    return is;
  }

  friend ostream &operator<<(ostream &os, const cDate &d) {
    os << (d.iNgay < 10 ? "0" : "") << d.iNgay << "/"
       << (d.iThang < 10 ? "0" : "") << d.iThang << "/"
       << (d.iNam < 10 ? "0" : "") << d.iNam;

    return os;
  }

  // tang truoc roi gan;
  cDate &operator++() {
    tangMotNgay();
    return *this;
  }

  // gan truoc roi moi tang
  cDate operator++(int) {
    cDate tmp = *this;
    tangMotNgay();
    return tmp;
  }

  // giam truoc roi gan;
  cDate &operator--() {
    giamMotNgay();
    return *this;
  }

  // gan truoc roi moi giam;
  cDate operator--(int) {
    cDate tmp = *this;
    giamMotNgay();
    return tmp;
  }

  // Cong them n ngay
  cDate operator+(int n) const {
    if (n < 0)
      return *this - (-n);
    cDate kq = *this;
    for (int i = 0; i < n; i++) {
      kq.tangMotNgay();
    }
    return kq;
  }

  friend cDate operator+(int n, const cDate &d) { return d + n; }

  // Tru di n ngay
  cDate operator-(int n) const {
    if (n < 0)
      return *this + (-n);
    cDate kq = *this;
    for (int i = 0; i < n; i++) {
      kq.giamMotNgay();
    }
    return kq;
  }

  // Khoang cach giua hai cDate (tinh bang ngay)
  long long operator-(const cDate &other) const {
    return tongSoNgay() - other.tongSoNgay();
  }
};

int main() {
  ios_base::sync_with_stdio(false);

  // Minh hoa cac phep toan tren cDate
  cDate d1;
  cout << "=== MINH HOA LOP cDate ===\n";
  cin >> d1;
  cout << "Ngay vua nhap: " << d1 << '\n';
  cout << "Sau khi ++d1: " << ++d1 << '\n';
  cout << "Sau khi --d1: " << --d1 << '\n';
  cout << "Cong them 10 ngay (d1 + 10): " << (d1 + 10) << '\n';
  cout << "Tru di 10 ngay (d1 - 10): " << (d1 - 10) << '\n';

  // Bai toan tinh lai suat tien gui ngan hang
  cout << "\n=== TINH LAI SUAT TIEN GUI NGAN HANG ===\n";
  double tienGui, laiSuatNam;
  cDate ngayGui, ngayRut;

  cout << "Nhap so tien gui (VND): ";
  cin >> tienGui;
  cout << "Nhap lai suat (%/nam): ";
  cin >> laiSuatNam;

  cout << "Nhap ngay gui:\n";
  cin >> ngayGui;
  do {
    cout << "Nhap ngay rut:\n";
    cin >> ngayRut;
    if (ngayRut - ngayGui < 0) {
      cout << "Ngay rut phai lon hon hoac bang ngay gui! Vui long nhap lai.\n";
    }
  } while (ngayRut - ngayGui < 0);

  long long soNgayGui = ngayRut - ngayGui;
  double tienLai = tienGui * (laiSuatNam / 100.0) * (soNgayGui / 365.0);
  double tongTienNhan = tienGui + tienLai;

  cout << fixed << setprecision(2);
  cout << "\n--- KET QUA ---\n";
  cout << "Ngay gui: " << ngayGui << '\n';
  cout << "Ngay rut: " << ngayRut << '\n';
  cout << "So ngay gui: " << soNgayGui << " ngay\n";
  cout << "Tien lai: " << tienLai << " VND\n";
  cout << "Tong tien nhan duoc: " << tongTienNhan << " VND\n";

  return 0;
}
