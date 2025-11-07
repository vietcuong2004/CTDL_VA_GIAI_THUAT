# include <bits/stdc++.h>
using namespace std;

// Kieu phan tu
typedef int T;

// Kieu cua cac nut trong danh sach lien ket don
struct Node
{
	T elem;      // Phan tu
	Node * next; // Con tro sang nut tiep theo
};

// Hang doi kieu danh sach lien ket don
struct Queue
{
	Node * front; // Con tro toi nut dau danh sach
	Node * back;  // Con tro toi nut cuoi danh sach
	int size;     // Kich thuoc cua hang doi
};

// Khoi tao hang doi:
void queueInit(Queue & q)
{
	// Ban dau hang doi rong
	q.front = NULL;
	q.back = NULL;
	q.size = 0;
}

// Kiem tra hang doi co dang rong hay khong:
bool queueIsEmpty(Queue & q)
{
	return (q.size == 0);
}

// Lay kich thuoc (so phan tu hien co) cua hang doi:
int queueGetSize(Queue & q)
{
	return q.size;
}

// Them phan tu e vao cuoi hang doi:
void enqueue(Queue & q, T e)
{
	Node * v = new Node;      // Tao nut moi
	v->elem = e;              // Dat phan tu moi vao nut moi
	v->next = NULL;           // Nut moi se tro thanh nut cuoi nen con tro next bang NULL
	
	if (q.size == 0)          // Truong hop danh sach dang rong
		q.front = q.back = v; // Nut moi tro thanh nut duy nhat
	else                      // Truong hop co it nhat mot nut trong danh sach (tuc la ton tai nut cuoi)
	{
		q.back->next = v;     // Lien ket nut cuoi voi nut moi
		q.back = v;           // Nut moi tro thanh nut cuoi
	}
	
	q.size++;                   // Cap nhat kich thuoc
}

// Xoa phan tu o dau hang doi:
T dequeue(Queue & q)
{
	T e = q.front->elem;         // Giu lai phan tu dau de tra ve sau khi xoa
	
	Node * v = q.front;          // Giu lai dia chi cua nut dau
	
	if (q.size == 1)             // Truong hop danh sach dang co mot nut duy nhat
		q.front = q.back = NULL; // Danh sach rong sau khi xoa
	else                         // Truong hop danh sach co tu 2 nut tro len
		q.front = q.front->next; // Nut thu hai (q.front->next) tro thanh nut dau sau khi xoa
	delete v;                    // Xoa nut dau
	
	q.size--;                    // Cap nhat kich thuoc
	
	return e;
}

// Huy hang doi:
void queueDestroy(Queue & q)
{
	while (!queueIsEmpty(q)) // Trong khi hang doi chua rong,
		dequeue(q);          // xoa phan tu nam o dau hang doi.
}

// 1. Kiem tra Queue co dang rong hay khong:
void isEmpty(Queue &q){
	if (queueIsEmpty(q)){
		cout << "Yes";
	}
	else
		cout << "No";
}

//2. Chen vao hang doi 1 so phan tu:
void QueueInput(Queue &q){
	T n,e;
	cout << "\n>> Nhap so phan tu: ";
	cin >> n;
	for (int i=0;i<n;i++){
		cout << "+ Q[" << i << "] = ";
		cin >> e;
		enqueue(q,e);
	}
}

//3. In ra cac phan tu trong hang doi len man hinh:
void QueueOutput(Queue &q){
	if (queueIsEmpty(q))
		cout << "\n>> Hang doi dang rong!";
	else{
		// Tao 1 con tro moi, dung de duyet tu dau den cuoi queue
		// Cho con tro moi do tro vao phan tu dau tien cua queue:
		Node *str = q.front;
		
		//Duyet tu dau den cuoi, gap con tro NULL tuc la dang o node cuoi => End
		cout << "\n>> Cac phan tu trong hang doi:";
		while (str != NULL){
			cout << " " << str->elem;
			str = str->next; // tro str den phan tu tiep theo de duyet tiep
		}
	}
}

//4. Ham kiem tra xem x co o trong hang doi hay khong:
void FindX(Queue &q, T x){
	if (queueIsEmpty(q)){
		cout << ">> Hang doi rong, khong the thuc hien tim kiem!";
	}
	else{
		// Tao mang pos de luu tru cac vi tri cua phan tu x neu tim thay:
		T pos[100],i=0; 
		//Tao bien count de xem co bao nhieu phan tu x trong hang doi
		//Neu count = 0 tuc la khong tim thay:
		int count = 0, vitri = 0; //Bien vitri de luu vi tri tim thay
		// Thuc hien tuong tu cac buoc nhu trong ham QueueOutput:
		Node *str = q.front;
		while (str != NULL){
			vitri++;
			if (x == str->elem){
				count ++;
				pos[i] = vitri;
				i++;
			}
			str = str->next; // tro str den phan tu tiep theo de duyet tiep
		}
		// In ra ket qua:
		if (count == 0){
			cout << ">> Khong tim thay phan tu " << x << " trong hang doi.";
		}
		else{
			cout << ">> Da tim thay phan tu " << x << " o cac node:";
			for (int j=0;j<count;j++){
				cout << " " << pos[j];
			}
		}
	}
}

//5. Rut tung phan tu cho den khi rong:
void EmptyQueue(Queue &q){
	while (!queueIsEmpty(q)){
		cout << "\n+ Xoa phan tu " << q.front->elem; 
		dequeue(q);
	}
	cout << "\n>> Da xoa het cac phan tu trong hang doi!";
}
int main(){
	//Khoi tao hang doi:
	Queue q;
	queueInit(q);
	
	//1. Kiem tra xem hang doi co dang rong hay khong:
	cout << "1. Hang doi dang rong? ";
	isEmpty(q);
	
	//2. Them vao hang doi 1 so phan tu:
	cout << "\n\n2. Them phan tu:";
	QueueInput(q);
	
	//3. In cac phan tu trong hang doi ra man hinh:
	cout << "\n3. In cac phan tu:";
	QueueOutput(q);
	
	//4. Tim phan tu X:
	T x;
	cout << "\n\n4. Tim phan tu X: ";
	cin >> x;
	FindX(q,x);
	
	//5. Xoa lan luot tung node cho den khi Queue rong:
	cout <<"\n\n5. Xoa lan luot cac node:";
	EmptyQueue(q);
	
	//6. Kiem tra xem hang doi da rong hay chua:
	cout <<"\n\n6. Hang doi rong? ";
	isEmpty(q);
	
	// Huy hang doi sau khi thuc hien xong chuong trinh:
	queueDestroy(q);
	return 0;
}
