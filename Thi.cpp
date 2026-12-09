// 2274801030088_Phạm Nguyễn Bá Minh.cpp : This file contains the 'main' function. Program execution begins and ends there.
// BAI THI K28 - 6 bai C++ trong 1 file
// Bien dich: g++ -std=c++17 K28_all.cpp -o K28
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdio>
#include <cctype>
#include <cmath>
#include <cwchar>
#include <limits>
#include <new>
#include <vector>
#include <string>
#define NOMINMAX
#include <windows.h>
#include <gdiplus.h>
#pragma comment(lib, "Gdiplus.lib")
using namespace std;

template <typename T>
bool readNumber(T& value) {
    while (!(cin >> value)) {
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gia tri khong hop le, vui long nhap lai: ";
    }
    return true;
}

// ==================== Task 1: Phan nguong anh xam ====================
namespace t1 {
    void applyThreshold(vector<vector<int>>& image, int T) {
        for (auto& row : image)
            for (int& p : row)
                p = (p >= T) ? 255 : 0;
    }

    bool getPngEncoder(CLSID& encoder) {
        UINT count = 0, size = 0;
        if (Gdiplus::GetImageEncodersSize(&count, &size) != Gdiplus::Ok || size == 0)
            return false;

        vector<BYTE> buffer(size);
        auto* codecs = reinterpret_cast<Gdiplus::ImageCodecInfo*>(buffer.data());
        if (Gdiplus::GetImageEncoders(count, size, codecs) != Gdiplus::Ok)
            return false;

        for (UINT i = 0; i < count; i++) {
            if (wcscmp(codecs[i].MimeType, L"image/png") == 0) {
                encoder = codecs[i].Clsid;
                return true;
            }
        }
        return false;
    }

    struct GdiPlusSession {
        ULONG_PTR token = 0;
        bool started;

        GdiPlusSession() {
            Gdiplus::GdiplusStartupInput input;
            started = Gdiplus::GdiplusStartup(&token, &input, nullptr) == Gdiplus::Ok;
        }

        ~GdiPlusSession() {
            if (started) Gdiplus::GdiplusShutdown(token);
        }
    };

    int run() {
        int T;
        cout << "Nhap nguong T (0-255, vi du 128): ";
        if (!(cin >> T) || T < 0 || T > 255) {
            cout << "Nguong khong hop le.\n";
            return 1;
        }

        GdiPlusSession session;
        if (!session.started) {
            cerr << "Khong khoi dong duoc bo xu ly anh.\n";
            return 1;
        }

        Gdiplus::Bitmap input(L"anh_xam.png");
        if (input.GetLastStatus() != Gdiplus::Ok) {
            cerr << "Khong mo duoc anh_xam.png trong thu muc chuong trinh.\n";
            return 1;
        }

        UINT w = input.GetWidth(), h = input.GetHeight();
        vector<vector<int>> image(h, vector<int>(w));
        for (UINT y = 0; y < h; y++) {
            for (UINT x = 0; x < w; x++) {
                Gdiplus::Color pixel;
                if (input.GetPixel(x, y, &pixel) != Gdiplus::Ok) {
                    cerr << "Khong doc duoc pixel anh.\n";
                    return 1;
                }
                image[y][x] = (299 * pixel.GetRed() + 587 * pixel.GetGreen()
                    + 114 * pixel.GetBlue()) / 1000;
            }
        }
        applyThreshold(image, T);

        Gdiplus::Bitmap output(w, h, PixelFormat24bppRGB);
        if (output.GetLastStatus() != Gdiplus::Ok) {
            cerr << "Khong tao duoc anh ket qua.\n";
            return 1;
        }
        for (UINT y = 0; y < h; y++) {
            for (UINT x = 0; x < w; x++) {
                BYTE value = static_cast<BYTE>(image[y][x]);
                if (output.SetPixel(x, y, Gdiplus::Color(value, value, value)) != Gdiplus::Ok) {
                    cerr << "Khong ghi duoc pixel anh.\n";
                    return 1;
                }
            }
        }

        CLSID pngEncoder;
        if (!getPngEncoder(pngEncoder)
            || output.Save(L"anh_nhi_phan.png", &pngEncoder, nullptr) != Gdiplus::Ok) {
            cerr << "Khong luu duoc anh_nhi_phan.png.\n";
            return 1;
        }
        cout << "Da luu anh ket qua: anh_nhi_phan.png (" << w << "x" << h << ")\n";
        return 0;
    }
} // namespace t1

// ==================== Task 2: Tic Tac Toe ====================
namespace t2 {
    // Task 2: Tro choi Tic Tac Toe cho 2 nguoi choi (text-based)

    char board[3][3];

    void initBoard() {
        char c = '1';
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                board[i][j] = c++;
    }

    void drawBoard() {
        cout << "\n";
        for (int i = 0; i < 3; i++) {
            cout << "     |     |     \n";
            cout << "  " << board[i][0] << "  |  " << board[i][1] << "  |  " << board[i][2] << "\n";
            cout << "     |     |     \n";
            if (i < 2) cout << "-----+-----+-----\n";
        }
        cout << "\n";
    }

    // Tra ve 'X' / 'O' neu co nguoi thang, 'D' neu hoa, ' ' neu chua ket thuc
    char checkWinner() {
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return board[i][0];
            if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return board[0][i];
        }
        if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return board[0][0];
        if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return board[0][2];

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board[i][j] != 'X' && board[i][j] != 'O') return ' ';
        return 'D';
    }

    bool makeMove(int pos, char mark) {
        if (pos < 1 || pos > 9) return false;
        int r = (pos - 1) / 3, c = (pos - 1) % 3;
        if (board[r][c] == 'X' || board[r][c] == 'O') return false;
        board[r][c] = mark;
        return true;
    }

    int run() {
        char again;
        do {
            initBoard();
            char player = 'X', result = ' ';
            while (result == ' ') {
                drawBoard();
                int pos;
                cout << "Nguoi choi " << player << ", chon o (1-9): ";
                if (!readNumber(pos)) return 1;
                if (!makeMove(pos, player)) {
                    cout << "Nuoc di khong hop le, thu lai!\n";
                    continue;
                }
                result = checkWinner();
                if (result == ' ') player = (player == 'X') ? 'O' : 'X';
            }
            drawBoard();
            if (result == 'D') cout << "Hai nguoi hoa!\n";
            else cout << "Chuc mung! Nguoi choi " << result << " thang!\n";

            cout << "Choi lai? (y/n): ";
            if (!(cin >> again)) return 1;
        } while (again == 'y' || again == 'Y');
        return 0;
    }
} // namespace t2

// ==================== Task 3: Hoc ba hoc sinh ====================
namespace t3 {
    // Task 3: Hoc ba hoc sinh - luu ho so trong file nhi phan

    class Student {
        int rollNo;
        char name[50];
        float marks[5];     // diem 5 mon
        float percentage;
        char grade;

        void calculate() {
            float sum = 0;
            for (int i = 0; i < 5; i++) sum += marks[i];
            percentage = sum / 5;
            if (percentage >= 90)      grade = 'A';
            else if (percentage >= 80) grade = 'B';
            else if (percentage >= 70) grade = 'C';
            else if (percentage >= 50) grade = 'D';
            else                       grade = 'F';
        }

    public:
        int getRollNo() const { return rollNo; }

        bool getData() {
            cout << "Ma so (roll no): ";
            if (!readNumber(rollNo)) return false;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ho ten: ";
            if (!cin.getline(name, 50)) return false;
            const char* subj[5] = { "Toan", "Ly", "Hoa", "Anh", "Tin" };
            for (int i = 0; i < 5; i++) {
                do {
                    cout << "Diem " << subj[i] << " (0-100): ";
                    if (!readNumber(marks[i])) return false;
                    if (!isfinite(marks[i]) || marks[i] < 0 || marks[i] > 100)
                        cout << "Diem phai trong khoang 0-100.\n";
                } while (!isfinite(marks[i]) || marks[i] < 0 || marks[i] > 100);
            }
            calculate();
            return true;
        }

        void showData() const {
            cout << "\nMa so    : " << rollNo
                << "\nHo ten   : " << name
                << "\nDiem     : ";
            for (int i = 0; i < 5; i++) cout << marks[i] << ' ';
            cout << fixed << setprecision(2)
                << "\nTrung binh: " << percentage
                << "\nXep loai : " << grade << "\n";
        }

        void showRow() const {
            cout << left << setw(8) << rollNo << setw(25) << name
                << right << setw(8) << fixed << setprecision(2) << percentage
                << setw(6) << grade << "\n";
        }
    };

    const char* FILE_NAME = "student.dat";

    void writeStudent() {
        Student st;
        if (!st.getData()) return;
        ofstream f(FILE_NAME, ios::binary | ios::app);
        if (!f) { cerr << "Khong mo duoc file hoc ba.\n"; return; }
        f.write(reinterpret_cast<char*>(&st), sizeof(st));
        if (!f) { cerr << "Khong ghi duoc ho so.\n"; return; }
        cout << "Da luu ho so.\n";
    }

    void displayAll() {
        ifstream f(FILE_NAME, ios::binary);
        if (!f) { cout << "Chua co du lieu.\n"; return; }
        Student st;
        cout << left << setw(8) << "MaSo" << setw(25) << "Ho ten"
            << right << setw(8) << "TB" << setw(6) << "Loai" << "\n";
        while (f.read(reinterpret_cast<char*>(&st), sizeof(st))) st.showRow();
    }

    void displayOne(int n) {
        ifstream f(FILE_NAME, ios::binary);
        if (!f) { cout << "Chua co du lieu.\n"; return; }
        Student st;
        bool found = false;
        while (f.read(reinterpret_cast<char*>(&st), sizeof(st)))
            if (st.getRollNo() == n) { st.showData(); found = true; }
        if (!found) cout << "Khong tim thay ma so " << n << "\n";
    }

    void modifyStudent(int n) {
        fstream f(FILE_NAME, ios::binary | ios::in | ios::out);
        if (!f) { cout << "Chua co du lieu.\n"; return; }
        Student st;
        while (f.read(reinterpret_cast<char*>(&st), sizeof(st))) {
            if (st.getRollNo() == n) {
                cout << "Nhap thong tin moi:\n";
                if (!st.getData()) return;
                f.seekp(-static_cast<streamoff>(sizeof(st)), ios::cur);
                f.write(reinterpret_cast<char*>(&st), sizeof(st));
                if (!f) { cerr << "Khong cap nhat duoc ho so.\n"; return; }
                cout << "Da cap nhat.\n";
                return;
            }
        }
        cout << "Khong tim thay ma so " << n << "\n";
    }

    void deleteStudent(int n) {
        ifstream in(FILE_NAME, ios::binary);
        if (!in) { cout << "Chua co du lieu.\n"; return; }
        ofstream out("temp.dat", ios::binary);
        Student st;
        bool found = false;
        while (in.read(reinterpret_cast<char*>(&st), sizeof(st))) {
            if (st.getRollNo() == n) found = true;
            else out.write(reinterpret_cast<char*>(&st), sizeof(st));
        }
        in.close(); out.close();
        if (!out) { cerr << "Khong ghi duoc file tam.\n"; return; }
        if (!found) {
            remove("temp.dat");
            cout << "Khong tim thay.\n";
            return;
        }
        if (!MoveFileExA("temp.dat", FILE_NAME, MOVEFILE_REPLACE_EXISTING)) {
            cerr << "Khong thay the duoc file hoc ba.\n";
            return;
        }
        cout << "Da xoa.\n";
    }

    int run() {
        int ch, n;
        do {
            cout << "\n===== HOC BA HOC SINH =====\n"
                << "1. Them ho so\n2. Xem tat ca\n3. Xem 1 hoc sinh\n"
                << "4. Sua ho so\n5. Xoa ho so\n0. Thoat\nChon: ";
            if (!readNumber(ch)) break;
            switch (ch) {
            case 1: writeStudent(); break;
            case 2: displayAll(); break;
            case 3: cout << "Nhap ma so: "; if (readNumber(n)) displayOne(n); break;
            case 4: cout << "Nhap ma so: "; if (readNumber(n)) modifyStudent(n); break;
            case 5: cout << "Nhap ma so: "; if (readNumber(n)) deleteStudent(n); break;
            }
        } while (ch != 0);
        return 0;
    }
} // namespace t3

// ==================== Task 4: Thanh toan sieu thi ====================
namespace t4 {
    // Task 4: He thong thanh toan sieu thi - menu, file nhi phan

    class Product {
        int pno;
        char name[50];
        float price, qty, tax, dis;
    public:
        bool create() {
            cout << "Ma san pham: ";
            if (!readNumber(pno)) return false;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ten san pham: ";
            if (!cin.getline(name, 50)) return false;

            cout << "Gia: ";
            if (!readNumber(price)) return false;
            while (!isfinite(price) || price < 0) {
                cout << "Gia phai la so khong am. Nhap lai: ";
                if (!readNumber(price)) return false;
            }

            cout << "So luong: ";
            if (!readNumber(qty)) return false;
            while (!isfinite(qty) || qty < 0) {
                cout << "So luong phai la so khong am. Nhap lai: ";
                if (!readNumber(qty)) return false;
            }

            cout << "Thue (%): ";
            if (!readNumber(tax)) return false;
            while (!isfinite(tax) || tax < 0 || tax > 100) {
                cout << "Thue phai trong khoang 0-100. Nhap lai: ";
                if (!readNumber(tax)) return false;
            }

            cout << "Chiet khau (%): ";
            if (!readNumber(dis)) return false;
            while (!isfinite(dis) || dis < 0 || dis > 100) {
                cout << "Chiet khau phai trong khoang 0-100. Nhap lai: ";
                if (!readNumber(dis)) return false;
            }
            return true;
        }
        void show() const {
            cout << "\nMa SP     : " << pno << "\nTen SP    : " << name
                << "\nGia       : " << price << "\nSo luong  : " << qty
                << "\nThue      : " << tax << "%\nChiet khau: " << dis << "%\n";
        }
        int   getPno()  const { return pno; }
        float getPrice()const { return price; }
        float getQty()  const { return qty; }
        float getTax()  const { return tax; }
        float getDis()  const { return dis; }
        const char* getName() const { return name; }
        void reduceQty(float q) { qty -= q; }
    };

    const char* FILE_NAME = "Shop.dat";

    void writeProduct() {
        Product p;
        if (!p.create()) return;
        ofstream f(FILE_NAME, ios::binary | ios::app);
        if (!f) { cerr << "Khong mo duoc file san pham.\n"; return; }
        f.write(reinterpret_cast<char*>(&p), sizeof(p));
        if (!f) { cerr << "Khong ghi duoc san pham.\n"; return; }
        cout << "Da them san pham.\n";
    }

    void displayAll() {
        ifstream f(FILE_NAME, ios::binary);
        if (!f) { cout << "Chua co du lieu.\n"; return; }
        Product p;
        cout << left << setw(8) << "MaSP" << setw(25) << "Ten"
            << setw(10) << "Gia" << setw(10) << "Giam(%)" << "\n";
        while (f.read(reinterpret_cast<char*>(&p), sizeof(p)))
            cout << left << setw(8) << p.getPno() << setw(25) << p.getName()
            << setw(10) << p.getPrice() << setw(10) << p.getDis() << "\n";
    }

    void displayOne(int n) {
        ifstream f(FILE_NAME, ios::binary);
        if (!f) { cout << "Chua co du lieu.\n"; return; }
        Product p;
        while (f.read(reinterpret_cast<char*>(&p), sizeof(p)))
            if (p.getPno() == n) { p.show(); return; }
        cout << "Khong tim thay san pham.\n";
    }

    void modifyProduct() {
        int n; cout << "Nhap ma SP can sua: ";
        if (!readNumber(n)) return;
        fstream f(FILE_NAME, ios::binary | ios::in | ios::out);
        if (!f) { cout << "Chua co du lieu.\n"; return; }
        Product p;
        while (f.read(reinterpret_cast<char*>(&p), sizeof(p))) {
            if (p.getPno() == n) {
                p.show();
                cout << "\nNhap thong tin moi:\n";
                if (!p.create()) return;
                f.seekp(-static_cast<streamoff>(sizeof(p)), ios::cur);
                f.write(reinterpret_cast<char*>(&p), sizeof(p));
                if (!f) { cerr << "Khong cap nhat duoc san pham.\n"; return; }
                cout << "Da cap nhat.\n";
                return;
            }
        }
        cout << "Khong tim thay san pham.\n";
    }

    void deleteProduct() {
        int n; cout << "Nhap ma SP can xoa: ";
        if (!readNumber(n)) return;
        ifstream in(FILE_NAME, ios::binary);
        if (!in) { cout << "Chua co du lieu.\n"; return; }
        ofstream out("Temp.dat", ios::binary);
        if (!out) { cerr << "Khong tao duoc file tam.\n"; return; }
        Product p; bool found = false;
        while (in.read(reinterpret_cast<char*>(&p), sizeof(p))) {
            if (p.getPno() == n) found = true;
            else out.write(reinterpret_cast<char*>(&p), sizeof(p));
        }
        in.close(); out.close();
        if (!out) { cerr << "Khong ghi duoc file tam.\n"; return; }
        if (!found) {
            remove("Temp.dat");
            cout << "Khong tim thay.\n";
            return;
        }
        if (!MoveFileExA("Temp.dat", FILE_NAME, MOVEFILE_REPLACE_EXISTING)) {
            cerr << "Khong thay the duoc file san pham.\n";
            return;
        }
        cout << "Da xoa.\n";
    }

    // Khach hang mua hang, tao hoa don
    void placeOrder() {
        ifstream chk(FILE_NAME, ios::binary);
        if (!chk) { cout << "Cua hang chua co san pham.\n"; return; }
        chk.close();

        int orderNo[50]; float quantity[50]; int c = 0;
        char more;
        displayAll();
        do {
            if (c == 50) {
                cout << "Chi nhan toi da 50 mat hang trong mot hoa don.\n";
                break;
            }
            cout << "\nNhap ma san pham: ";
            if (!readNumber(orderNo[c])) return;
            do {
                cout << "Nhap so luong (>0): ";
                if (!readNumber(quantity[c])) return;
                if (!isfinite(quantity[c]) || quantity[c] <= 0)
                    cout << "So luong phai lon hon 0.\n";
            } while (!isfinite(quantity[c]) || quantity[c] <= 0);
            c++;
            cout << "Mua tiep? (y/n): ";
            if (!(cin >> more)) return;
        } while (more == 'y' || more == 'Y');

        cout << "\n=============== HOA DON ===============\n"
            << left << setw(6) << "MaSP" << setw(20) << "Ten"
            << setw(8) << "SL" << setw(10) << "Gia"
            << setw(12) << "Thanh tien" << setw(12) << "Sau giam"
            << setw(14) << "Tong co thue" << "\n";

        float total = 0;
        fstream f(FILE_NAME, ios::binary | ios::in | ios::out);
        if (!f) { cerr << "Khong mo duoc file san pham de thanh toan.\n"; return; }
        for (int i = 0; i < c; i++) {
            f.clear(); f.seekg(0, ios::beg);
            Product p; bool found = false;
            while (f.read(reinterpret_cast<char*>(&p), sizeof(p))) {
                if (p.getPno() != orderNo[i]) continue;
                found = true;
                if (quantity[i] > p.getQty()) {
                    cout << "SP " << p.getPno() << " khong du hang (con " << p.getQty() << ")\n";
                    break;
                }
                float amount = p.getPrice() * quantity[i];
                float afterDis = amount - amount * p.getDis() / 100;
                float withTax = afterDis + afterDis * p.getTax() / 100;
                p.reduceQty(quantity[i]);
                f.seekp(-static_cast<streamoff>(sizeof(p)), ios::cur);
                f.write(reinterpret_cast<char*>(&p), sizeof(p));
                if (!f) { cerr << "Khong cap nhat duoc so luong ton kho.\n"; return; }
                total += withTax;
                cout << left << setw(6) << p.getPno() << setw(20) << p.getName()
                    << setw(8) << quantity[i] << setw(10) << p.getPrice()
                    << setw(12) << amount << setw(12) << afterDis
                    << setw(14) << withTax << "\n";
                break;
            }
            if (!found) cout << "Khong co san pham ma " << orderNo[i] << "\n";
        }
        cout << "---------------------------------------\n"
            << "TONG CONG (da gom thue, giam gia): " << fixed << setprecision(2) << total << "\n";
    }

    void adminMenu() {
        int ch, n;
        do {
            cout << "\n===== QUAN TRI =====\n1. Tao san pham\n2. Xem tat ca\n"
                << "3. Xem 1 san pham\n4. Sua san pham\n5. Xoa san pham\n"
                << "0. Quay lai\nChon: ";
            if (!readNumber(ch)) break;
            switch (ch) {
            case 1: writeProduct(); break;
            case 2: displayAll(); break;
            case 3: cout << "Nhap ma SP: "; if (readNumber(n)) displayOne(n); break;
            case 4: modifyProduct(); break;
            case 5: deleteProduct(); break;
            }
        } while (ch != 0);
    }

    int run() {
        int ch;
        do {
            cout << "\n===== SIEU THI =====\n1. Khach hang\n2. Quan tri vien\n0. Thoat\nChon: ";
            if (!readNumber(ch)) break;
            if (ch == 1) placeOrder();
            else if (ch == 2) {
                string pw;
                cout << "Mat khau: "; cin >> pw;
                if (pw == "admin") adminMenu();
                else cout << "Sai mat khau!\n";
            }
        } while (ch != 0);
        return 0;
    }
} // namespace t4

// ==================== Task 5: Tim max bang con tro ====================
namespace t5 {
    // Task 5: Dung con tro tim gia tri lon nhat cua tap du lieu

    int run() {
        int n;
        cout << "Nhap so phan tu: ";
        if (!readNumber(n)) return 1;
        if (n <= 0) { cout << "So phan tu khong hop le.\n"; return 1; }

        int* arr = new (nothrow) int[n];
        if (!arr) { cerr << "Khong du bo nho de tao mang.\n"; return 1; }
        for (int* p = arr; p < arr + n; p++) {
            cout << "Phan tu thu " << (p - arr + 1) << ": ";
            if (!readNumber(*p)) {
                delete[] arr;
                return 1;
            }
        }

        int* maxPtr = arr;
        for (int* p = arr + 1; p < arr + n; p++)
            if (*p > *maxPtr) maxPtr = p;

        cout << "Gia tri lon nhat: " << *maxPtr
            << " (vi tri " << (maxPtr - arr + 1) << ")\n";

        delete[] arr;
        return 0;
    }
} // namespace t5

// ==================== Task 6: Ghi file va doi chu hoa ====================
namespace t6 {
    // Task 6: Mo file two.txt, ghi noi dung, sau do chuyen thanh chu hoa

    bool uppercaseUtf8(string& text) {
        if (text.empty()) return true;
        if (text.size() > static_cast<size_t>(numeric_limits<int>::max())) return false;

        int sourceLength = static_cast<int>(text.size());
        int wideLength = MultiByteToWideChar(
            CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), sourceLength, nullptr, 0);
        if (wideLength == 0) return false;

        wstring wide(wideLength, L'\0');
        if (MultiByteToWideChar(
            CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), sourceLength,
            wide.data(), wideLength) != wideLength)
            return false;

        int upperLength = LCMapStringEx(
            L"vi-VN", LCMAP_UPPERCASE, wide.data(), wideLength,
            nullptr, 0, nullptr, nullptr, 0);
        if (upperLength == 0) return false;

        wstring upper(upperLength, L'\0');
        if (LCMapStringEx(
            L"vi-VN", LCMAP_UPPERCASE, wide.data(), wideLength,
            upper.data(), upperLength, nullptr, nullptr, 0) != upperLength)
            return false;

        int utf8Length = WideCharToMultiByte(
            CP_UTF8, WC_ERR_INVALID_CHARS, upper.data(), upperLength,
            nullptr, 0, nullptr, nullptr);
        if (utf8Length == 0) return false;

        string result(utf8Length, '\0');
        if (WideCharToMultiByte(
            CP_UTF8, WC_ERR_INVALID_CHARS, upper.data(), upperLength,
            result.data(), utf8Length, nullptr, nullptr) != utf8Length)
            return false;

        text = move(result);
        return true;
    }

    int run() {
        // 1. Ghi noi dung vao file
        ofstream out("two.txt");
        if (!out) { cerr << "Khong mo duoc two.txt\n"; return 1; }
        cout << "Nhap noi dung (ket thuc bang dong trong):\n";
        string line;
        while (getline(cin, line) && !line.empty())
            out << line << '\n';
        out.close();
        if (!out) { cerr << "Khong ghi duoc two.txt\n"; return 1; }

        // 2. Doc lai toan bo file
        ifstream in("two.txt");
        if (!in) { cerr << "Khong doc duoc two.txt\n"; return 1; }
        vector<string> lines;
        while (getline(in, line)) lines.push_back(line);
        in.close();
        if (!in.eof()) { cerr << "Loi khi doc two.txt\n"; return 1; }

        // 3. Chuyen thanh chu hoa va ghi de vao file
        for (auto& s : lines) {
            if (!uppercaseUtf8(s)) {
                cerr << "Noi dung two.txt khong dung ma hoa UTF-8.\n";
                return 1;
            }
        }
        ofstream res("two.txt");
        if (!res) { cerr << "Khong mo duoc two.txt de ghi ket qua\n"; return 1; }
        for (const auto& s : lines) res << s << '\n';
        res.close();
        if (!res) { cerr << "Khong ghi duoc ket qua vao two.txt\n"; return 1; }

        // 4. Hien thi ket qua
        cout << "\nNoi dung two.txt sau khi chuyen chu hoa:\n";
        ifstream chk("two.txt");
        while (getline(chk, line)) cout << line << '\n';
        return 0;
    }
} // namespace t6

int main() {
    int ch;
    do {
        cout << "\n========== MENU BAI THI K28 ==========\n"
            << "1. Phan nguong anh xam\n"
            << "2. Tic Tac Toe\n"
            << "3. Hoc ba hoc sinh\n"
            << "4. Thanh toan sieu thi\n"
            << "5. Tim gia tri lon nhat (con tro)\n"
            << "6. Ghi file two.txt va doi chu hoa\n"
            << "0. Thoat\nChon: ";
        if (!readNumber(ch)) break;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (ch) {
        case 1: t1::run(); break;
        case 2: t2::run(); break;
        case 3: t3::run(); break;
        case 4: t4::run(); break;
        case 5: t5::run(); break;
        case 6: t6::run(); break;
        case 0: break;
        default: cout << "Lua chon khong hop le!\n";
        }
    } while (ch != 0);
    return 0;
}

