#include <iostream>
#include <string>

using namespace std;

// Muc tu trong tu dien
struct MucTu
{
    string tuTiengAnh;
    string nghiaTiengViet;
};

struct TuDien
{
    MucTu * table; // Con tro toi bang bam
    int tableSize; // Kich thuoc bang bam        
    bool * trong;  // Nếu trong[i] == true thì vị trí i trong bang băm đang trống
};
	
// Ham bam anh xa tu tieng Anh sang mot vi tri trong bang bam:
//   1. Cong cac ky tu
//   2. Chia cho kich thuoc bang bam va lay phan du
int hamBam(string tuTiengAnh, int tableSize)
{
    int hashVal = 0;
    for (int i = 0; i < tuTiengAnh.size(); i++)
        hashVal += tuTiengAnh[i];
    
    return hashVal % tableSize;
}

// Ham khoi tao tu dien
void khoiTaoTD(TuDien & td, int size = 101){  
    td.tableSize = size; // Kích thước bảng băm ngầm định là 101
    td.table = new MucTu[size]; // Cấp phát động mảng để lưu trữ các từ tiếng anh
    td.trong = new bool[size]; // Tạo mảng bool để kiểm tra xem các mục của từ điển có đang trống hay không

    // Ban đầu từ điển trống, các phần tử trong mảng trong[] đều là true:
    for (int i=0;i<size;i++)
        td.trong[i] = true;
}

// Ham huy tu dien
void huyTD(TuDien & td){
    // Giải phóng bộ nhớ của bảng băm và mảng bool
    delete[] td.table;
    delete[] td.trong;

    //Đặt lại kích thước của bảng băm về 0:
    td.tableSize = 0;
}

// Hàm trả về số mục từ hiện có trong từ điển:
int SoMucTu (TuDien &td){
    int count = 0;
    for (int i=0; i<td.tableSize;i++){
        if (td.trong[i] == false)
            count ++;
    }
    return count;
}

// Chen muc tu vao tu dien
void chenMucTu(TuDien & td, MucTu mt){ 
    // Biến index dùng để xác định vị trí chèn mục từ mới vào bảng băm:
    int index = hamBam(mt.tuTiengAnh, td.tableSize);

    // Tìm vị trí trống để chèn vào và kiểm tra xem mục từ Tiếng Anh
    // đó đã tồn tại trong từ điển hay chưa, nếu chưa có thì tiếp tục
    // tìm kiếm, nếu đã có thì phải thực hiện cập nhật nghĩa Tiếng Việt:
    while (td.trong[index] == false && td.table[index].tuTiengAnh != mt.tuTiengAnh ){
        index++;
        index = index%td.tableSize;
    }
    // Từ tiếng Anh đã tồn tại trong từ điển, cập nhật nghĩa tiếng Việt
    if (td.trong[index] == false) {
        td.table[index].nghiaTiengViet = mt.nghiaTiengViet;
    } 
    // Từ tiếng Anh chưa tồn tại trong từ điển, thêm mới mục từ
    else {
        td.table[index] = mt;
        td.trong[index] = false;
    }

}

// Lay nghia tieng Viet
string nghiaTiengViet(TuDien & td, string tuTiengAnh){
    int index = hamBam(tuTiengAnh, td.tableSize);
    //tìm kiếm trên các từ đã có sẵn trong từ điển, nếu gặp true
    // tức là đã tìm đến chỗ trống, như vậy là không tìm thấy từ
    // tiếng anh đó trong từ điển
    while (td.trong[index] == false){ 
        if (td.table[index].tuTiengAnh == tuTiengAnh) {
            return td.table[index].nghiaTiengViet;
        }
        index++;
        index = index%td.tableSize;
    }
    // Nếu không tìm thấy từ tiếng Anh trong từ điển, trả về chuỗi rỗng
    return "";
}

// Hàm xóa 1 mục từ hiện có trong từ điển:
void XoaMucTu(TuDien &td, string TuCanXoa){
    int index = hamBam(TuCanXoa,td.tableSize); // Truy cập tới vị trí của từ cần xóa trong bảng băm
    td.trong[index] = true; // Gán vị trí của từ cần xóa đó thành trống
    td.table[index].tuTiengAnh = ""; // cho từ tiếng anh cần xóa thành chuỗi rỗng
}


// Hàm cập nhật nghĩa tiếng việt cho 1 từ:
void CapNhatNghia(TuDien &td, string TuCapNhat, string NghiaMoi){
    int index = hamBam(TuCapNhat,td.tableSize);
    td.table[index].nghiaTiengViet = NghiaMoi;
}

// Hàm chuẩn hóa chuỗi về kí tự in thường:
//void ChuanHoa(string Tu){
//    for (int i=0;i<Tu.size();i++){
//        Tu[i] = tolower(Tu[i]);
//    }
//}

// Hàm đưa ra giá trị băm của 1 từ:
void Index(TuDien &td){
    string TuTiengAnh;
    cout << ">> Nhap tu: ";
    getline(cin,TuTiengAnh);
    cout << ">> Ma bam cua " << TuTiengAnh << " = " << hamBam(TuTiengAnh,td.tableSize) << endl;
}

int main()
{
    TuDien td;
    khoiTaoTD(td);
	//ChuanHoa();
    // Tao mot vai muc tu
    MucTu mt1, mt2, mt3,mt4;
    mt1.tuTiengAnh     = "computer";
    mt1.nghiaTiengViet = "may tinh";
    mt2.tuTiengAnh     = "memory";
    mt2.nghiaTiengViet = "bo nho";
    mt3.tuTiengAnh     = "hard disk";
    mt3.nghiaTiengViet = "dia cung";
    mt4.tuTiengAnh     = "cat";
	mt4.nghiaTiengViet = "con meo";
    // Chen cac muc tu vao tu dien
    chenMucTu(td, mt1);
    chenMucTu(td, mt2);
    chenMucTu(td, mt3);
    chenMucTu(td, mt4);

    Index(td);
    cout << ">> So muc tu hien co trong tu dien: " << SoMucTu(td) << endl;
    string tuTA, nghiaTV;

    // Yeu cau nhap tu tieng Anh de tra cuu tu dien
    cout << ">> Nhap tu tieng Anh: ";
    getline(cin, tuTA);
	
    // Tim nghia tieng Viet
    nghiaTV = nghiaTiengViet(td, tuTA);
	
    // In ket qua tra cuu
    if (nghiaTV == "")		
        cout << "Tu vua nhap khong co trong tu dien" << endl;
    else		
        cout << "Nghia cua tu vua nhap la: " << nghiaTV << endl;
	
    // Xóa một mục từ:
    string TuCanXoa;
    cout << ">> Nhap tu can xoa:";
    cin >> TuCanXoa;
    XoaMucTu(td,TuCanXoa);
    cout << ">> So muc tu hien co trong tu dien: " << SoMucTu(td) << endl;
    fflush(stdin);
    //Kiểm tra lại sau khi xóa:
    cout << "KIEM TRA LAI:\n";
    cout << ">> Nhap tu tieng Anh: ";
    getline(cin, tuTA);
    
    // Tim nghia tieng Viet
    nghiaTV = nghiaTiengViet(td, tuTA);
    
    // In ket qua tra cuu
    if (nghiaTV == "")      
        cout << "Tu vua nhap khong co trong tu dien" << endl;
    else        
        cout << "Nghia cua tu vua nhap la: " << nghiaTV << endl;

    // Cập nhật nghĩa tiếng việt:
    string TuCapNhat,NghiaMoi;
    fflush(stdin);
    cout << "Nhap tu can cap nhat: ";
    getline(cin,TuCapNhat);
    cout << "Nghia Tieng Viet moi: ";
    getline(cin,NghiaMoi);
    CapNhatNghia(td,TuCapNhat,NghiaMoi);

    // Xem lại:
    // Yeu cau nhap tu tieng Anh de tra cuu tu dien
    fflush(stdin);
    cout << ">> Nhap tu tieng Anh: ";
    getline(cin, tuTA);


    // Tim nghia tieng Viet
    nghiaTV = nghiaTiengViet(td, tuTA);
    
    // In ket qua tra cuu
    if (nghiaTV == "")      
        cout << "Tu vua nhap khong co trong tu dien" << endl;
    else        
        cout << "Nghia cua tu vua nhap la: " << nghiaTV << endl;
    
    huyTD(td);
    return 0;
}