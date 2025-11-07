#include <stdio.h>
#include<stdlib.h> // dung malloc,calloc,realoc
// Cau truc ngay thang nam:
struct Date{
	int Ngay,Thang,Nam;
};
typedef struct Date Date;

//Cau truc luu thong tin sinh vien:
struct SinhVien
{
	char MaSV[20];
	char TenLop[10];
	char HoTen[50];
	Date NgaySinh; 
	double Diem;
};
typedef struct SinhVien SV;

// Ham nhap thong tin sinh vien:
void nhap(SV *x){
	printf("Nhap lop quan ly: "); gets(x->TenLop);
	printf("Nhap ten sinh vien: "); gets(x->HoTen);
	printf("Nhap ma sinh vien: "); gets(x->MaSV);
	printf("Nhap ngay sinh: ");scanf("%d",&x->NgaySinh.Ngay);
	printf("Nhap thang sinh: ");scanf("%d",&x->NgaySinh.Thang);
	printf("Nhap nam sinh: ");scanf("%d",&x->NgaySinh.Nam);
	printf("Nhap diem trung binh hoc tap: ");scanf("%lf",&x->Diem);
}

// Ham in thong tin sinh vien:
void xuat(SV x){
	printf("\n%-15s %-20s %-15s %d/%d/%-20d %-.2lf",x.TenLop,x.HoTen,x.MaSV,x.NgaySinh.Ngay,x.NgaySinh.Thang,x.NgaySinh.Nam,x.Diem);
}

// Ham tim so sinh vien co diem lon hon hoac bang x:
int diem_tb(SV a[], int n,double x){
	int i,count = 0;
	for (i=0;i<n;i++){
		if(a[i].Diem >= x){
			count++;
		}	
	}
	return count;
}

int main(){
	int n,i;
	printf("So sinh vien: ");
	scanf("%d",&n);
	//SV a[n];
	//Cap phat dong:
	SV *a = (SV*)malloc(n*sizeof(SV));
	free(a);
	for (i=0;i<n;i++){
		fflush(stdin);
		printf("\n-------------------------------------------------\n");
		printf(">>Nhap sinh vien thu %d<<\n",i+1);
		nhap(&a[i]);
	}
	printf("\n-------------------------------------------------------------------------------------------\n");
	printf("%-15s %-20s %-15s %-25s %-10s","Lop Quan Ly","Ho Ten SV","Ma SV","Ngay/Thang/Nam Sinh","Diem TB");
	for (i=0;i<n;i++){
		xuat(a[i]);
	}
	printf("\n-------------------------------------------------------------------------------------------\n");
	// Tim so sinh vien co diem lon hon x:
	double x;
	printf("\n>>Nhap vao x = ");scanf("%d",&x);
	printf(">>So sinh vien co diem >= x la %d",diem_tb(a,n,x));
	return 0;
}
