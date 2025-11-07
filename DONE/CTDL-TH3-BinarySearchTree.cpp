# include <bits/stdc++.h>
using namespace std;

// Kieu cua cac nut tren cay (chua thong tin ve mot sinh vien).
struct Node
{
	int maSV;     // Ma sinh vien
	string hoTen; // Ho ten sinh vien
	Node * left;  // Con tro toi nut con trai
	Node * right; // Con tro toi nut con phai
};

// Cay nhi phan tim kiem (chua thong tin sinh vien)
struct SVTree
{
	Node * root; // Con tro toi nut goc cua cay
};

// Ham khoi tao cay (ban dau cay rong)
void treeInit(SVTree &tree)
{
	tree.root = NULL;
}

// Kiem tra cay co rong hay khong
bool treeIsEmpty(SVTree &tree)
{
	return (tree.root == NULL);
}

// Xoa rong cay (t la goc cua cay)
void treeMakeEmpty(Node * &t)
{
	if (t == NULL)           // Cay da rong roi thi thoat ra
		return;
		
	treeMakeEmpty(t->left);  // Xoa rong cay con trai
	treeMakeEmpty(t->right); // Xoa rong cay con phai
	delete t;			     // Xoa nut goc
	t = NULL;                // Khi cay rong thi phai cho t bang NULL
}
// Xoa het cac nut tren cay
void treeMakeEmpty(SVTree &tree)
{
	treeMakeEmpty(tree.root);
}

// Chen mot sinh vien moi vao cay (t la goc cua cay)
void treeInsert(int maSV, string hoTen, Node * &t) // Cap nhat nut goc nen phai truyen theo tham bien vao ham
{
	if (t == NULL) // Cay dang rong thi nut moi se thanh nut goc
	{
		t = new Node;
		t->maSV = maSV;
		t->hoTen = hoTen;
		t->left = NULL;
		t->right = NULL;
	}
	else if (maSV < t->maSV) // Ma sv nho hon thi them vao nhanh trai
		treeInsert(maSV, hoTen, t->left);
	else if (maSV > t->maSV)
		treeInsert(maSV, hoTen, t->right);
	else
		; // Ma SV da ton tai, khong lam gi ca
}

// Chen mot sinh vien moi vao cay
void treeInsert(SVTree &tree, int maSV, string hoTen)
{
	treeInsert(maSV, hoTen, tree.root);
}

// Ham huy (xoa het cac nut tren cay)
void treeDestroy(SVTree &tree)
{
	treeMakeEmpty(tree);
}

// 1. Chen 1 so sinh vien vao cay, in ra man hinh danh sach sv:
void Print(Node* t)
{
    if (t == NULL)
        return; // Khong co sinh vien nao thi khong lam gi
	
	//In theo thu tu tang dan msv:
	// In nhanh cay ben trai truoc, vi se chua cac phan tu nho hon
    Print(t->left);
    cout << "Ma SV: " << t->maSV << "\tHo ten: " << t->hoTen << endl;
    Print(t->right);
}

//2 . Tim sinh vien theo msv:
// Tim sinh vien theo ma SV (t la goc cua cay)
Node * treeSearch(int maSV, Node * t)
{
	if (t == NULL)
		return NULL;
	
	if (maSV < t->maSV)
		return treeSearch(maSV, t->left);
	else if (maSV > t->maSV)
		return treeSearch(maSV, t->right);
	else
		return t;
}

// Tim sinh vien theo ma SV
Node * treeSearch(SVTree &tree, int maSV)
{
	return treeSearch(maSV, tree.root);
}

// 3.1: Duyet cay theo thu tu truoc (Node Left Right):
void PreOrder (Node *t){
	if (t != NULL){
		cout << t->hoTen <<" -> ";
		PreOrder(t->left);
		PreOrder(t->right);	
	}
}

// 3.2: Duyet cay theo thu tu giua (Left Node Right):
void InOrder (Node *t){
	if (t != NULL){
		InOrder(t->left);
		cout << t->hoTen <<" -> ";
		InOrder(t->right);	
	}
}

// 3.3: Duyet cay theo thu tu sau (Left Right Node):
void PostOrder (Node *t){
	if (t != NULL){
		PostOrder(t->left);
		PostOrder(t->right);
		cout << t->hoTen <<" -> ";	
	}
}

// 4.1. Dem tong so nut:
int CountNodes(Node *t){
	if (t==NULL)
		return 0;
	else return CountNodes(t->left) + CountNodes(t->right) + 1;
}
// 4.2. Dem so nut la va in cac node la ra man hinh:
void CountLeaves(Node *t, int &count){
	if (t!=NULL){
		if ((t->left == NULL) && (t->right==NULL)){
			cout << " " << t->hoTen;
			count ++;
		}
		CountLeaves(t->left,count);
		CountLeaves(t->right,count);
	}
}

//4.3. Dem so node co du 2 con va in ra:
void CountPerfectNode(Node *t, int &count){
	if (t!=NULL){
		if ((t->left != NULL) && (t->right != NULL)){
			cout << " " << t->hoTen;
			count ++;
		}
		CountPerfectNode(t->left,count);
		CountPerfectNode(t->right,count);
	}
}

int main()
{
	// Khoi tao BST quan ly sinh vien:
    SVTree tree;
    treeInit(tree);

    // 1. Chen 8 sinh vien vao cay:
    treeInsert(tree, 5, "A");
    treeInsert(tree, 2, "B");
    treeInsert(tree, 3, "C");
    treeInsert(tree, 4, "D");
    treeInsert(tree, 1, "E");
    treeInsert(tree, 6, "F");
    treeInsert(tree, 7, "G");
    treeInsert(tree, 8, "H");

	// In danh sach sv:
	cout << "1. Danh sach sinh vien:" << endl;
    Print(tree.root);
   	cout << "\n>> MSV_Root = " << tree.root->maSV;
   	
   	// 2. Tim sinh vien theo MSV:
    int maSV;
    cout << "\n\n2. Nhap ma sinh vien can tim: ";
    cin >> maSV;
	// Ham treeSearch tra ve 1 con tro den Node, luu thong tin cua sinh vien can tim:
	// Tao con tro result tro den ket qua cua ham treeSearch
    Node* result = treeSearch(tree, maSV);
    if (result != NULL)
        cout << ">> Ho ten sinh vien: " << result->hoTen << endl;
    else
        cout << ">> Khong tim thay sinh vien." << endl;
	
	//3. Duyet cay:
	//a) Theo thu tu truoc:
	cout << "\n\n3. Duyet cay:";
	cout <<"\n>> Theo thu tu truoc: ";
	PreOrder(tree.root); 
	cout << "Finish";
	
	//b) Theo thu tu giua:
	cout << "\n>> Theo thu tu giua: ";
	InOrder(tree.root);
	cout << "Finish";
	
	//c) Theo thu tu sau:
	cout << "\n>> Theo thu tu sau: ";
	PostOrder(tree.root);
	cout << "Finish";
	
	//4. Dem node:
	//a) Dem tong so Node hien co cua BST:
	cout << "\n\n4. Dem Node:";
	int Nodes = CountNodes(tree.root);
	cout << "\n>> Tong so Node hien co: " << Nodes;
	
	//b) Dem so la:
	int Leaves = 0;
	cout << "\n>> Cac node la (leaves):";
	CountLeaves(tree.root,Leaves);
	cout <<"\n   Co " << Leaves << " node la.";
	
	//c) Dem so nut co du 2 con:
	int PerfectNode = 0;
	cout << "\n>> Cac node co du 2 con:";
	CountPerfectNode(tree.root,PerfectNode);
	cout <<"\n   Co " << PerfectNode << " node co du 2 con.";
	
	//5. Xoa rong cay:
	char choice;
	cout << "\n\n5. Xoa rong cay? [Y/N]: ";
	cin >> choice;
	if (toupper(choice) == 'Y'){
		treeDestroy(tree);
		cout <<">> Cay da duoc xoa!";	
	}
	else 
		cout << ">> Cay chua duoc xoa!";
	
	//6. Kiem tra cay da rong hay chua:
	cout << "\n\n6. Cay da rong? ";
	if (treeIsEmpty(tree)){
		cout << "Yes";
	}
	else
		cout << "No";
    return 0;
}
