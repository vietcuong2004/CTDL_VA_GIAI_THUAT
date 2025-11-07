#include <stdio.h>
#include <stdlib.h>
int main(){
	//Xin cấp phát động mảng A có 100 phần tử int:
	int *A = (int*)malloc(100* sizeof(int)); //xin cap phat cho mang A tong cong 400 byte
	int n = 5,i;
	for (i=0; i<n; i++){
		printf("A [%d] = ",i);
		scanf("%d",A+i); // Giống lệnh scanf("%d",&A[i]);
	}
	printf("Mang A vua nhap:");
	for (i=0;i<n;i++){
		printf(" %d",A[i]);
	}
	free(A);//Giải phóng bộ nhớ vừa xin cấp phát cho mảng A.
	return 0;
}
