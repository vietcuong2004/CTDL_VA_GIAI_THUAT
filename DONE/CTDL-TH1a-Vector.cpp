#include <iostream>
using namespace std;
typedef int T;

struct Vector {
    int size;
    int capacity;
    T * array;
};

//Khoi tao vector:
void vecInit(Vector & vec, int initCapacity) {
    vec.size = 0;
    vec.capacity = initCapacity;
    vec.array = new T[vec.capacity];
}

//Tang dung luong vecor:
void vecExpand(Vector & vec, int newCapacity) { 
    if (newCapacity <= vec.size)
        return;
    
    T * old = vec.array;
    vec.array = new T[newCapacity];
    for (int i = 0; i < vec.size; i++)
        vec.array[i] = old[i];
    
    delete[] old;
    
    vec.capacity = newCapacity;
}

// Chen vao cuoi vector
void vecPushBack(Vector & vec, T newElement) {
    if (vec.size == vec.capacity)
        vecExpand(vec, 2 * vec.capacity);
    
    vec.array[vec.size] = newElement;

    vec.size++;
}

// Xoa phan tu o giua vector
void vecErase(Vector & vec, int pos) {
    for (int i = pos; i < vec.size - 1; i++)
        vec.array[i] = vec.array[i + 1];

    vec.size--;
}

// Huy vector:
void vecDestroy(Vector & vec) {
    delete[] vec.array;
}

// 4. Tim kiem tuan tu:
int search(Vector &vec, T target){
	int i; 
	for (i=0;i<vec.size;i++){
		if (target == vec.array[i]){
			return i;
		}
	}
	return -1; //Khong tim thay
}

// 5. Tim kiem nhi phan:
int binary_search(Vector &vec,T target){
	int left = 0,right = vec.size-1;
	while(left<=right){
		int mid = (left+right)/2;
		if (vec.array[mid] == target){
			return mid;
		}
		else if (vec.array[mid] > target){
			right = mid -1;
		}
		else{
			left = mid +1;
		}
		
	}
	//Khong tim thay tra ve -1
	return -1;
}
// 6. Xoa cac phan tu tu pos1 den pos2:
void del_pos (Vector &vec, T pos1, T pos2){
	int i;
	for(i=pos2;i>=pos1;i--){
		vecErase(vec,i);
	}
	cout << ">> Vecto sau khi xoa: ";
	for (i=0; i<vec.size;i++){
		cout << " " << vec.array[i];
	}
}

int main(){
	// Khai bao bien vector
	Vector vec;	

	// Khoi tao vector
	vecInit(vec,16);

	// Chen mot so phan tu vao cuoi vector
	vecPushBack(vec, 4); 
	vecPushBack(vec, 5); 
	vecPushBack(vec, 6); 
	vecPushBack(vec, 7); 
	vecPushBack(vec, 8); 
	
	//1. In dung luong vector ra man hinh:
	cout << "1. Dung luong ban dau cua vector: " << vec.capacity;
	
	//2. Cat bo phan dung luong du thua:
	//Cho dung luong bang size:
	vec.capacity = vec.size;
	cout << "\n2. Dung luong cua vecto sau khi cat bo: "<<vec.capacity;
	
	// 3. In cac phan tu cua Vecto:
	cout << "\n3. Cac phan tu cua vector:";
	for (int i=0; i<vec.size;i++){
		cout << " " << vec.array[i];
	}
	
	//4. Tim kiem tuan tu tren vecto:
	int n;
	cout << "\n4. Tim kiem tuan tu phan tu: ";
	cin >> n;
	int pos = search(vec,n);
	if(pos != -1){
		cout << ">> Da tim thay phan tu " <<n<< " o vi tri "<<pos;
	}
	else{
		cout << ">> Khong tim thay phan tu " <<n<< " trong vecto";
	}
	
	// 5. Tim Kiem Nhi Phan:
	cout << "\n5. Tim kiem nhi phan:\n";
	int vitri = binary_search(vec,n);
	if(vitri == -1){
		cout << ">> Khong tim thay phan tu " << n << " trong vecto";
	}
	else{
		cout << ">> Da tim thay phan tu " << n << " o vi tri " << vitri;
	}
	
	//6. Xoa phan tu tu pos1 den pos2:
	cout << "\n6. Xoa phan tu vi tri [pos1;pos2]:\n";
	int pos1,pos2,i;
	cout << ">> Pos1 = ";cin >> pos1;
	cout << ">> Pos2 = ";cin >> pos2;
	while((pos1 >= pos2) || pos1<0 || pos2<0 || pos1>vec.size || pos2>vec.size){
		cout << "\n>> Nhap sai, moi nhap lai!\n";
		cout << ">> Pos1 = ";cin >> pos1;
		cout << ">> Pos2 = ";cin >> pos2;
	}
	del_pos(vec,pos1,pos2);
	return 0;
}
