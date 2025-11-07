#include <stdio.h>
int main(){
	int a = 300; //con tro va bien phai cung kieu
	int *ptr; //khai bao con tro co ten "ptr" kieu int
	ptr = &a; //Gia tri cua con tro cung la dia chi cua bien a
	printf("Dia chi cua bien a: %d\n",&a);
	printf("Gia tri cua con tro: %d\n",ptr);
	printf("Gia tri cua bien a: %d\n",*ptr); // *ptr = a
	*ptr = 1000 // luc nay a co gia tri la 1000
	return 0;
}
