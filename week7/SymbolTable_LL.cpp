struct Node {
    string k;
    int v;
    Node* next;};

int get(Node* head, string k) { //O(n) (duyet tuan tu tu dau den cuoi)
    for (Node* p = head; p != nullptr; p = p->next) {if (p->k == k) return p->v;}
    return -1;}

Node* put(Node* head, string k, int v) { //O(n) (duyet kiem tra trung key, chen dau mat O(1))
    for (Node* p = head; p != nullptr; p = p->next) {
        if (p->k == k) {  p->v = v;
                          return head; }
    }
    return new Node{k, v, head};}

Node* del(Node* head, string k) { //O(n) (duyet tim node dung truoc node can xoa)
    if (!head) return nullptr;
    if (head->k == k) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
        return head; }
    Node* p = head;
    while (p->next && p->next->k != k) {p = p->next;}
    if (p->next) {
        Node* tmp = p->next;
        p->next = tmp->next;
        delete tmp; }
    return head;
}

bool contains(Node* head, string k) { return get(head, k) != -1;} //O(n) 

bool isEmpty(Node* head) { return head == nullptr;} //O(1)

int size(Node* head) { // O(n)
    int cnt = 0;
    for (Node* p = head; p != nullptr; p = p->next) cnt++;
    return cnt;}

void keys(Node* head) { // O(n)
    for (Node* p = head; p != nullptr; p = p->next) {cout << p->k << " ";}
    cout << endl;}
