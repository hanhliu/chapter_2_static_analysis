#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <string>
using namespace std;

// Một “định nghĩa biến”
struct Definition {
    string var;   // tên biến
    string stmt;  // dạng "y = x + 1"
    int block;    // nằm trong block số mấy
};

int main() {
    // Giả lập chương trình C++:
    // B1: y=0; z=1;
    // B2: if (x>0)
    // B3: y=x+1;
    // B4: z=x-1;
    // B5: w=y+z;

    vector<Definition> gen[6];
    set<string> kill[6];

    // B1 tạo d1: y, d2: z
    gen[1].push_back({"y", "y=0", 1});
    gen[1].push_back({"z", "z=1", 1});

    // B3 tạo d3: y
    gen[3].push_back({"y", "y=x+1", 3});
    kill[3].insert("y");

    // B4 tạo d4: z
    gen[4].push_back({"z", "z=x-1", 4});
    kill[4].insert("z");

    map<int, set<string>> IN, OUT;

    // Khởi tạo rỗng
    for (int i = 1; i <= 5; i++) {
        IN[i] = {};
        OUT[i] = {};
    }

    // Lặp cho tới khi tập không đổi (fix point)
    bool changed = true;
    while (changed) {
        changed = false;

        // Xử lý từng block
        for (int b = 1; b <= 5; b++) {
            set<string> newIN;
            set<string> newOUT;

            // IN[b] = union OUT[pred(b)]
            if (b == 1) {
                newIN = {};
            } else if (b == 2) {
                newIN = OUT[1];
            } else if (b == 3 || b == 4) {
                newIN = OUT[2];
            } else if (b == 5) {
                // B5 nhận từ B3 và B4
                for (auto &s : OUT[3]) newIN.insert(s);
                for (auto &s : OUT[4]) newIN.insert(s);
            }

            // OUT[b] = GEN[b] ∪ (IN[b] \ KILL[b])
            // copy IN but remove killed vars
            for (auto &d : newIN) {
                string var = d.substr(0, d.find("="));
                if (kill[b].find(var) == kill[b].end()) {
                    newOUT.insert(d);
                }
            }
            // add gen
            for (auto &d : gen[b]) {
                newOUT.insert(d.var + "=" + d.stmt.substr(d.var.size() + 1));
            }

            if (newIN != IN[b] || newOUT != OUT[b]) {
                IN[b] = newIN;
                OUT[b] = newOUT;
                changed = true;
            }
        }
    }

    // KẾT QUẢ:
    for (int b = 1; b <= 5; b++) {
        cout << "Block B" << b << ":\n";
        cout << "  IN : { ";
        for (auto &s : IN[b]) cout << s << " ";
        cout << "}\n";

        cout << "  OUT: { ";
        for (auto &s : OUT[b]) cout << s << " ";
        cout << "}\n\n";
    }

    return 0;
}
