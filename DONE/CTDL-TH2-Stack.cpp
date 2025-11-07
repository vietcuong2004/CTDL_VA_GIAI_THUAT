#include <bits/stdc++.h>
using namespace std;
typedef int T;

// Khai bao cau truc stack:
struct Stack
{
	T * theArray;   // Con tro toi mang chua cac phan tu
	int topOfStack;	// Vi tri cua phan tu nam o dinh ngan xep
};

// Ham khoi tao stack:
void stackInit(Stack &stack, int capacity)
{
	stack.theArray = new T[capacity]; // Tao mang chua cac phan tu
	stack.topOfStack = -1;            // "= -1" nghia la ban dau ngan xep rong
}

// Pha huy Stack:
void stackDestroy(Stack &stack)
{
	delete[] stack.theArray; // Xoa mang da duoc cap phat dong trong ham khoi tao
}

// Kiem tra xem stack co rong khong:
bool stackIsEmpty(Stack &stack)
{
	return (stack.topOfStack == -1);
}

// Kiem tra so phan tu dang co trong stack:
int stackGetSize(Stack &stack)
{
	return (stack.topOfStack + 1);
}

// Them phan tu vao stack:
void stackPush(Stack &stack, T e)
{
	stack.topOfStack++;
	stack.theArray[stack.topOfStack] = e;
}

// Xoa phan tu dau stack
void stackPop(Stack &stack)
{
	stack.topOfStack--;
}

// Tra ve phan tu o tren cung ngan xep (phan tu cuoi cung hien tai):
T stackTop(Stack &stack)
{
	return stack.theArray[stack.topOfStack];
}

// 1.Kiem tra xem ngan xep co rong khong:
void isEmpty(Stack &stack){
	if (stackIsEmpty(stack)){
		cout << "Yes";
	}
	else 
		cout << "No";
}

// 2. Chen 1 so phan tu vao ngan xep:
void AddElem(Stack &stack){
	int n,e;
	cout << "\n>> Nhap so phan tu: ";
	cin >> n;
	for (int i = 0; i<n; i++){
		cout << "+ S[" << i << "] = ";
		cin >> e;
		stackPush(stack,e); 
	}	
}

// 3. In cac phan tu cua stack ra man hinh:
void printStack(Stack &stack){
	if (stackIsEmpty(stack))
		cout << "\n>> Khong co phan tu nao trong ngan xep!";
	else{
		cout << "\n>> Cac phan tu dang co trong ngan xep: ";
		for(int i=0;i<=stack.topOfStack;i++){
			cout << " " << stack.theArray[i];
		}
	}
}

// 4. Kiem tra x co nam trong stack hay khong:
void FindX (Stack &stack, int x){
		if (stackIsEmpty(stack))
		cout << "\n>> Stack dang rong, khong the tim kiem!";
	else{
		//cout << "\n>> Cac phan tu dang co trong ngan xep: ";
		int count = 0; // Tao bien dem de kiem tra xem co bao nhieu phan tu x trong stack
		int Pos[20], vi_tri = 0,j=0;
		for(int i=0;i<=stack.topOfStack;i++,vi_tri++){
			if (x == stack.theArray[i]){
				count ++;
				Pos[j] = vi_tri;
				j++;
			}
		}
		
		// Tra ve ket qua:
		if (count==0){
			cout << ">> Khong tim thay phan tu " << x < " trong hang doi.";
		}
		else{
			cout << ">> Da tim thay phan tu " << x << " o cac vi tri:";
			for (int i =0; i<count;i++){
				cout << " " << Pos[i];
			}
		}
	}
}

//5. Rut tung phan tu cho den khi hang doi rong:
void EmptyStack(Stack &s){
	while (!stackIsEmpty(s)){
		// Xoa phan tu top cua stack cho den het:
		cout << "\n+ Xoa phan tu " << stackTop(s);
		stackPop(s);
	}
	cout << "\n>> Da xoa het phan tu trong stack!";
}

int main(){
	// Khai bao va khoi tao stack:
	Stack s;
	stackInit(s,100); // Cho dung luong bang 100;
	
	//1. Kiem tra xem ngan xep co trong hay khong:
	cout << "1. Ngan xep dang rong? ";
	isEmpty(s);
		
	//2. Chen mot so phan tu vao ngan xep:
	cout << "\n\n2. Them cac phan tu vao ngan xep:";
	AddElem(s);
	
	// Kiem tra lai sau khi them xong:
	cout << ">> Ngan xep dang rong? ";
	isEmpty(s);

	// 3.In ra cac phan tu dang co trong stack:
	cout << "\n\n3. In ra phan tu:";
	printStack(s);
	
	//4 . Tim phan tu x:
	int x;
	cout << "\n\n4. Tim phan tu x: ";
	cin >> x;
	FindX(s,x);
	
	//5. Xoa phan tu cho den khi rong:
	cout << "\n\n5. Xoa stack:";
	EmptyStack(s);
	
	//6. Ngan xep da rong hay chua:
	cout << "\n\n6. Ngan xep da rong? ";
	isEmpty(s);
	return 0;
}

