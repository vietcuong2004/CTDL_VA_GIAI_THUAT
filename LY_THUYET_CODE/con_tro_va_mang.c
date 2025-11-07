#include <stdio.h>
int main(){
	//Ten mang la mot hang con tro, con tro do tro den phan tu dau tien cua mang:
	int a[10] = {1,2,3,4,5,6,7,8,9,10};
	printf("Gia tri cua bien con tro a = %d\n",*a+1);
	printf("Dia chi cua phan tu a[0] = %d\n",&a[0]);
	int *b=a; //con tro b se quan ly toan bo mang a
	int i;
	for(i=0;i<10;i++){
		printf("%d ",b[i]);
	}
	return 0;
}
