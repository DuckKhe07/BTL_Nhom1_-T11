#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <cstring>
#include <cctype>
#include <sstream>

using namespace std;

// Hàm kiểm tra chuỗi bắt buộc phải có chữ cái, chỉ chứa chữ cái và khoảng trắng
bool kiemTraChuCaiVaKhoangTrang(const char* str) {
    if (strlen(str) == 0) return false;
    bool coChu = false;
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isalpha((unsigned char)str[i]) && str[i] != ' ') {
            return false;
        }
        if (isalpha((unsigned char)str[i])) {
            coChu = true; // Phải có ít nhất 1 chữ cái
        }
    }
    return coChu;
}

// Hàm chuyển chuỗi về chữ thường phục vụ tìm kiếm không phân biệt hoa/thường
void toLowerStr(char* str) {
    for(int i = 0; str[i]; i++){
        str[i] = tolower(str[i]);
    }
}

// Hàm so sánh 2 chuỗi không phân biệt chữ hoa, chữ thường
int soSanhKhongPhanBiet(const char* s1, const char* s2) {
    char a[256], b[256];
    strcpy(a, s1);
    strcpy(b, s2);
    toLowerStr(a);
    toLowerStr(b);
    return strcmp(a, b);
}

// Hàm kiểm tra định dạng ngày tháng năm (DD/MM/YYYY)
bool kiemTraDinhDangNgay(const char* dateStr, int& d, int& m, int& y) {
    if (sscanf(dateStr, "%d/%d/%d", &d, &m, &y) != 3) {
        return false;
    }
    if (m < 1 || m > 12) return false;
    if (y < 2000 || y > 2100) return false;

    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) {
        daysInMonth[2] = 29;
    }
    if (d < 1 || d > daysInMonth[m]) return false;

    return true;
}

// Hàm chuyển đổi định dạng ngày DD/MM/YYYY thành số nguyên (YYYYMMDD) để so sánh
int convertDateToInt(const char* dateStr) {
    int d = 0, m = 0, y = 0;
    sscanf(dateStr, "%d/%d/%d", &d, &m, &y);
    return y * 10000 + m * 100 + d;
}

// Cấu trúc Thông tin Sách (Kho sách)
typedef struct S {
    int maSach;       
    char tenSach[100];
    char theLoai[50];
    int soLuongTon;   
    int soLuongMuon;  
} Sach;

// Cấu trúc Phiếu Mượn
typedef struct PM {
    int maPhieu;
    int maSach;       
    char tenSach[100];
    char tenNguoiMuon[50];
    int soLuongMuon;  
    char ngayMuon[20];
    char hanMuon[20];
    char ngayTra[20];
    bool daTra;       // false: đang mượn, true: đã trả
} PhieuMuon;

struct Node {
    Sach data;
    Node* next;
};

struct NodePM {
    PhieuMuon data;
    NodePM* next;
};

class Library {
public:
    Node* head;       // Danh sách kho sách
    NodePM* headPM;   // Danh sách phiếu mượn
    int maxMaPhieu;   // Mã phiếu tự tăng
    void init();
    Node* createNode(Sach s);
    NodePM* createNodePM(PhieuMuon pm);
    void themSach(Node*& head, Sach s);
    void themPhieuMuon(NodePM*& headPM, PhieuMuon pm);
    void inDinhDangSach(Sach s);
    void hienThiDanhSach();
    void hienThiDanhSachMuon();
    Node* timKiemTheoMa(int ma);
    void suaThongTinSach();
    void muonSach();
    void traSach();
    void locTheoTheLoai();
    void sapXepTheoTen();
    void sapXepTheoTheLoai();
    void sapXepTheoSoLuongTon(); 
    void docFile(string filename);
    void ghiFile(string filename);
    void giaiPhongBoNho();
};

void Library::init() {
    head = NULL;
    headPM = NULL;
    maxMaPhieu = 0;
}

Node* Library::createNode(Sach s) {
    Node* newNode = new Node();
    newNode->data = s;
    newNode->next = NULL;
    return newNode;
}

NodePM* Library::createNodePM(PhieuMuon pm) {
    NodePM* newNode = new NodePM();
    newNode->data = pm;
    newNode->next = NULL;
    return newNode;
}

void Library::themSach(Node*& head, Sach s) {
    Node* newNode = createNode(s);
    if (head == NULL) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void Library::themPhieuMuon(NodePM*& headPM, PhieuMuon pm) {
    NodePM* newNode = createNodePM(pm);
    if (headPM == NULL) {
        headPM = newNode;
        return;
    }
    NodePM* temp = headPM;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void Library::inDinhDangSach(Sach s) {
    cout << left << setw(12) << s.maSach
         << setw(42) << s.tenSach       
         << setw(22) << s.theLoai       
         << setw(12) << s.soLuongTon
         << setw(12) << s.soLuongMuon << endl;
}

void Library::hienThiDanhSach() {
    if (head == NULL) {
        cout << "\n[!] Danh sach sach hien dang rong!\n";
        return;
    }
    cout << "\n====================================== DANH SACH SACH ======================================\n";
    cout << left << setw(12) << "Ma Sach"
         << setw(42) << "Ten Sach"
         << setw(22) << "The Loai"
         << setw(12) << "Ton Kho"
         << setw(12) << "Da Muon" << endl;
    cout << string(100, '-') << endl;
    
    Node* temp = head;
    while (temp != NULL) {
        inDinhDangSach(temp->data);
        temp = temp->next;
    }
    cout << string(100, '=') << endl;
}

void Library::hienThiDanhSachMuon() {
    if (headPM == NULL) {
        cout << "\n[!] Hien tai khong co cuon sach nao dang duoc muon trong he thong!\n";
        return;
    }
    
    bool found = false;
    cout << "\n========================================= DANH SACH SACH DANG MUON =========================================\n";
    cout << left << setw(20) << "Nguoi Muon"
         << setw(12) << "Ma Sach"
         << setw(38) << "Ten Sach"       // Tăng độ rộng cột Tên Sách lên 38 để không bị lấn chữ
         << setw(10) << "SL Muon"
         << setw(15) << "Ngay Muon"
         << setw(15) << "Han Tra Sach" << endl;
    cout << string(110, '-') << endl;    // Tăng độ dài đường kẻ lên 110 cho cân đối

    NodePM* temp = headPM;
    while (temp != NULL) {
        if (!temp->data.daTra) {
            cout << left << setw(20) << temp->data.tenNguoiMuon
                 << setw(12) << temp->data.maSach
                 << setw(38) << temp->data.tenSach       // Khớp độ rộng 38 với tiêu đề
                 << setw(10) << temp->data.soLuongMuon
                 << setw(15) << temp->data.ngayMuon
                 << setw(15) << temp->data.hanMuon << endl;
            found = true;
        }
        temp = temp->next;
    }
    cout << string(110, '=') << endl;    // Khớp độ dài đường kẻ kết thúc bảng lên 110

    if (!found) {
        cout << "[!] Hien tai khong co cuon sach nao dang duoc muon trong he thong!\n";
    }
}

Node* Library::timKiemTheoMa(int ma) { 
    Node* temp = head; 
    while (temp != NULL) { 
        if (temp->data.maSach == ma) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

void Library::suaThongTinSach() {
    if (head == NULL) {
        cout << "\n[!] Danh sach sach hien dang rong!\n";
        return;
    }

    Node* target = NULL;
    int ma;

    while (true) {
        cout << "Nhap ma sach muon sua (so nguyen > 0): ";
        if (cin >> ma && ma > 0) {
            cin.ignore(10000, '\n');
            target = timKiemTheoMa(ma);
            if (target == NULL) {
                cout << "[!] Khong tim thay sach co ma " << ma << " trong he thong. Vui long nhap lai!\n";
            } else {
                break;
            }
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Ma sach phai la so nguyen lon hon 0 (khong chua chu cai/ky tu dac biet). Vui long nhap lai!\n";
        }
    }

    char tenMoi[100];
    while (true) {
        cout << "Nhap ten sach moi (chi chua chu cai va khoang trang): ";
        cin.getline(tenMoi, 100);
        if (!kiemTraChuCaiVaKhoangTrang(tenMoi)) {
            cout << "[!] Ten sach chi duoc bao gom chu cai va khoang trang (khong chua so/ky tu dac biet). Vui long nhap lai!\n";
            continue;
        }
        bool trung = false;
        Node* temp = head;
        while (temp != NULL) {
            if (soSanhKhongPhanBiet(temp->data.tenSach, tenMoi) == 0 && temp != target) {
                trung = true;
                break;
            }
            temp = temp->next;
        }
        if (trung) {
            cout << "[!] Ten sach da ton tai trong he thong. Vui long nhap lai!\n";
        } else {
            strcpy(target->data.tenSach, tenMoi);
            NodePM* pm = headPM;
            while (pm != NULL) {
                if (pm->data.maSach == target->data.maSach) {
                    strcpy(pm->data.tenSach, tenMoi);
                }
                pm = pm->next;
            }
            break;
        }
    }

    char theLoaiMoi[50];
    while (true) {
        cout << "Nhap the loai moi (chi chua chu cai va khoang trang): ";
        cin.getline(theLoaiMoi, 50);
        if (!kiemTraChuCaiVaKhoangTrang(theLoaiMoi)) {
            cout << "[!] The loai chi duoc bao gom chu cai va khoang trang (khong chua so/ky tu dac biet). Vui long nhap lai!\n";
            continue;
        } else {
            strcpy(target->data.theLoai, theLoaiMoi);
            break;
        }
    }
    cout << "[+] Cap nhat thong tin sach thanh cong!\n";
}

void Library::muonSach() {
    if (head == NULL) {
        cout << "\n[!] Danh sach sach hien dang rong!\n";
        return;
    }

    Node* p = NULL;
    int ma;

    while (true) {
        cout << "Nhap ma sach can muon (so nguyen > 0): ";
        if (cin >> ma && ma > 0) {
            cin.ignore(10000, '\n');
            p = timKiemTheoMa(ma);
            if (p == NULL) {
                cout << "[!] Khong tim thay sach trong kho. Vui long nhap lai!\n";
            } else if (p->data.soLuongTon <= 0) {
                cout << "[!] Sach nay da het (Ton kho = 0), khong the muon. Vui long nhap ma sach khac!\n";
            } else {
                break;
            }
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Ma sach phai la so nguyen lon hon 0. Vui long nhap lai!\n";
        }
    }

    int slMuon = 0;
    while (true) {
        cout << "Nhap so luong sach muon (Ton kho hien co: " << p->data.soLuongTon << "): ";
        if (!(cin >> slMuon) || slMuon <= 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] So luong muon phai la so nguyen lon hon 0. Vui long nhap lai!\n";
        } else if (slMuon > p->data.soLuongTon) {
            cin.ignore(10000, '\n');
            cout << "[!] So luong muon vuot qua so luong ton kho hien co (" << p->data.soLuongTon << "). Vui long nhap lai!\n";
        } else {
            cin.ignore(10000, '\n');
            break;
        }
    }

    PhieuMuon pm;
    maxMaPhieu++;
    pm.maPhieu = maxMaPhieu;
    pm.maSach = p->data.maSach;
    strcpy(pm.tenSach, p->data.tenSach);
    pm.soLuongMuon = slMuon;
    pm.daTra = false;
    strcpy(pm.ngayTra, "N/A");

    int d1, m1, y1, d2, m2, y2;
    
    while (true) {
        cout << "Nhap ten nguoi muon (chi chua chu cai va khoang trang): ";
        cin.getline(pm.tenNguoiMuon, 50);
        if (kiemTraChuCaiVaKhoangTrang(pm.tenNguoiMuon)) break;
        cout << "[!] Ten nguoi muon chi duoc bao gom chu cai va khoang trang. Vui long nhap lai!\n";
    }

    while (true) {
        cout << "Nhap ngay muon (vd: DD/MM/YYYY): ";
        cin.getline(pm.ngayMuon, 20);
        if (kiemTraDinhDangNgay(pm.ngayMuon, d1, m1, y1)) {
            break;
        }
        cout << "[!] Dinh dang ngay muon khong hop le hoac sai ngay/thang/nam. Vui long nhap lai!\n";
    }

    while (true) {
        cout << "Nhap han tra sach (vd: DD/MM/YYYY): ";
        cin.getline(pm.hanMuon, 20);
        if (kiemTraDinhDangNgay(pm.hanMuon, d2, m2, y2)) {
            int ngayMInt = y1 * 10000 + m1 * 100 + d1;
            int hanTraInt = y2 * 10000 + m2 * 100 + d2;
            if (hanTraInt >= ngayMInt) {
                break;
            } else {
                cout << "[!] Han tra sach khong duoc dung truoc ngay muon. Vui long nhap lai!\n";
            }
        } else {
            cout << "[!] Dinh dang han tra sach khong hop le hoac sai ngay/thang/nam. Vui long nhap lai!\n";
        }
    }

    p->data.soLuongTon -= slMuon;
    p->data.soLuongMuon += slMuon;
    
    themPhieuMuon(headPM, pm);

    cout << "\n======================== PHIEU MUON SACH ========================\n";
    cout << " - Nguoi muon     : " << pm.tenNguoiMuon << "\n";
    cout << " - Ma sach        : " << pm.maSach << "\n";
    cout << " - Ten sach       : " << pm.tenSach << "\n";
    cout << " - So luong muon  : " << pm.soLuongMuon << " cuon\n";
    cout << " - Ngay muon      : " << pm.ngayMuon << "\n";
    cout << " - Han tra sach   : " << pm.hanMuon << "\n";
    cout << "-----------------------------------------------------------------\n";
    cout << " [+] Muon sach thanh cong!\n";
    cout << "=================================================================\n";
}

void Library::traSach() {
    if (headPM == NULL) {
        cout << "\n[!] Hien tai khong co cuon sach nao dang duoc muon trong he thong!\n";
        return;
    }

    Node* pSach = NULL;
    NodePM* activePMs[100];
    int countPM = 0;
    int ma;

    while (true) {
        cout << "Nhap ma sach can tra (so nguyen > 0): ";
        if (cin >> ma && ma > 0) {
            cin.ignore(10000, '\n');
            pSach = timKiemTheoMa(ma);
            if (pSach == NULL) {
                cout << "[!] Khong tim thay sach co ma " << ma << " trong kho va phieu muon. Vui long nhap lai!\n";
                continue;
            }

            countPM = 0;
            NodePM* curr = headPM;
            while (curr != NULL) {
                if (!curr->data.daTra && curr->data.maSach == ma) {
                    activePMs[countPM++] = curr;
                }
                curr = curr->next;
            }

            if (countPM == 0) {
                cout << "[!] Khong co luot muon nao dang hoat dong cho sach co ma " << ma << ". Vui long nhap lai!\n";
            } else {
                break;
            }
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Ma sach phai la so nguyen lon hon 0. Vui long nhap lai!\n";
        }
    }

    NodePM* targetPM = NULL;
    if (countPM == 1) {
        targetPM = activePMs[0];
    } else {
        cout << "\nTim thay " << countPM << " luot muon cho sach [" << ma << "]:\n";
        for (int i = 0; i < countPM; i++) {
            cout << " " << i + 1 << ". Nguoi muon: " << activePMs[i]->data.tenNguoiMuon 
                 << " | SL: " << activePMs[i]->data.soLuongMuon 
                 << " | Ngay muon: " << activePMs[i]->data.ngayMuon << endl;
        }
        int chon = 0;
        while (true) {
            cout << "Chon luot muon can tra (1->" << countPM << "): ";
            if (cin >> chon && chon >= 1 && chon <= countPM) {
                cin.ignore(10000, '\n');
                targetPM = activePMs[chon - 1];
                break;
            } else {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[!] Lua chon khong hop le. Vui long chon lai!\n";
            }
        }
    }

    char ngayT[20];
    int d3, m3, y3;
    
    while (true) {
        cout << "Nhap ngay tra sach thuc te (vd: DD/MM/YYYY): ";
        cin.getline(ngayT, 20);
        if (kiemTraDinhDangNgay(ngayT, d3, m3, y3)) {
            int ngayMuonInt = convertDateToInt(targetPM->data.ngayMuon);
            int ngayTraInt = y3 * 10000 + m3 * 100 + d3;
            if (ngayTraInt >= ngayMuonInt) {
                break;
            } else {
                cout << "[!] Ngay tra sach thuc te khong duoc truoc ngay muon (" << targetPM->data.ngayMuon << "). Nhap lai!\n";
            }
        } else {
            cout << "[!] Dinh dang ngay tra sach khong hop le hoac sai ngay/thang/nam. Vui long nhap lai!\n";
        }
    }

    strcpy(targetPM->data.ngayTra, ngayT);
    targetPM->data.daTra = true;

    int ngayTraInt = convertDateToInt(targetPM->data.ngayTra);
    int hanTraInt = convertDateToInt(targetPM->data.hanMuon);

    pSach->data.soLuongMuon -= targetPM->data.soLuongMuon;
    pSach->data.soLuongTon += targetPM->data.soLuongMuon;
    if (pSach->data.soLuongMuon < 0) pSach->data.soLuongMuon = 0;

    cout << "\n======================== PHIEU XAC NHAN TRA SACH ========================\n";
    cout << " - Ma sach        : " << targetPM->data.maSach << "\n";
    cout << " - Ten sach       : " << targetPM->data.tenSach << "\n";
    cout << " - Nguoi muon     : " << targetPM->data.tenNguoiMuon << "\n";
    cout << " - So luong tra   : " << targetPM->data.soLuongMuon << " cuon\n";
    cout << " - Ngay muon      : " << targetPM->data.ngayMuon << "\n";
    cout << " - Han tra sach   : " << targetPM->data.hanMuon << "\n";
    cout << " - Thuc te tra    : " << targetPM->data.ngayTra << "\n";
    cout << "-------------------------------------------------------------------------\n";

    if (ngayTraInt <= hanTraInt) {
        cout << " [V] TRANG THAI: TRA SACH DUNG HAN!\n";
        cout << "     Cam on ban (" << targetPM->data.tenNguoiMuon << ") da hoan tra dung thoi gian quy dinh.\n";
        cout << "     [+] Tra sach thanh cong!\n";
    } else {
        cout << " [X] TRANG THAI: TRA SACH CHAM (TRE HAN)!\n";
        cout << "     [!] Canh bao: Ngay tra (" << targetPM->data.ngayTra << ") lon hon han tra sach (" << targetPM->data.hanMuon << ").\n";
        cout << "     [!] Thong bao: Yeu cau nguoi muon thanh toan them tien do tra sach cham (phu phi)!\n";
        cout << "     [+] Tra sach thanh cong!\n";
    }
    cout << "=========================================================================\n";
}

void Library::sapXepTheoTen() {
    for (Node* i = head; i != NULL && i->next != NULL; i = i->next) {
        Node* minNode = i;
        for (Node* j = i->next; j != NULL; j = j->next) {
            if (strcmp(j->data.tenSach, minNode->data.tenSach) < 0) {
                minNode = j;
            }
        }
        if (minNode != i) {
            swap(i->data, minNode->data);
        }
    }
    cout << "[+] Da sap xep danh sach theo ten (A-Z)!\n";
}

void Library::sapXepTheoTheLoai() {
    for (Node* i = head; i != NULL && i->next != NULL; i = i->next) {
        Node* minNode = i;
        for (Node* j = i->next; j != NULL; j = j->next) {
            if (strcmp(j->data.theLoai, minNode->data.theLoai) < 0) {
                minNode = j;
            }
        }
        if (minNode != i) {
            swap(i->data, minNode->data);
        }
    }
    cout << "[+] Da sap xep danh sach theo the loai (A-Z)!\n";
}

void Library::sapXepTheoSoLuongTon() {
    for (Node* i = head; i != NULL && i->next != NULL; i = i->next) {
        Node* maxNode = i;
        for (Node* j = i->next; j != NULL; j = j->next) {
            if (j->data.soLuongTon > maxNode->data.soLuongTon) {
                maxNode = j;
            }
        }
        if (maxNode != i) {
            swap(i->data, maxNode->data);
        }
    }
    cout << "[+] Da sap xep danh sach theo so luong ton kho (Giam dan)!\n";
}

void Library::locTheoTheLoai() {
    if (head == NULL) {
        cout << "\n[!] Danh sach sach hien dang rong!\n";
        return;
    }

    cout << "\n==================== DANH SACH CAC THE LOAI TRONG THU VIEN ====================\n";
    Node* temp = head;
    int stt = 1;
    while (temp != NULL) {
        bool daTonTai = false;
        Node* check = head;
        while (check != temp) {
            if (soSanhKhongPhanBiet(check->data.theLoai, temp->data.theLoai) == 0) {
                daTonTai = true;
                break;
            }
            check = check->next;
        }
        if (!daTonTai) {
            cout << " " << stt++ << ". " << temp->data.theLoai << endl;
        }
        temp = temp->next;
    }
    cout << "==============================================================================\n";

    char keyword[50];
    
    while (true) {
        cout << "Nhap the loai muon loc: ";
        cin.getline(keyword, 50);

        if (!kiemTraChuCaiVaKhoangTrang(keyword)) {
            cout << "[!] The loai khong duoc de trong, khong duoc chi chua phim cach hoac ky tu dac biet/so. Vui long nhap lai!\n";
            continue;
        }

        char lowerKeyword[50];
        strcpy(lowerKeyword, keyword);
        toLowerStr(lowerKeyword);

        bool found = false;
        Node *test = head;
        while (test != NULL) {
            char lowerTheLoai[50];
            strcpy(lowerTheLoai, test->data.theLoai);
            toLowerStr(lowerTheLoai);

            if (strstr(lowerTheLoai, lowerKeyword) != NULL) {
                found = true;
                break;
            }
            test = test->next;
        }

        if (!found) {
            cout << "[!] Nhap sai the loai hoac khong tim thay the loai nay trong he thong. Vui long nhap lai!\n";
        } else {
            cout << "\n============================== KET QUA LOC THEO THE LOAI ==============================\n";
            cout << left << setw(12) << "Ma Sach"
                 << setw(42) << "Ten Sach"
                 << setw(22) << "The Loai"
                 << setw(12) << "Ton Kho"
                 << setw(12) << "Da Muon" << endl;
            cout << string(100, '-') << endl;

            test = head;
            while (test != NULL) {
                char lowerTheLoai[50];
                strcpy(lowerTheLoai, test->data.theLoai);
                toLowerStr(lowerTheLoai);

                if (strstr(lowerTheLoai, lowerKeyword) != NULL) {
                    inDinhDangSach(test->data);
                }
                test = test->next;
            }
            cout << string(100, '=') << endl;
            break;
        }
    }
}

void Library::docFile(string filename) {
    ifstream file(filename); 
    if (!file.is_open()) {
        cout << "[!] Khong the mo file " << filename << " (Hoac file chua ton tai).\n";
        return;
    }
    giaiPhongBoNho();
    
    string line;
    int mode = 0; // 1: [SACH], 2: [PHIEU_MUON]

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        if (line == "[SACH]") {
            mode = 1;
            continue;
        } else if (line == "[PHIEU_MUON]") {
            mode = 2;
            continue;
        }

        if (mode == 1) { // Đọc phần kho sách
            Sach s;
            s.maSach = atoi(line.c_str());

            if (!getline(file, line)) break;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            strcpy(s.tenSach, line.c_str());

            if (!getline(file, line)) break;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            strcpy(s.theLoai, line.c_str());

            if (!getline(file, line)) break;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            stringstream ss(line);
            ss >> s.soLuongTon >> s.soLuongMuon;

            themSach(head, s);
        }
        else if (mode == 2) { // Đọc phần phiếu mượn
            PhieuMuon pm;
            pm.maPhieu = atoi(line.c_str());
            if (pm.maPhieu > maxMaPhieu) maxMaPhieu = pm.maPhieu;

            if (!getline(file, line)) break;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            pm.maSach = atoi(line.c_str());

            if (!getline(file, line)) break;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            strcpy(pm.tenSach, line.c_str());

            if (!getline(file, line)) break;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            strcpy(pm.tenNguoiMuon, line.c_str());

            if (!getline(file, line)) break;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            pm.soLuongMuon = atoi(line.c_str());

            if (!getline(file, line)) break;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            strcpy(pm.ngayMuon, line.c_str());

            if (!getline(file, line)) break;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            strcpy(pm.hanMuon, line.c_str());

            if (!getline(file, line)) break;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            strcpy(pm.ngayTra, line.c_str());

            if (!getline(file, line)) break;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            pm.daTra = (atoi(line.c_str()) == 1);

            themPhieuMuon(headPM, pm);
        }
    }
    file.close(); 
    cout << "[+] Doc du lieu tu file " << filename << " thanh cong!\n";
}

void Library::ghiFile(string filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "[!] Khong the tao/mo file de ghi!\n";
        return;
    }
    
    file << "[SACH]\n";
    Node* temp = head;
    while (temp != NULL) {
        file << temp->data.maSach << "\n"
             << temp->data.tenSach << "\n"
             << temp->data.theLoai << "\n"
             << temp->data.soLuongTon << " " << temp->data.soLuongMuon << "\n";
        temp = temp->next;
    }

    file << "[PHIEU_MUON]\n";
    NodePM* tempPM = headPM;
    while (tempPM != NULL) {
        file << tempPM->data.maPhieu << "\n"
             << tempPM->data.maSach << "\n"
             << tempPM->data.tenSach << "\n"
             << tempPM->data.tenNguoiMuon << "\n"
             << tempPM->data.soLuongMuon << "\n"
             << tempPM->data.ngayMuon << "\n"
             << tempPM->data.hanMuon << "\n"
             << tempPM->data.ngayTra << "\n"
             << (tempPM->data.daTra ? 1 : 0) << "\n";
        tempPM = tempPM->next;
    }

    file.close();
    cout << "[+] Luu du lieu vao file " << filename << " thanh cong!\n";
}

void Library::giaiPhongBoNho() {
    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    while (headPM != NULL) {
        NodePM* temp = headPM;
        headPM = headPM->next;
        delete temp;
    }
}

int main(){
    Library L;
    string filename = "ThuVienSachCuaNhom1.txt";
    L.init();
    int choise;
    L.docFile(filename);
    cout << "[!] (Recommend: Click 1 and enter de co the xem kho sach truoc khi su dung dich vu)\n" ;
    do {
        cout << "\n================ HE THONG QUAN LY KHO SACH ================\n";
        cout << "1. Hien thi danh sach sach\n";
        cout << "2. Them sach moi\n";
        cout << "3. Sua thong tin sach\n";
        cout << "4. Muon sach\n";
        cout << "5. Tra sach\n";
        cout << "6. Loc sach theo the loai\n";
        cout << "7. Sap xep sach theo ten (A-Z)\n";
        cout << "8. Sap xep sach theo the loai (A-Z)\n";
        cout << "9. Sap xep sach theo so luong ton (Giam dan)\n";
        cout << "10. Hien thi danh sach dang muon sach\n";
        cout << "11. Luu danh sach vao file\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "-----------------------------------------------------------\n";
        cout << "Nhap lua chon cua ban: ";
        
        if (!(cin >> choise)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Lua chon khong hop le. Vui long chon lai!\n";
            choise = -1;
            continue;
        }

        switch (choise) {
            case 1:
                L.hienThiDanhSach();
                break;
            case 2: {
                Sach s;
                while (true) {
                    cout << "Nhap ma sach (so nguyen > 0, khong bat dau bang 0): ";
                    int tempMa;
                    if (cin >> tempMa && tempMa > 0) {
                        cin.ignore(10000, '\n');
                        bool trung = false;
                        Node* temp = L.head;
                        while (temp != NULL) {
                            if (temp->data.maSach == tempMa) {
                                trung = true;
                                break;
                            }
                            temp = temp->next;
                        }
                        if (trung) {
                            cout << "[!] Ma sach da ton tai trong he thong. Vui long nhap lai!\n";
                        } else {
                            s.maSach = tempMa;
                            break;
                        }
                    } else {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "[!] Ma sach phai la so nguyen lon hon 0 (khong chua chu cai/ky tu dac biet). Vui long nhap lai!\n";
                    }
                }

                while (true) {
                    cout << "Nhap ten sach (chi bao gom chu cai va khoang trang, khong trung): ";
                    cin.getline(s.tenSach, 100);
                    if (!kiemTraChuCaiVaKhoangTrang(s.tenSach)) {
                        cout << "[!] Ten sach chi duoc bao gom chu cai va khoang trang (khong chua so/ky tu dac biet). Vui long nhap lai!\n";
                        continue;
                    }
                    bool trung = false;
                    Node* temp = L.head;
                    while (temp != NULL) {
                        if (soSanhKhongPhanBiet(temp->data.tenSach, s.tenSach) == 0) {
                            trung = true;
                            break;
                        }
                        temp = temp->next;
                    }
                    if (trung) {
                        cout << "[!] Ten sach da ton tai trong he thong. Vui long nhap lai!\n";
                    } else {
                        break;
                    }
                }

                while (true) {
                    cout << "Nhap the loai (chi bao gom chu cai va khoang trang): ";
                    cin.getline(s.theLoai, 50);
                    if (!kiemTraChuCaiVaKhoangTrang(s.theLoai)) {
                        cout << "[!] The loai chi duoc bao gom chu cai va khoang trang (khong chua so/ky tu dac biet). Vui long nhap lai!\n";
                        continue;
                    } else {
                        break;
                    }
                }

                while (true) {
                    cout << "Nhap so luong ton kho (> 0): ";
                    cin >> s.soLuongTon;
                    if (cin.fail() || s.soLuongTon <= 0) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "[!] So luong ton phai la so nguyen lon hon 0. Vui long nhap lai!\n";
                    } else {
                        cin.ignore();
                        break;
                    }
                }

                s.soLuongMuon = 0;
                L.themSach(L.head, s);
                cout << "[+] Them sach thanh cong!\n";
                break;
            }
            case 3:
                L.suaThongTinSach();
                break;
            case 4:
                L.muonSach();
                break;
            case 5:
                L.traSach();
                break;
            case 6:
                cin.ignore(10000, '\n');
                L.locTheoTheLoai();
                break;
            case 7:
                L.sapXepTheoTen();
                L.hienThiDanhSach();
                break;
            case 8:
                L.sapXepTheoTheLoai();
                L.hienThiDanhSach();
                break;
            case 9:
                L.sapXepTheoSoLuongTon(); 
                L.hienThiDanhSach();
                break;
            case 10:
                L.hienThiDanhSachMuon(); 
                break;
            case 11:
                L.ghiFile(filename);
                break;
            case 0:
                L.ghiFile(filename);
                L.giaiPhongBoNho();
                cout << "Cam on ban da su dung chuong trinh!\n";
                break;
            default:
                cout << "[!] Lua chon khong hop le. Vui long chon lai!\n";
        }
    } while (choise != 0);
    return 0;
}