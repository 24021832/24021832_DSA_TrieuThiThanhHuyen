struct Node {
    int data;
    Node *l, *r;
    int h;};

Node* taoNode(int x) {
    Node* p = new Node;
    p->data = x;
    p->l = p->r = NULL;
    p->h = 1;
    return p;}

int cao(Node* p) {
    if (p == NULL) return 0;
    return p->h;}

int canBang(Node* p) {
    if (p == NULL) return 0;
    return cao(p->l) - cao(p->r);}

Node* xoayPhai(Node* y) {
    Node* x = y->l;
    Node* t = x->r;
    x->r = y;
    y->l = t;
    y->h = max(cao(y->l), cao(y->r)) + 1;
    x->h = max(cao(x->l), cao(x->r)) + 1;
    return x;}
Node* xoayTrai(Node* x) {
    Node* y = x->r;
    Node* t = y->l;
    y->l = x;
    x->r = t;
    x->h = max(cao(x->l), cao(x->r)) + 1;
    y->h = max(cao(y->l), cao(y->r)) + 1;
    return y;}
Node* them(Node* root, int x) { //O(log n)
    if (root == NULL) return taoNode(x);
    if (x < root->data)
        root->l = them(root->l, x);
    else if (x > root->data)
        root->r = them(root->r, x);
    else
        return root;

    root->h = 1 + max(cao(root->l), cao(root->r));
    int cb = canBang(root);
    // Lệch trái - trái
    if (cb > 1 && x < root->l->data)     return xoayPhai(root);
    // Lệch phải - phải
    if (cb < -1 && x > root->r->data)    return xoayTrai(root);
    // Lệch trái - phải
    if (cb > 1 && x > root->l->data) {
        root->l = xoayTrai(root->l);
        return xoayPhai(root);}
    // Lệch phải - trái
    if (cb < -1 && x < root->r->data) {
        root->r = xoayPhai(root->r);
        return xoayTrai(root);}
    return root;}

Node* timMin(Node* root) { // Thời gian: O(log n) | Không gian: O(1)
    Node* p = root;
    while (p->l != NULL) p = p->l;
    return p;}
//O(log n) 
Node* xoa(Node* root, int x) {
    if (root == NULL) return root;

    if (x < root->data)         root->l = xoa(root->l, x);
    else if (x > root->data)    root->r = xoa(root->r, x);
    else {
        if (root->l == NULL || root->r == NULL) {
            Node* tam = root->l ? root->l : root->r;
            if (tam == NULL) {
                tam = root;
                root = NULL;
            } else { *root = *tam; }
            delete tam;
        } else {
            Node* tam = timMin(root->r);
            root->data = tam->data;
            root->r = xoa(root->r, tam->data);
        }
    }
    if (root == NULL) return root;

    root->h = 1 + max(cao(root->l), cao(root->r));
    int cb = canBang(root);
    if (cb > 1 && canBang(root->l) >= 0)     return xoayPhai(root);

    if (cb > 1 && canBang(root->l) < 0) {
        root->l = xoayTrai(root->l);
        return xoayPhai(root); }
    if (cb < -1 && canBang(root->r) <= 0)    return xoayTrai(root);
    if (cb < -1 && canBang(root->r) > 0) {
        root->r = xoayPhai(root->r);
        return xoayTrai(root);}
    return root;
}
