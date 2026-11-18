struct ST {
    string k[100];
    int v[100];
    int n = 0;};

int rankKey(ST &st, string key) { //O(log n)
    int l = 0, r = st.n - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (key < st.k[m]) r = m - 1;
        else if (key > st.k[m]) l = m + 1;
        else return m;}
    return l;}

int get(ST &st, string key) { //  O(log n)
    if (st.n == 0) return -1;
    int i = rankKey(st, key);
    if (i < st.n && st.k[i] == key) return st.v[i];
    return -1;}

void put(ST &st, string key, int val) { // O(n) (tim kiem O(log n) + dich phai mang O(n))
    int i = rankKey(st, key);
    if (i < st.n && st.k[i] == key) { st.v[i] = val;
                                      return;}
    for (int j = st.n; j > i; j--) { st.k[j] = st.k[j - 1];
                                     st.v[j] = st.v[j - 1]; }
    st.k[i] = key;
    st.v[i] = val;
    st.n++;}

void del(ST &st, string key) { // O(n) (tim kiem O(log n) + dich trai mang O(n))
    if (st.n == 0) return;
    int i = rankKey(st, key);
    if (i == st.n || st.k[i] != key) return;
    for (int j = i; j < st.n - 1; j++) { st.k[j] = st.k[j + 1];
                                         st.v[j] = st.v[j + 1]; }
    st.n--;}

bool contains(ST &st, string key) { return get(st, key) != -1; } // O(log n) 

bool isEmpty(ST &st) { return st.n == 0; } // O(1)

int size(ST &st) { return st.n; } // O(1)

void keys(ST &st) { // O(n)
    for (int i = 0; i < st.n; i++) { cout << st.k[i] << " "; }
    cout << endl;}
