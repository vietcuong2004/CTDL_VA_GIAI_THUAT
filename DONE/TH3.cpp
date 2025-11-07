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
void treeInsert(int maSV, string hoTen, Node* &t)
{
	if (t == NULL) // Cay dang rong thi nut moi se thanh nut goc
	{
		t = new Node;
		t->maSV = maSV;
		t->hoTen = hoTen;
		t->left = NULL;
		t->right = NULL;
	}
	else if (maSV < t->maSV)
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

// Ham huy (xoa het cac nut tren cay)
void treeDestroy(SVTree &tree)
{
	treeMakeEmpty(tree);
}

// 1. Chen 1 so sinh vien vao cay, in ra man hinh danh sach sv:
void PrintStudentList(Node* t)
{
    if (t == NULL)
        return;
    PrintStudentList(t->left); 
    cout << "Ma SV: " << t->maSV << "\tHo ten: " << t->hoTen << endl;
	PrintStudentList(t->right);
}

void treePreOrder(Node* t)
{
    if (t == NULL)
        return ;
    
    cout << t->hoTen << "-> ";
    treePreOrder(t->left);
    treePreOrder(t->right);
}

void treeInOrder(Node* t)
{
    if (t == NULL)
        return;
    
    treeInOrder(t->left);
    cout << t->hoTen << " ";
    treeInOrder(t->right);
}

void treePostOrder(Node* t)
{
    if (t == NULL)
        return;
    
    treePostOrder(t->left);
    treePostOrder(t->right);
    cout << t->hoTen << " ";
}

int countNodes(Node* t)
{
    if (t == NULL)
        return 0;
    
    return 1 + countNodes(t->left) + countNodes(t->right);
}

int countLeaves(Node* t)
{
    if (t == NULL)
        return 0;
    
    if (t->left == NULL && t->right == NULL)
        //cout << " " << t->hoTen;
        return 1;
    
    return countLeaves(t->left) + countLeaves(t->right);
}

int countFullNodes(Node* t)
{
    if (t == NULL)
        return 0;
    
    if (t->left != NULL && t->right != NULL)
        return 1 + countFullNodes(t->left) + countFullNodes(t->right);
    
    return countFullNodes(t->left) + countFullNodes(t->right);
}

void treeDestroy(Node* &t)
{
    if (t == NULL)
        return;
    
    treeDestroy(t->left);
    treeDestroy(t->right);
    delete t;
    t = NULL;
}

int main()
{
    SVTree tree;
    treeInit(tree);

    // 1. Chèn 7-8 sinh viên vào cây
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
    PrintStudentList(tree.root);
    // 2. Tìm sinh viên theo mã sinh viên
    int maSV;
    cout << "Nhap ma sinh vien can tim: ";
    cin >> maSV;

    Node* result = treeSearch(tree, maSV);
    if (result != NULL)
        cout << "Ho ten sinh vien: " << result->hoTen << endl;
    else
        cout << "Khong tim thay sinh vien." << endl;

    // 3. Duy?t cây theo th? t? tru?c, gi?a và sau
    cout << "Duyet cay theo thu tu truoc (Pre-order): ";
    treePreOrder(tree.root);
    cout << "Finish";

    cout << "Duyet cay theo thu tu giua (In-order): ";
    treeInOrder(tree.root);
    cout << endl;

    cout << "Duyet cay theo thu tu sau (Post-order): ";
    treePostOrder(tree.root);
    cout << endl;

    // 4. Ð?m s? nút, s? nút lá và s? nút có d? 2 con
    int nodeCount = countNodes(tree.root);
    int leafCount = countLeaves(tree.root);
    int fullNodeCount = countFullNodes(tree.root);

    cout << "So nut: " << nodeCount << endl;
    cout << "So nut la: " << leafCount << endl;
    cout << "So nut co du 2 con: " << fullNodeCount << endl;

    // 5. Xóa r?ng cây
    treeDestroy(tree.root);

    // 6. Ki?m tra cây dã r?ng hay chua
    if (treeIsEmpty(tree))
        cout << "Cay da rong." << endl;
    else
        cout << "Cay khong rong." << endl;

    return 0;
}

