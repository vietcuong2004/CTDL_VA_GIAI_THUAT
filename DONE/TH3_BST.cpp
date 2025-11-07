#include <iostream>
#include <algorithm>
using namespace std;
struct node
{	int data;
	node* left;
	node* right;
};
// them 1 nut moi vao cay. Con tro root tro den nut goc cua cay
void insert_tree(node * & root, int e)
{ 
	if (root == NULL)
		{ 
			root = new node;
			root->data=e;
			root->left=NULL;
			root->right=NULL;
		}
	else {
		if (e < root->data) insert_tree(root->left,e);
		else if (e > root->data) insert_tree(root->right,e);
		else return;
	}
}
//duyet cay theo thu tu truoc
void duyet_truoc (node* root)
{	if (root==NULL) return;
	else 
	{	cout<<root->data<<"  ";
		duyet_truoc(root->left);
		duyet_truoc(root->right);
	}
}
//duyet cay theo thu tu sau
void duyet_sau (node* root)
{	if (root==NULL) return;
	else 
	{	
		duyet_sau(root->left);
		duyet_sau(root->right);
		cout<<root->data<<"  ";
	};
}
//duyet cay theo thu tu giua
void duyet_giua (node * root)
{	if (root==NULL) return;
	else
	{	duyet_giua (root->left);
		cout<<root->data<<"  ";
		duyet_giua (root->right);
	}
}
// tim kiem nut x tren cay. Neu tim thay thi tra ve dia chi cua nut do.
//Neu khong tim thay thi tra ve NULL
node * timkiem(node *root, int x)
{	if (root==NULL) return NULL;
	else 
	{	if ( root->data==x) return root;
		else if (x< root->data) timkiem (root->left, x);
			else timkiem(root->right, x);
	}
}
//ham dem va tra ve so nut trong cay
int sonut(node * root)
{	
	if (root==NULL) return 0;
	else 
		return (sonut(root->left) + sonut(root->right) +1);
}	
//ham dem va tra ve so nut la trong cay
int sonutla(node * root)
{	if (root==NULL) return 0;
	else 
	if((root->left==NULL) && (root->right==NULL) )
		return 1;
		else return ( sonutla(root->left) + sonutla(root->right));
}
		
// Xóa toàn bộ cây:
void xoacay(node * &root){
	if (root == NULL)
		return;
	xoacay(root->left);
	xoacay(root->right);
	delete root;
	root = NULL;
}

//dem so nut cha co du 2 con trong cay
int sonutchadu(node * root)
{	if (root==NULL || ((root->left==NULL && root->right==NULL))) return 0;
	else if (root->left!=NULL && root->right!=NULL)
			return sonutchadu(root->left) + sonutchadu(root->right) +1;
		 else if (root->left==NULL && root->right!=NULL)
			return sonutchadu(root->right);
			else return sonutchadu(root->left);
}

//Hàm tính chiều cao của cây:
int chieucao(node * root){
	// Nút node có chiều cao là 0, nếu đang chỉ có duy nhất nút root
	// (cả phải và trái đều trỏ vào null) thì khi gọi đến lệnh return 
	// trong else, sẽ từ -1 cộng thêm 1 là 0, tức là chiều cao của cây
	// bằng chiều cao của node root.
	if (root == NULL){
		return -1;
	}
	else{
		int chieu_cao_trai = chieucao(root->left);
		int chieu_cao_phai = chieucao(root->right);
		return max(chieu_cao_trai,chieu_cao_phai) + 1;
	}
}

// Hàm tìm phần tử lớn nhất:
int tim_max(node *root){
	if (root != NULL)
		if (root->right == NULL)
			return root->data; // đã trỏ đến phần tử tận cùng của nhánh phải -> là phần tử lớn nhất
		else return tim_max(root->right);
}

// Hàm tìm phần tử nhỏ nhất:
int tim_min(node *root){
	if(root != NULL)
		if (root->left == NULL)
			return root->data;
		else return tim_min(root->left);
}

// In ra các giá trị trong khoảng [k1,k2]:
void in_gia_tri(node* root, int k1, int k2) {
    if (root == NULL) {
        return;
    }

    // Nếu giá trị của nút hiện tại nhỏ hơn k1, duyệt sang nút con bên phải
    if (root->data < k1) {
        in_gia_tri(root->right, k1, k2);
    }
    // Nếu giá trị của nút hiện tại lớn hơn k2, duyệt sang nút con bên trái
    else if (root->data > k2) {
        in_gia_tri(root->left, k1, k2);
    }
    // Nếu giá trị của nút hiện tại nằm trong khoảng [k1; k2], in giá trị và duyệt tiếp sang cả hai nút con
    else {
        cout << " " << root->data;
        in_gia_tri(root->left, k1, k2);
        in_gia_tri(root->right, k1, k2);
    }
}


int main()
{
	//tao 1 cay ban dau rong (root=NULL)
	node * root; //root là biến con trỏ trỏ đến nút gốc của cây
	root=NULL;
	
	//1. Them 8 node moi vao cay:
	//5 -> 2 -> 3 -> 4 -> 1 -> 6 -> 7 -> 8:
	insert_tree(root,5);
	insert_tree(root,2);
	insert_tree(root,3);
	insert_tree(root,4);
	insert_tree(root,1);
	insert_tree(root,6);
	insert_tree(root,7);
	insert_tree(root,8);
	
	//In ra các node vừa thêm vào:
	cout << "1. Cac node vua them vao: ";
	duyet_truoc(root);

	//2. Duyệt cây theo thứ tự trước:
	cout <<"\n\n2. Duyet cay: ";
	cout <<"\n>> Duyet truoc: ";
	duyet_truoc(root);
	cout <<"\n>> Duyet sau: ";
	duyet_sau(root);
	cout << "\n>> Duyet giua: ";
	duyet_giua(root);

	//4. Trả về tổng số node hiện có của cây:
	cout << "\n\n4. Tong so node hien co cua cay: " << sonut(root);

	//5. Số node lá:
	cout << "\n\n5. So nut la cua cay: " << sonutla(root);

	//6. Số node đủ 2 con:
	cout << "\n\n6. So node la co du 2 con: " << sonutchadu(root);

	//7. Chiều cao của cây:
	cout <<"\n\n7. Chieu cao cua cay la: " << chieucao(root);

	//8 .Tìm phần tử lớn nhất:
	cout << "\n\n8. Phan tu max: " << tim_max(root);

	//9. Tìm phần tử min:
	cout << "\n\n9. Phan tu min: " << tim_min(root);

	//10. In ra các giá trị trong khoảng [k1,k2]:
	cout << "\n\n10. In ra cac gia tri thuoc [k1,k2]: " << endl;
	int k1,k2;
	cout << ">> K1 = "; cin >> k1;
	cout << ">> K2 = "; cin >> k2;
	cout << ">> Cac gia tri thoa man:";
	in_gia_tri(root,k1,k2);
	xoacay(root);
	
	return 0;
}
