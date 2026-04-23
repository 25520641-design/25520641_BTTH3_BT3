#ifndef BT3_H
#define BT3_H

// LOP PHAN SO
class cPhanSo {
private:
    int iTu;
    int iMau;
    int UCLN(int a, int b);

public:
    cPhanSo(int tu = 0, int mau = 1);
    void Nhap();
    void Xuat() const;
    void RutGon();

    cPhanSo Tong(const cPhanSo& ps) const;
    int SoSanh(const cPhanSo& ps) const;

    int GetTu() const;
    int GetMau() const;
};
// LOP DANH SACH PHAN SO
class cDSPhanSo {
private:
    int n;
    cPhanSo* ds;

    // Ham ho tro kiem tra so nguyen to
    bool KiemTraNguyenTo(int x) const;

public:
    cDSPhanSo();
    ~cDSPhanSo();

    void Nhap();
    void Xuat() const;

    cPhanSo TinhTong() const;
    cPhanSo TimMax() const;
    cPhanSo TimMin() const;
    cPhanSo TimTuNguyenToLonNhat() const;

    void SapXepTang();
    void SapXepGiam();
};

#endif
