/* KMP 算法，用于寻找匹配模式串的字串 */
#include <iostream>
#include <string>

using namespace std;

void find(string s, string sub) {
    /*
        两个技巧：
        1. 在开头加上空格，使第一个有效字符串从 1 开始计数（便于处理边界问题）
        2.
       在模式串和字串中间加上一个他们不包含的字符，将匹配问题巧妙地转化为前后缀问题
        （事实上这是一个相对复杂的 DP 问题，其状态转移方程较难推导）
    */
    string tmp = ' ' + sub + '@' + s;
    int len = tmp.size();
    int m = sub.size();
    // pi 数组，pi[i] 表示 1 ~ i 区间内的字串的最大公共前后缀长度
    int pi[len + 5] = {0, 0};
    for (int i = 2, j = 0; i < len; i++) {
        /*
            如果最大公共前缀的下一个字符和第 i 个字符相等，那么这就是 1 ~ i
           的最大公共前后缀 如果不相等，找次长的公共前后缀（其实就是 s 的 border
           的 boreder 也是 s 的 border） 边界条件：有可能最终 j = pi[0] =
           0，还是没有找到，说明 1 ~ i 内没有公共前后缀 此时的记录也是正常的
           pi[i] = j = 0
        */
        while (j && tmp[j + 1] != tmp[i]) {
            j = pi[j];
        }
        if (tmp[j + 1] == tmp[i]) {
            j++;
        }
        pi[i] = j;

        if (j == m) {
            cout << i - 2 * m << ' ';
        }
    }
    cout << endl;
    return;
}

int main() {
    string s, sub;
    cin >> s >> sub;
    if (sub.size() > s.size()) {
        return 1;
    }

    find(s, sub);
}