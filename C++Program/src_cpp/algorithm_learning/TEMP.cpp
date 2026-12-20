#include <iostream>

using namespace std;

const int N = 110;
int a, b;
int total;
bool st[N][N];

void dfs(int i, int j) {
    const static int di[4] = {-1, 0, 1, 0};
    const static int dj[4] = {0, 1, 0, -1};
    if (i >= a || i <= 0 || j >= b || j <= 0) {
        total++;
        return;
    }
    st[i][j] = true;
    for (int k = 0; k < 4; k++) {
        int x = i + di[k], y = j + dj[k];
        if (st[x][y]) {
            continue;
        }
        dfs(x, y);
    }
    st[i][j] = false;
}

int main() {
    cin >> a >> b;

    for (int j = 1; j < b; j++) {
        st[0][j] = true;
        dfs(1, j);
        st[0][j] = false;
    }

    for (int i = 1; i < a; i++) {
        st[i][0] = true;
        dfs(i, 1);
        st[i][0] = false;
    }

    cout << total << endl;
    return 0;
}
