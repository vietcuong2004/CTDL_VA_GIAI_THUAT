#include<stdio.h>
void tang1(int n){
	n += 100;
}//khong chay do chi anh huong den bien ben trong ham, gia tri bien goc khong bi thay doi
int tang2(int n){
	n+=100;
	return 0;
}//tuong tu nhu trong ham tang 1
void tang3(int *n){
	*n += 100;
}// tac dong truc tiep den bien goc
//=> muon tac dong truc tiep vao bien goc thi phai dung ham co tham so la con tro
int main(){
	int a;
	printf("a = ");scanf("%d",&a);
	tang1(a);
	printf("Tang1: a = %d\n",a);
	tang2(a);
	printf("Tang2: a = %d\n",a);
	tang3(&a);
	printf("Tang3: a = %d\n",a);
	return 0;
}
