#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// 1. Khai báo cấu trúc dữ liệu
struct File {
    string name;
    double size;   // Đơn vị: GB
    int timestamp; // Giả định số nguyên (ví dụ: YYYYMMDD)
};

struct Node {
    File data;
    Node* next;
};

struct LinkedList {
    Node* head = nullptr;

    // 2. Chèn file (Copy/Paste) - Sắp xếp theo thời gian
    void insertFile(string name, double size, int time) {
        File newFile = {name, size, time};
        Node* newNode = new Node{newFile, nullptr};

        if (!head || head->data.timestamp > time) {
            newNode->next = head;
            head = newNode;
            return;
        }

        Node* curr = head;
        while (curr->next && curr->next->data.timestamp < time) {
            curr = curr->next;
        }
        newNode->next = curr->next;
        curr->next = newNode;
    }

    // 3. Tính tổng kích thước
    double getTotalSize() {
        double total = 0;
        Node* temp = head;
        while (temp) {
            total += temp->data.size;
            temp = temp->next;
        }
        return total;
    }

    // 4. Xóa file nhỏ nhất
    void removeSmallest() {
        if (!head) return;

        Node *minNode = head, *prevMin = nullptr;
        Node *curr = head, *prev = nullptr;
        double minSize = head->data.size;

        while (curr) {
            if (curr->data.size < minSize) {
                minSize = curr->data.size;
                minNode = curr;
                prevMin = prev;
            }
            prev = curr;
            curr = curr->next;
        }

        cout << "   [!] Da xoa file: " << minNode->data.name << " (" << minNode->data.size << " GB)" << endl;

        if (minNode == head) head = head->next;
        else prevMin->next = minNode->next;
        
        delete minNode;
    }

    // 5. In danh sách
    void printList() {
        if (!head) {
            cout << "Thu muc dang trong!" << endl;
            return;
        }
        Node* temp = head;
        cout << "\n" << left << setw(20) << "Ten File" << setw(15) << "Kich thuoc(GB)" << "Thoi gian" << endl;
        cout << string(45, '-') << endl;
        while (temp) {
            cout << left << setw(20) << temp->data.name 
                 << setw(15) << temp->data.size 
                 << temp->data.timestamp << endl;
            temp = temp->next;
        }
        cout << "=> Tong dung luong: " << getTotalSize() << " GB" << endl;
    }
};

// --- CHƯƠNG TRÌNH CHÍNH VỚI MENU ---
int main() {
    LinkedList myFolder;
    int choice;
    string name;
    double size;
    int time;

    do {
        cout << "\n========= MENU QUAN LY FILE =========" << endl;
        cout << "1. Them file vao thu muc (Copy/Paste)" << endl;
        cout << "2. Hien thi danh sach file (Theo thoi gian)" << endl;
        cout << "3. Tinh tong kich thuoc thu muc" << endl;
        cout << "4. Toi uu hoa de sao luu vao USB 32GB" << endl;
        cout << "0. Thoat" << endl;
        cout << "Nhap lua chon cua ban: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Nhap ten file: "; cin.ignore(); getline(cin, name);
                cout << "Nhap kich thuoc (GB): "; cin >> size;
                cout << "Nhap thoi gian (dang so YYYYMMDD): "; cin >> time;
                myFolder.insertFile(name, size, time);
                cout << "-> Them file thanh cong!" << endl;
                break;
            case 2:
                cout << "\n--- DANH SACH FILE HIEN TAI ---";
                myFolder.printList();
                break;
            case 3:
                cout << "\nTong dung luong thu muc: " << myFolder.getTotalSize() << " GB" << endl;
                break;
            case 4:
                cout << "\n--- DANG TOI UU HOA CHO USB 32GB ---" << endl;
                if (myFolder.getTotalSize() <= 32.0) {
                    cout << "Dung luong hop le (<= 32GB). Khong can xoa file." << endl;
                } else {
                    while (myFolder.getTotalSize() > 32.0 && myFolder.head != nullptr) {
                        myFolder.removeSmallest();
                    }
                    cout << "Toi uu hoan tat!" << endl;
                }
                break;
            case 0:
                cout << "Tam biet!" << endl;
                break;
            default:
                cout << "Lua chon khong hop le!" << endl;
        }
    } while (choice != 0);

    return 0;
}