#include <stdio.h>

//Struct: kiểu dữ liệu mới, bao gồm các kiểu dữ liệu nguyên thủy:
//struct sinh_vien lưu trữ được các thông tin của 1 sinh viên:
struct sinh_vien {
	char MSV[20]; //MSV, Ten, Lop, GPA là các trường dữ liệu của struct sinh_vien
	char Ten[20];
	char Lop[20];
	double GPA;
};

//Đặt biệt danh cho struct để dễ code hơn, tránh phải gọi dài dòng:
typedef struct sinh_vien SV;

int main(){
	//Khai báo "Biến" sinh_vien để dùng:
	//Chuẩn cấu trúc của C phải viết câu lệnh sau để khai báo:
	//struct sinh_vien a;
	// sau khi dùng typedef, ta có thể viết gọn như sau:
	SV a;

	// Nhập dữ liệu cho sinh viên a:
	printf("Nhap ten sinh vien: ");
	gets(a.Ten); //Dùng cú pháp <tên struct (mới)> . <Trường dữ liệu>
	printf("Nhap ma sinh vien: ");
	scanf("%s",a.MSV);
	printf("Nhap lop quan ly: ");
	scanf("%s",a.Lop);
	printf("Nhap GPA cua sinh vien: ");
	scanf("%lf",&a.GPA); //Nếu trường đó có dữ liệu là kiểu số thì chú ý dấu &

	// In ra dữ liệu của sinh viên vừa nhập vào:
	printf(">>Thong tin sinh vien: %s - %s - %s - %.2lf",a.Ten,a.MSV,a.Lop,a.GPA);
	return 0;
}