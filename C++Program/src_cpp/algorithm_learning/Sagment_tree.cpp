#include <iostream>
using namespace std;

struct SagmentTree {

    typedef struct node {
        long long left, right, sum, add;
    } node;

    node *tree = nullptr;
    int size = 0;
    int len = 0;

  public:
    SagmentTree(int len) {
        this->len = len;
        this->size = 4 * len + 5;
        tree = new node[size];
    }

    SagmentTree(int len, int *list) {
        this->len = len;
        this->size = 4 * len + 5;
        tree = new node[size];
        buildTree(list, 1, len);
    }

    ~SagmentTree() {
        delete[] tree;
        tree = nullptr;
    }

    long long querySum(long long left, long long right, int p = 1) {
        long long total = 0;
        if (left <= tree[p].left && tree[p].right <= right) {
            return tree[p].sum;
        }

        int mid = (tree[p].left + tree[p].right) >> 1;
        pass(p);
        if (left <= mid) {
            total += querySum(left, right, Lson(p));
        }
        if (mid + 1 <= right) {
            total += querySum(left, right, Rson(p));
        }

        return total;
    }

    void modify(long long idx, long long add, int p = 1) {
        if (tree[p].left == idx && tree[p].right == idx) {
            tree[p].sum += add;
            return;
        }

        int mid = (tree[p].left + tree[p].right) >> 1;
        pass(p);
        if (idx <= mid) {
            modify(idx, add, Lson(p));
        } else {
            modify(idx, add, Rson(p));
        }
        join(p);
    }

    void modify(long long left, long long right, long long add, int p = 1) {
        if (left <= tree[p].left && tree[p].right <= right) {
            signal(p, add);
            return;
        }

        int mid = (tree[p].left + tree[p].right) >> 1;
        pass(p);
        if (left <= mid) {
            modify(left, right, add, Lson(p));
        }
        if (mid + 1 <= right) {
            modify(left, right, add, Rson(p));
        }
        join(p);
    }

    void buildTree(int *list, int left, int right, int p = 1) {
        tree[p].left = left;
        tree[p].right = right;
        tree[p].sum = 0;

        if (left == right) {
            tree[p].sum = list[left];
            return;
        }

        int mid = (right + left) >> 1;
        buildTree(list, left, mid, Lson(p));
        buildTree(list, mid + 1, right, Rson(p));
        join(p);
    }

  private:
    void join(int p) { tree[p].sum = tree[Lson(p)].sum + tree[Rson(p)].sum; }
    void pass(int p) {
        if (tree[p].add) {
            signal(Lson(p), tree[p].add);
            signal(Rson(p), tree[p].add);
            tree[p].add = 0;
        }
    }
    int Lson(int p) { return p << 1; }
    int Rson(int p) { return p << 1 | 1; }
    void signal(int p, long long add) {
        tree[p].sum += (tree[p].right - tree[p].left + 1) * add;
        tree[p].add += add;
    }
};

const int N = 5e5 + 10;
SagmentTree tr(N);
int len, m;
int a[N];

int main() {
    cin >> len >> m;
    for (int i = 1; i <= len; i++) {
        cin >> a[i];
    }
    tr.buildTree(a, 1, len);

    while (m--) {
        int q, x;
        long long k;
        cin >> q >> x >> k;
        if (q == 1) {
            tr.modify(x, tr.querySum(x, x) + k);
        } else if (q == 2) {
            cout << tr.querySum(x, k) << '\n';
        }
    }
}
