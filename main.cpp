#include <iostream>
#include "bt3.h"

using namespace std;

int main() {
    cDSPhanSo list;

    cout << " QUAN LY DANH SACH PHAN SO \n";
    list.Nhap();

    cout << "\nDanh sach phan so vua nhap (da rut gon): ";
    list.Xuat();

    // Tinh tong
    cPhanSo tong = list.TinhTong();
    cout << "\nTong cac phan so trong danh sach: ";
    tong.Xuat(); cout << endl;

    // Tim Max, Min
    cPhanSo max = list.TimMax();
    cout << "Phan so lon nhat: ";
    max.Xuat(); cout << endl;

    cPhanSo min = list.TimMin();
    cout << "Phan so nho nhat: ";
    min.Xuat(); cout << endl;

    // Tim phan so co tu la so nguyen to lon nhat
    cPhanSo psNguyenTo = list.TimTuNguyenToLonNhat();
    if (psNguyenTo.GetMau() == 0) {
        cout << "Khong co phan so nao co tu la so nguyen to!\n";
    } else {
        cout << "Phan so co tu la so nguyen to lon nhat: ";
        psNguyenTo.Xuat(); cout << endl;
    }

    // Sap xep tang dan
    list.SapXepTang();
    cout << "\nDanh sach sap xep TANG DAN: ";
    list.Xuat();

    // Sap xep giam dan
    list.SapXepGiam();
    cout << "Danh sach sap xep GIAM DAN: ";
    list.Xuat();

    return 0;
}
