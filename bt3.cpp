#include "bt3.h"
#include <iostream>
#include <cmath>

using namespace std;

// TRIEN KHAI LOP cPhanSo
cPhanSo::cPhanSo(int tu, int mau) {
    iTu = tu;
    iMau = (mau != 0) ? mau : 1;
}

int cPhanSo::UCLN(int a, int b) {
    a = abs(a);
    b = abs(b);
    while (b != 0) {
        int temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}

void cPhanSo::Nhap() {
    cout << "Nhap tu so: ";
    cin >> iTu;
    do {
        cout << "Nhap mau so (khac 0): ";
        cin >> iMau;
        if (iMau == 0) cout << "Mau so phai khac 0!\n";
    } while (iMau == 0);
}

void cPhanSo::Xuat() const {
    if (iTu == 0) {
        cout << "0";
    } else if (iMau == 1) {
        cout << iTu;
    } else {
        cout << iTu << "/" << iMau;
    }
}

void cPhanSo::RutGon() {
    int ucln = UCLN(iTu, iMau);
    iTu /= ucln;
    iMau /= ucln;
    if (iMau < 0) {
        iTu = -iTu;
        iMau = -iMau;
    }
}

cPhanSo cPhanSo::Tong(const cPhanSo& ps) const {
    cPhanSo kq;
    kq.iTu = this->iTu * ps.iMau + ps.iTu * this->iMau;
    kq.iMau = this->iMau * ps.iMau;
    kq.RutGon();
    return kq;
}

int cPhanSo::SoSanh(const cPhanSo& ps) const {
    // Quy dong de so sanh
    int tu1 = this->iTu * ps.iMau;
    int tu2 = ps.iTu * this->iMau;
    if (tu1 > tu2) return 1;
    if (tu1 < tu2) return -1;
    return 0;
}

int cPhanSo::GetTu() const { return iTu; }
int cPhanSo::GetMau() const { return iMau; }

// TRIEN KHAI LOP cDSPhanSo
cDSPhanSo::cDSPhanSo() {
    n = 0;
    ds = NULL;
}

cDSPhanSo::~cDSPhanSo() {
    if (ds != NULL) {
        delete[] ds;
    }
}

bool cDSPhanSo::KiemTraNguyenTo(int x) const {
    if (x < 2) return false;
    for (int i = 2; i <= sqrt(x); i++) {
        if (x % i == 0) return false;
    }
    return true;
}

void cDSPhanSo::Nhap() {
    do {
        cout << "Nhap so luong phan so: ";
        cin >> n;
        if (n <= 0) cout << "So luong phai > 0. Nhap lai!\n";
    } while (n <= 0);

    if (ds != NULL) delete[] ds;
    ds = new cPhanSo[n];

    for (int i = 0; i < n; i++) {
        cout << "--- Nhap phan so thu " << i + 1 << " ---\n";
        ds[i].Nhap();
        ds[i].RutGon();
    }
}

void cDSPhanSo::Xuat() const {
    for (int i = 0; i < n; i++) {
        ds[i].Xuat();
        if (i < n - 1) cout << " ; ";
    }
    cout << endl;
}

cPhanSo cDSPhanSo::TinhTong() const {
    cPhanSo tong(0, 1);
    for (int i = 0; i < n; i++) {
        tong = tong.Tong(ds[i]);
    }
    return tong;
}

cPhanSo cDSPhanSo::TimMax() const {
    cPhanSo max = ds[0];
    for (int i = 1; i < n; i++) {
        if (ds[i].SoSanh(max) > 0) {
            max = ds[i];
        }
    }
    return max;
}

cPhanSo cDSPhanSo::TimMin() const {
    cPhanSo min = ds[0];
    for (int i = 1; i < n; i++) {
        if (ds[i].SoSanh(min) < 0) {
            min = ds[i];
        }
    }
    return min;
}

cPhanSo cDSPhanSo::TimTuNguyenToLonNhat() const {
    int maxPrime = -1;
    int indexMax = -1;

    for (int i = 0; i < n; i++) {
        int tu = ds[i].GetTu();
        if (KiemTraNguyenTo(tu)) {
            if (tu > maxPrime) {
                maxPrime = tu;
                indexMax = i;
            }
        }
    }

    if (indexMax != -1) {
        return ds[indexMax];
    } else {
        // Tra ve phan so mac dinh voi mau so 0 de lam dau hieu nhan biet loi
        return cPhanSo(0, 0);
    }
}

void cDSPhanSo::SapXepTang() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ds[i].SoSanh(ds[j]) > 0) {
                cPhanSo temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
}

void cDSPhanSo::SapXepGiam() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ds[i].SoSanh(ds[j]) < 0) {
                cPhanSo temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
}
