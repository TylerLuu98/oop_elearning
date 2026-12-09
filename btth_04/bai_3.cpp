// HO VA TEN: LƯU THANH TÚ
// MSSV: 26210194
// NGÀY SINH: 06/12/1998
// LỚP CN2.K2026.2CNTT

#include <iostream>
using namespace std;

class cTime {
private:
  int iGio;
  int iPhut;
  int iGiay;

  void chuanHoa() {
    int tong = iGio * 3600 + iPhut * 60 + iGiay;
    tong = ((tong % 86400) + 86400) % 86400;
    iGio = tong / 3600;
    iPhut = (tong % 3600) / 60;
    iGiay = tong % 60;
  }

public:
  cTime(int gio = 0, int phut = 0, int giay = 0)
      : iGio(gio), iPhut(phut), iGiay(giay) {
    chuanHoa();
  }

  friend istream &operator>>(istream &is, cTime &t) {
    cout << "Nhap gio: ";
    is >> t.iGio;
    cout << "Nhap phut: ";
    is >> t.iPhut;
    cout << "Nhap giay: ";
    is >> t.iGiay;
    t.chuanHoa();
    return is;
  }

  friend ostream &operator<<(ostream &os, const cTime &t) {
    os << (t.iGio < 10 ? "0" : "") << t.iGio << ":" << (t.iPhut < 10 ? "0" : "")
       << t.iPhut << ":" << (t.iGiay < 10 ? "0" : "") << t.iGiay << '\n';

    return os;
  }

  cTime &operator++() {
    iGiay++;
    chuanHoa();
    return *this;
  }

  cTime operator++(int) {
    cTime tmp = *this;
    ++(*this);
    return tmp;
  }

  cTime &operator--() {
    iGiay--;
    chuanHoa();
    return *this;
  }

  cTime operator--(int) {
    cTime tmp = *this;
    --(*this);
    return tmp;
  }

  friend cTime operator+(const cTime &t, int s) {
    return cTime(t.iGio, t.iPhut, t.iGiay + s);
  }

  friend cTime operator+(int s, const cTime &t) { return t + s; }

  friend cTime operator-(const cTime &t, int s) {
    return cTime(t.iGio, t.iPhut, t.iGiay - s);
  }
};

int main() {
  ios_base::sync_with_stdio(false);
  cTime time;

  cin >> time;
  cout << '\n';
  cout << time;

  time++;
  cout << time;

  time--;
  cout << time;

  cout << "Cong 125 giay: " << time + 125;
  cout << "Tru 3600 giay: " << time - 3600;

  return 0;
}
