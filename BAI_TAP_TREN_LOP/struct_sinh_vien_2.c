#include<stdio.h>
#include<stdlib.h>
#include<string.h>
// Cau truc sinh vien:
struct SinhVien{
	char MSV[20];
	char Ten[50];
	char Lop[10];
	double Diem;
};
typedef struct SinhVien SV;

//Ham nhap thong tin 1 sinh vien:
void nhap_thong_tin(SV *x){
	fflush(stdin);
	printf("+ Lop: ");gets(x->Lop);
	printf("+ MSV: ");gets(x->MSV);
	printf("+ Ho va ten: ");gets(x->Ten);
	printf("+ Diem: ");scanf("%lf",&x->Diem);
}

//Nhap thong tin n sinh vien:
void danh_sach_sv(SV x[],int n){
	int i;
	for(i=0;i<n;i++){
		printf("\n>>Sinh vien thu %d<<\n",i+1);
		nhap_thong_tin(&x[i]);
	}
}

// In thong tin toan bo danh sach sv vua nhap ra man hinh:
void in_danh_sach(SV x[], int n){
	printf("\n--------------------------------------------------------------------\n");
	printf("| %-10s | %-15s | %-20s | %-10s |","Lop","MSV","Ho va ten","Diem TB");
	printf("\n--------------------------------------------------------------------");
	int i;
	for (i=0;i<n;i++){
		printf("\n| %-10s | %-15s | %-20s | %-.2lf%8s",x[i].Lop,x[i].MSV,x[i].Ten,x[i].Diem,"|");
	}
	printf("\n--------------------------------------------------------------------\n");
}

// In ra thong tin cua 1 thong tin cu the:
void thong_tin_sv(SV x){
	printf("\n| %-10s | %-15s | %-20s | %-.2lf%8s",x.Lop, x.MSV, x.Ten, x.Diem,"|");
}
// Sap xep danh sach sinh vien theo thu tu diem tang dan:
void sap_xep_sv(SV x[],int n){
	SV tmp;
	int i,j;
	for(i=0;i<n;i++)
		for (j=i+1;j<n;j++){
			if (x[i].Diem > x[j].Diem){
				tmp = x[i];
				x[i] = x[j];
				x[j] = tmp;
			}
		}
	in_danh_sach(x,n);
}

// Tim kiem sinh vien theo MSV:
void tim_msv(SV x[],int n,char *msv_can_tim){
	int i,j=0;
	SV KQ[n]; // luu danh sach sinh vien tim duoc vao KQ
	int found = 0; //Luc dau chua tim thay sinh vien có MSV can tim
	for(i=0;i<n;i++){
		if (strcmp(msv_can_tim, x[i].MSV) == 0){
			KQ[j] = x[i];
			j++;
			found ++; 
		}
	}
	if (found == 0)
		printf("\n>> Khong tim thay sinh vien co MSV \"%s\"",msv_can_tim);
	else{
		printf(">> Da tim thay %d sinh vien co MSV \"%s\":",found,msv_can_tim);
		in_danh_sach(KQ,found);
	}
}
int main(){
	int n;
	printf(">>Nhap so sinh vien: ");
	scanf("%d",&n);

	//Khai bao mang SV A[] bang 2 cach:
	//SV A[n];
	SV *A = (SV*) malloc(n*sizeof(SV));

	//Nhap danh sach sinh vien:
	danh_sach_sv(A,n);
	
	//In danh sach sinh vien ra man hinh:
	printf("\n>> DANH SACH SINH VIEN <<");
	in_danh_sach(A,n);
	
	//Sap xep danh sach SV:
	printf("\n>> DANH SACH SINH VIEN DIEM TANG DAN <<");
	sap_xep_sv(A,n);
	
	// Tim sinh vien theo MSV:
	fflush(stdin);
	char msv_can_tim[20];	
	printf("\n>> Nhap MSV can tim: ");
	gets(msv_can_tim);
	tim_msv(A,n,msv_can_tim);

	free(A); //Giai phong bo nho
	return 0;
}
