struct Node {
    int k1, k2;         // tối đa 2 khóa (k1 < k2)
    int n;              // số khóa hiện có (1 hoặc 2)
    Node *c1, *c2, *c3; // tối đa 3 con (trái, giữa, phải)
};
//O(1)
Node* taoNode(int k, Node* c1 = NULL, Node* c2 = NULL) {
    Node* p = new Node;
    p->k1 = k; p->k2 = 0;
    p->n = 1;
    p->c1 = c1; p->c2 = c2; p->c3 = NULL;
    return p;}
//  O(1)
bool laLa(Node* p) {return p->c1 == NULL;}
// Hàm đệ quy thêm khóa x; nếu node bị tách (tràn 3 khóa), đẩy khóa giữa lên qua biến up và trả về nhánh phải mới
// O(log n) (do call stack đệ quy)
Node* themDeQuy(Node* r, int x, int& up) {
    if (x == r->k1 || (r->n == 2 && x == r->k2)) return NULL; // bỏ qua nếu trùng
    // 1. Nếu là node lá -> chèn trực tiếp
    if (laLa(r)) {
        if (r->n == 1) { // còn chỗ -> xếp lại thứ tự
            if (x < r->k1) { r->k2 = r->k1; r->k1 = x; }
            else r->k2 = x;
            r->n = 2;
            return NULL;
        } else { // đã đủ 2 khóa -> tách làm đôi, đẩy khóa giữa lên
            int a = r->k1, b = r->k2, c = x;
            if (c < a) swap(a, c);
            if (c < b) swap(b, c); // lúc này a < b < c
            r->k1 = a; r->n = 1;
            up = b;
            return taoNode(c); // trả về node mới bên phải chứa c
        }
    }
    // 2. Nếu chưa phải lá -> đi xuống nhánh con tương ứng
    Node* moi = NULL;
    int kLen = 0;
    int huong = 0;
    if (x < r->k1) { moi = themDeQuy(r->c1, x, kLen); huong = 1;} 
    else if (r->n == 1 || x < r->k2) { moi = themDeQuy(r->c2, x, kLen); huong = 2; } 
    else { moi = themDeQuy(r->c3, x, kLen); huong = 3; }
    if (moi == NULL) return NULL; // nhánh dưới không bị tách
    // 3. Nhánh dưới bị tách, nhận kLen và node mới đẩy lên
    if (r->n == 1) { // node hiện tại mới có 1 khóa 
        if (huong == 1) {
            r->k2 = r->k1; r->k1 = kLen;
            r->c3 = r->c2; r->c2 = moi;
        } else {
            r->k2 = kLen;
            r->c3 = moi;}
        r->n = 2;
        return NULL;
    } else { // node hiện tại đã có 2 khóa -> tách tiếp và đẩy lên trên
        int a, b, c;
        Node *n1, *n2, *n3, *n4;
        if (huong == 1) {
            a = kLen; b = r->k1; c = r->k2;
            n1 = r->c1; n2 = moi; n3 = r->c2; n4 = r->c3;
        } else if (huong == 2) {
            a = r->k1; b = kLen; c = r->k2;
            n1 = r->c1; n2 = r->c2; n3 = moi; n4 = r->c3;
        } else {
            a = r->k1; b = r->k2; c = kLen;
            n1 = r->c1; n2 = r->c2; n3 = r->c3; n4 = moi;}
        r->k1 = a; r->n = 1;
        r->c1 = n1; r->c2 = n2; r->c3 = NULL;
        up = b;
        return taoNode(c, n3, n4);
    }
}

//O(log n)
Node* them(Node* root, int x) {
    if (root == NULL) return taoNode(x);
    int up = 0;
    Node* moi = themDeQuy(root, x, up);
    if (moi != NULL) { // nếu gốc cũng bị tách -> tạo gốc mới cao hơn 1 tầng
        return taoNode(up, root, moi); }
    return root;
}
// Tìm kiếm khóa x
// O(log n) (O(1) nếu viết bằng vòng lặp while)
bool tim(Node* r, int x) {
    if (r == NULL) return false;
    if (x == r->k1 || (r->n == 2 && x == r->k2)) return true;
    if (x < r->k1) return tim(r->c1, x);
    if (r->n == 1 || x < r->k2) return tim(r->c2, x);
    return tim(r->c3, x);}
// Duyệt tăng dần (Inorder)
// Thời gian: O(n) | Không gian: O(log n)
void duyet(Node* r) {
    if (r == NULL) return;
    duyet(r->c1);
    cout << r->k1 << " ";
    duyet(r->c2);
    if (r->n == 2) {
        cout << r->k2 << " ";
        duyet(r->c3);
    }
}
