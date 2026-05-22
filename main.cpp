#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <windows.h>

using namespace std;

// ================= LỚP CƠ SỞ & KẾ THỪA =================

class Nguoi
{
protected:
    int tuoi;
    string ten;
    string tenTeam;

public:
    Nguoi() : tuoi(0), ten(""), tenTeam("") {}
    Nguoi(string ten, int tuoi, string tenTeam) : tuoi(tuoi), ten(ten), tenTeam(tenTeam) {}
    virtual ~Nguoi() {}
    virtual void nhap() {}
    virtual void xuat() {}
};

class HLV : public Nguoi
{
public:
    void nhap() override
    {
        cout << "  + Nhập tên HLV: ";
        cin >> ws;
        getline(cin, ten);
        cout << "  + Nhập tuổi: ";
        cin >> tuoi;
    }
    void xuat() override
    {
        cout << "HLV: " << ten << " - Tuổi: " << tuoi << endl;
    }
};

class CauThu : public Nguoi
{
private:
    int chieuCao;
    string pos;

public:
    void nhap() override
    {
        cout << "  + Tên cầu thủ: ";
        cin >> ws;
        getline(cin, ten);
        cout << "  + Tuổi: ";
        cin >> tuoi;
        cout << "  + Chiều cao (cm): ";
        cin >> chieuCao;
        cout << "  + Vị trí: ";
        cin >> ws;
        getline(cin, pos);
    }
    void xuat() override
    {
        cout << "Cầu thủ: " << ten << " | Tuổi: " << tuoi << " | Cao: " << chieuCao << "cm | Vị trí: " << pos << endl;
    }
};

// ================= LỚP QUẢN LÝ ĐỘI BÓNG =================

class Doi
{
private:
    string maDoi;
    string tenDoi;
    vector<Nguoi *> danhSachCauThu;
    Nguoi *hlv;

    int score;
    int soTranDaDau, soTranThang, soTranThua, soTranHoa;
    int tongBanThang, tongBanThua, hieuSuatBan;

public:
    Doi() : hlv(nullptr), score(0), soTranDaDau(0), soTranThang(0), soTranThua(0),
            soTranHoa(0), tongBanThang(0), tongBanThua(0), hieuSuatBan(0) {}

    ~Doi()
    {
        delete hlv;
        for (auto ct : danhSachCauThu)
            delete ct;
    }

    string getTenDoi() const { return tenDoi; }
    int getScore() const { return score; }
    int getHieuSuat() const { return hieuSuatBan; }
    int getBanThang() const { return tongBanThang; }

    void nhap()
    {
        cout << "\n--- NHẬP THÔNG TIN ĐỘI BÓNG ---\n";
        cout << "Mã đội: ";
        cin >> maDoi;
        cout << "Tên đội: ";
        cin >> ws;
        getline(cin, tenDoi);

        hlv = new HLV();
        hlv->nhap();

        int n;
        cout << "Số lượng cầu thủ: ";
        cin >> n;
        for (int i = 0; i < n; i++)
        {
            cout << "- Cầu thủ thứ " << i + 1 << ":\n";
            CauThu *ct = new CauThu();
            ct->nhap();
            danhSachCauThu.push_back(ct);
        }
    }

    void xuat()
    {
        cout << "\nĐội: " << tenDoi << " (Mã: " << maDoi << ")\n";
        if (hlv)
            hlv->xuat();
        cout << "Số điểm: " << score << " | HS: " << hieuSuatBan << " | Bàn thắng: " << tongBanThang << endl;
    }

    void capNhatChiSo(int banThang, int banThua)
    {
        soTranDaDau++;
        tongBanThang += banThang;
        tongBanThua += banThua;
        hieuSuatBan = tongBanThang - tongBanThua;

        if (banThang > banThua)
        {
            soTranThang++;
            score += 3;
        }
        else if (banThang == banThua)
        {
            soTranHoa++;
            score += 1;
        }
        else
        {
            soTranThua++;
        }
    }
};

// ================= LỚP TRẬN ĐẤU =================

class TranDau
{
private:
    Doi *doiA;
    Doi *doiB;
    int banThangA;
    int banThangB;
    bool isKnockout;

public:
    TranDau(Doi *a, Doi *b, bool knockout = false) : doiA(a), doiB(b), banThangA(0), banThangB(0), isKnockout(knockout) {}

    void thucHienTranDau()
    {
        cout << "Trận đấu: " << doiA->getTenDoi() << " vs " << doiB->getTenDoi() << endl;

        while (true)
        {
            cout << "Nhập bàn thắng của " << doiA->getTenDoi() << ": ";
            cin >> banThangA;
            cout << "Nhập bàn thắng của " << doiB->getTenDoi() << ": ";
            cin >> banThangB;

            if (isKnockout && banThangA == banThangB)
            {
                cout << "Vòng loại trực tiếp không được phép hòa. Vui lòng nhập lại kết quả (tính cả hiệp phụ/luân lưu)!\n";
            }
            else
            {
                break;
            }
        }

        doiA->capNhatChiSo(banThangA, banThangB);
        doiB->capNhatChiSo(banThangB, banThangA);

        cout << "Kết quả: " << doiA->getTenDoi() << " " << banThangA << " - " << banThangB << " " << doiB->getTenDoi() << "\n\n";
    }

    Doi *getNguoiThang()
    {
        if (banThangA > banThangB)
            return doiA;
        return doiB;
    }
};

// ================= LỚP GIẢI ĐẤU =================

class GiaiDau
{
private:
    vector<Doi *> danhSachDoi;

    // Hàm so sánh để sắp xếp bảng xếp hạng
    static bool soSanhDoi(Doi *a, Doi *b)
    {
        if (a->getScore() != b->getScore())
            return a->getScore() > b->getScore();
        if (a->getHieuSuat() != b->getHieuSuat())
            return a->getHieuSuat() > b->getHieuSuat();
        return a->getBanThang() > b->getBanThang();
    }

public:
    ~GiaiDau()
    {
        for (auto d : danhSachDoi)
            delete d;
    }

    void khoiTaoVaNhap()
    {
        cout << "=== KHỞI TẠO GIẢI ĐẤU ===\n";
        int n;
        cout << "Nhập số lượng đội tham gia (nên là 4 hoặc 8 để đá vòng trong): ";
        cin >> n;

        for (int i = 0; i < n; i++)
        {
            Doi *d = new Doi();
            d->nhap();
            danhSachDoi.push_back(d);
        }
    }

    void hienThiBangXepHang()
    {
        cout << "\n=========== BẢNG XẾP HẠNG ===========\n";
        sort(danhSachDoi.begin(), danhSachDoi.end(), soSanhDoi);
        int hang = 1;
        for (auto d : danhSachDoi)
        {
            cout << "Hạng " << hang++ << " | ";
            d->xuat();
        }
        cout << "======================================\n";
    }

    void vongLoai()
    {
        cout << "\n\n========== BẮT ĐẦU VÒNG LOẠI (VÒNG TRÒN 1 LƯỢT) ==========\n";
        int n = danhSachDoi.size();
        for (int i = 0; i < n - 1; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                TranDau tran(danhSachDoi[i], danhSachDoi[j], false);
                tran.thucHienTranDau();
            }
        }
        hienThiBangXepHang();
    }

    vector<Doi *> vongTrucTiep(vector<Doi *> cacDoi, string tenVong)
    {
        cout << "\n\n========== VÒNG " << tenVong << " ==========\n";
        vector<Doi *> doiChienThang;
        for (size_t i = 0; i < cacDoi.size(); i += 2)
        {
            if (i + 1 < cacDoi.size())
            {
                TranDau tran(cacDoi[i], cacDoi[i + 1], true);
                tran.thucHienTranDau();
                doiChienThang.push_back(tran.getNguoiThang());
            }
            else
            {
                doiChienThang.push_back(cacDoi[i]); // Đội lẻ tự động đi tiếp (nếu có)
            }
        }
        return doiChienThang;
    }

    void toChucKnockout()
    {
        // Lấy top 8 hoặc top 4 đội từ bảng xếp hạng
        int soDoiDiTiep = danhSachDoi.size() >= 8 ? 8 : (danhSachDoi.size() >= 4 ? 4 : 2);
        vector<Doi *> cacDoiVongTrong;

        cout << "\nDanh sách các đội lọt vào vòng trong:\n";
        for (int i = 0; i < soDoiDiTiep; i++)
        {
            cacDoiVongTrong.push_back(danhSachDoi[i]);
            cout << "- " << danhSachDoi[i]->getTenDoi() << "\n";
        }

        if (soDoiDiTiep == 8)
            cacDoiVongTrong = vongTrucTiep(cacDoiVongTrong, "TỨ KẾT");
        if (cacDoiVongTrong.size() == 4)
            cacDoiVongTrong = vongTrucTiep(cacDoiVongTrong, "BÁN KẾT");
        if (cacDoiVongTrong.size() == 2)
            cacDoiVongTrong = vongTrucTiep(cacDoiVongTrong, "CHUNG KẾT");

        if (cacDoiVongTrong.size() == 1)
        {
            cout << "\n\nCHÚC MỪNG NHÀ VÔ ĐỊCH: " << cacDoiVongTrong[0]->getTenDoi() << "\n";
        }
    }
};

// ================= HÀM MAIN =================

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    GiaiDau wc;
    wc.khoiTaoVaNhap();
    wc.vongLoai();
    wc.toChucKnockout();

    return 0;
}