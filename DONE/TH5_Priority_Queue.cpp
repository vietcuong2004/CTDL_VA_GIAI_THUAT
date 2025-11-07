#include <iostream>
#include <queue>

using namespace std;

int main(){
    // Tạo hàng đợi ưu tiên chứa các số nguyên
    priority_queue<int> pq;

    // Chèn lần lượt vào hàng đợi ưu tiên: 8, 3, 9, 1, 7, 5, 6, 4
    pq.push(8);
    pq.push(3);
    pq.push(9);
    pq.push(1);
    pq.push(7);
    pq.push(5);
    pq.push(6);
    pq.push(4);

    // Rút các phần tử ra khỏi hàng đợi ưu tiên và in lên màn hình
    cout << "Dong cuc dai:";
    while (!pq.empty()) {
        cout << " " << pq.top();
        pq.pop();
        // Các phần tử được in ra màn hình theo thứ tự từ lớn đến nhỏ
        // Do priority queue thực hiện theo kiểu đống cực đại
        // Phần tử ở gốc (max) được rút ra trước, các phần tử còn lại được sắp xếp thành đống cực đại mới
    }
    return 0;
}