#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;

// This code is used to test Gemini Argon 4. Not solved by the author (TomDebt or TomDev) // *

int n;
vector<vector<int>> M;
vector<int> S_min, S_max;

struct Node {
    int type; // 0: leaf, 1: min, 2: max
    int var_idx;
    int left, right;
};
vector<Node> tree;

int ask(const vector<int>& x) {
    cout << "?";
    for (int i = 1; i <= n; ++i) {
        cout << " " << x[i];
    }
    cout << endl;
    int ans;
    if (!(cin >> ans) || ans == -1) exit(0);
    return ans;
}

int get_M(int i, int j) {
    if (i == j) return 0;
    if (M[i][j] != 0) return M[i][j];

    vector<int> q(n + 1);
    if (S_min[i] <= n) {
        int r = max(j, S_min[i]);
        fill(q.begin(), q.end(), 3);
        for (int k = i; k <= r; ++k) q[k] = 1;
        q[i] = 2;
        q[j] = 2;
        int res = ask(q);
        return M[i][j] = (res == 2 ? 1 : 2); // 1: min, 2: max
    } else {
        int r = max(j, S_max[i]);
        fill(q.begin(), q.end(), 1);
        for (int k = i; k <= r; ++k) q[k] = 3;
        q[i] = 2;
        q[j] = 2;
        int res = ask(q);
        return M[i][j] = (res == 2 ? 2 : 1); // 1: min, 2: max
    }
}

int build(int L, int R) {
    if (L == R) {
        int id = tree.size();
        tree.push_back({0, L, -1, -1});
        return id;
    }
    int root_type = get_M(L, R);
    int low = L, high = R - 1, split_k = L;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (get_M(mid, R) == root_type) {
            split_k = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    int left_child = build(L, split_k);
    int right_child = build(split_k + 1, R);
    int id = tree.size();
    tree.push_back({root_type, -1, left_child, right_child});
    return id;
}

int eval(int u, const vector<int>& x) {
    if (tree[u].type == 0) {
        return x[tree[u].var_idx];
    }
    int l_val = eval(tree[u].left, x);
    int r_val = eval(tree[u].right, x);
    if (tree[u].type == 1) return min(l_val, r_val);
    return max(l_val, r_val);
}

void solve() {
    if (!(cin >> n)) exit(0);
    if (n == -1) exit(0);

    M.assign(n + 1, vector<int>(n + 1, 0));
    S_min.assign(n + 1, n + 1);
    S_max.assign(n + 1, n + 1);
    tree.clear();

    vector<int> q(n + 1);

    for (int i = 1; i <= n; ++i) {
        int low = i, high = n, ans = n + 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            fill(q.begin(), q.end(), 2);
            for (int k = i; k <= mid; ++k) q[k] = 1;
            if (ask(q) == 1) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        S_min[i] = ans;

        if (S_min[i] > n) {
            low = i; high = n; ans = n + 1;
            while (low <= high) {
                int mid = (low + high) / 2;
                fill(q.begin(), q.end(), 1);
                for (int k = i; k <= mid; ++k) q[k] = 2;
                if (ask(q) == 2) {
                    ans = mid;
                    high = mid - 1;
                } else {
                    low = mid + 1;
                }
            }
            S_max[i] = ans;
        }
    }

    int root = build(1, n);

    cout << "!" << endl;
    while (true) {
        vector<int> x(n + 1);
        if (!(cin >> x[1])) exit(0);
        if (x[1] == 0) break;
        if (x[1] == -1) exit(0);
        for (int i = 2; i <= n; ++i) cin >> x[i];
        cout << eval(root, x) << endl;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}