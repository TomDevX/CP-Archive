#include <bits/stdc++.h>
using namespace std;

const int INF = 1e8;
const int NINF = -1e8;

struct Edge {
    int to, id;
};

int n, m;
vector<vector<Edge>> adj;
vector<pair<int, int>> edges;
vector<int> dfn, low, parent_node, parent_edge;
int timer;
vector<vector<int>> cycles;
vector<int> vertex_cycle;
vector<bool> is_cycle_edge;

void dfs_cycles(int u, int p, int pe) {
    dfn[u] = low[u] = ++timer;
    parent_node[u] = p;
    parent_edge[u] = pe;
    for (auto& e : adj[u]) {
        int v = e.to, id = e.id;
        if (id == pe) continue;
        if (dfn[v]) {
            low[u] = min(low[u], dfn[v]);
            if (dfn[v] < dfn[u]) {
                vector<int> cyc;
                int cur = u;
                while (cur != v) {
                    cyc.push_back(cur);
                    is_cycle_edge[parent_edge[cur]] = true;
                    cur = parent_node[cur];
                }
                cyc.push_back(v);
                is_cycle_edge[id] = true;
                int cid = cycles.size();
                cycles.push_back(cyc);
                for (int x : cyc) vertex_cycle[x] = cid;
            }
        } else {
            dfs_cycles(v, u, id);
            low[u] = min(low[u], low[v]);
        }
    }
}

vector<int> tail_memo;
int get_tail_len(int d_id) {
    if (tail_memo[d_id] != -2) return tail_memo[d_id];
    int eid = d_id / 2;
    if (is_cycle_edge[eid]) return tail_memo[d_id] = -1;
    int u = (d_id % 2 == 0) ? edges[eid].second : edges[eid].first;
    if (vertex_cycle[u] != -1 || adj[u].size() > 2) return tail_memo[d_id] = -1;
    if (adj[u].size() == 1) return tail_memo[d_id] = 1;
    for (auto& e : adj[u]) {
        if (e.id == eid) continue;
        int nd = e.id * 2 + (edges[e.id].first == u ? 0 : 1);
        int sub = get_tail_len(nd);
        if (sub == -1) return tail_memo[d_id] = -1;
        return tail_memo[d_id] = 1 + sub;
    }
    return tail_memo[d_id] = -1;
}

struct Choice {
    int type = -1;
    int wR_d = -1, wV_d = -1;
    int zL_d = -1, zR_d = -1;
    int cyc_dir = 0;
};

vector<int> dp_memo;
vector<Choice> choice_memo;

bool can_pair_right(int d1, int d2);
int solve_dp(int d_id);

bool can_pair_right(int d1, int d2) {
    if (d1 == -1 && d2 == -1) return true;
    if (d1 != -1 && d2 == -1) return solve_dp(d1) >= 0;
    if (d1 == -1 && d2 != -1) return solve_dp(d2) >= 0;
    int t1 = get_tail_len(d1), t2 = get_tail_len(d2);
    if (t1 != -1 && solve_dp(d2) >= t1) return true;
    if (t2 != -1 && solve_dp(d1) >= t2) return true;
    return false;
}

int solve_dp(int d_id) {
    if (dp_memo[d_id] != NINF - 1) return dp_memo[d_id];
    int tl = get_tail_len(d_id);
    if (tl != -1) {
        int eid = d_id / 2;
        int u = (d_id % 2 == 0) ? edges[eid].second : edges[eid].first;
        int next_d = -1;
        for (auto& e : adj[u]) {
            if (e.id != eid) next_d = e.id * 2 + (edges[e.id].first == u ? 0 : 1);
        }
        choice_memo[d_id] = {0, next_d, -1, -1, -1, 0};
        return dp_memo[d_id] = INF;
    }

    int eid = d_id / 2;
    int u = (d_id % 2 == 0) ? edges[eid].second : edges[eid].first;

    int best = NINF;
    Choice best_ch;

    if (vertex_cycle[u] == -1) {
        vector<int> ch_d;
        for (auto& e : adj[u]) {
            if (e.id == eid) continue;
            int nd = e.id * 2 + (edges[e.id].first == u ? 0 : 1);
            ch_d.push_back(nd);
        }
        if (ch_d.size() <= 2) {
            if (ch_d.empty()) {
                best = INF;
                best_ch = {0, -1, -1, -1, -1, 0};
            } else if (ch_d.size() == 1) {
                int sub = solve_dp(ch_d[0]);
                if (sub > NINF / 2) {
                    int val = min(INF, 1 + sub);
                    if (val > best) {
                        best = val;
                        best_ch = {0, ch_d[0], -1, -1, -1, 0};
                    }
                }
            }
            for (int i = 0; i < (int)ch_d.size(); ++i) {
                int wV_d = ch_d[i];
                int wR_d = (ch_d.size() == 2) ? ch_d[1 - i] : -1;
                int v = (wV_d % 2 == 0) ? edges[wV_d / 2].second : edges[wV_d / 2].first;
                if (vertex_cycle[v] != -1) continue;

                vector<int> v_ch;
                for (auto& e : adj[v]) {
                    if (e.id == wV_d / 2) continue;
                    int nd = e.id * 2 + (edges[e.id].first == v ? 0 : 1);
                    v_ch.push_back(nd);
                }
                if (v_ch.size() > 2) continue;

                vector<pair<int, int>> assigns;
                if (v_ch.empty()) assigns.push_back({-1, -1});
                else if (v_ch.size() == 1) {
                    assigns.push_back({-1, v_ch[0]});
                    assigns.push_back({v_ch[0], -1});
                } else {
                    assigns.push_back({v_ch[0], v_ch[1]});
                    assigns.push_back({v_ch[1], v_ch[0]});
                }

                for (auto& as : assigns) {
                    int zL_d = as.first, zR_d = as.second;
                    int x_val = 0;
                    if (zL_d != -1) {
                        int t_len = get_tail_len(zL_d);
                        if (t_len == -1) continue;
                        x_val = -t_len;
                    }
                    if (x_val <= best) continue;
                    if (can_pair_right(wR_d, zR_d)) {
                        best = x_val;
                        best_ch = {1, wR_d, wV_d, zL_d, zR_d, 0};
                    }
                }
            }
        }
    } else {
        int cid = vertex_cycle[u];
        const auto& cyc = cycles[cid];
        int sz = cyc.size();
        if (sz % 2 == 0) {
            int k = sz / 2;
            int idx = -1;
            for (int i = 0; i < sz; ++i) if (cyc[i] == u) { idx = i; break; }

            auto get_out_d = [&](int x) -> int {
                for (auto& e : adj[x]) {
                    if (!is_cycle_edge[e.id]) {
                        return e.id * 2 + (edges[e.id].first == x ? 0 : 1);
                    }
                }
                return -1;
            };

            for (int dir : {-1, 1}) {
                bool ok = true;
                for (int step = 1; step < k - 1; ++step) {
                    int x1 = cyc[(idx + step * dir + sz) % sz];
                    int x2 = cyc[(idx + (sz - 1 - step) * dir + sz) % sz];
                    if (adj[x1].size() > 2 || adj[x2].size() > 2) {
                        ok = false;
                        break;
                    }
                }
                if (!ok) continue;

                int u_opp = cyc[(idx + (sz - 1) * dir + sz) % sz];
                int r_top = cyc[(idx + (k - 1) * dir + sz) % sz];
                int r_bot = cyc[(idx + k * dir + sz) % sz];

                int d_L = get_out_d(u_opp);
                int x_val = 0;
                if (d_L != -1) {
                    int t_len = get_tail_len(d_L);
                    if (t_len == -1) continue;
                    x_val = -t_len;
                }
                if (x_val <= best) continue;
                int d_R1 = get_out_d(r_top);
                int d_R2 = get_out_d(r_bot);
                if (can_pair_right(d_R1, d_R2)) {
                    best = x_val;
                    best_ch = {2, d_R1, -1, d_L, d_R2, dir};
                }
            }
        }
    }

    choice_memo[d_id] = best_ch;
    return dp_memo[d_id] = best;
}

vector<pair<int, int>> ans_coords;

void place_tail(int d_id, int r, int c, int dc) {
    int cur_d = d_id;
    while (cur_d != -1) {
        int eid = cur_d / 2;
        int u = (cur_d % 2 == 0) ? edges[eid].second : edges[eid].first;
        ans_coords[u] = {r, c};
        c += dc;
        int next_d = -1;
        for (auto& e : adj[u]) {
            if (e.id == eid) continue;
            next_d = e.id * 2 + (edges[e.id].first == u ? 0 : 1);
        }
        cur_d = next_d;
    }
}

void reconstruct_dp(int d_id, int r, int c, int dc);

void reconstruct_pair(int d1, int d2, int r, int c, int dc) {
    if (d1 == -1 && d2 == -1) return;
    if (d1 != -1 && d2 == -1) {
        reconstruct_dp(d1, r, c, dc);
        return;
    }
    if (d1 == -1 && d2 != -1) {
        reconstruct_dp(d2, 1 - r, c, dc);
        return;
    }
    int t1 = get_tail_len(d1);
    if (t1 != -1 && solve_dp(d2) >= t1) {
        place_tail(d1, r, c, dc);
        reconstruct_dp(d2, 1 - r, c, dc);
    } else {
        place_tail(d2, 1 - r, c, dc);
        reconstruct_dp(d1, r, c, dc);
    }
}

void reconstruct_dp(int d_id, int r, int c, int dc) {
    solve_dp(d_id);
    int eid = d_id / 2;
    int u = (d_id % 2 == 0) ? edges[eid].second : edges[eid].first;
    Choice ch = choice_memo[d_id];

    if (ch.type == 0) {
        ans_coords[u] = {r, c};
        if (ch.wR_d != -1) reconstruct_dp(ch.wR_d, r, c + dc, dc);
    } else if (ch.type == 1) {
        ans_coords[u] = {r, c};
        int v = (ch.wV_d % 2 == 0) ? edges[ch.wV_d / 2].second : edges[ch.wV_d / 2].first;
        ans_coords[v] = {1 - r, c};
        if (ch.zL_d != -1) place_tail(ch.zL_d, 1 - r, c - dc, -dc);
        reconstruct_pair(ch.wR_d, ch.zR_d, r, c + dc, dc);
    } else if (ch.type == 2) {
        int cid = vertex_cycle[u];
        const auto& cyc = cycles[cid];
        int sz = cyc.size();
        int k = sz / 2;
        int idx = -1;
        for (int i = 0; i < sz; ++i) if (cyc[i] == u) { idx = i; break; }
        int dir = ch.cyc_dir;
        for (int step = 0; step < k; ++step) {
            int x1 = cyc[(idx + step * dir + sz) % sz];
            int x2 = cyc[(idx + (sz - 1 - step) * dir + sz) % sz];
            ans_coords[x1] = {r, c + step * dc};
            ans_coords[x2] = {1 - r, c + step * dc};
        }
        if (ch.zL_d != -1) place_tail(ch.zL_d, 1 - r, c - dc, -dc);
        reconstruct_pair(ch.wR_d, ch.zR_d, r, c + k * dc, dc);
    }
}

void solve() {
    cin >> n >> m;
    adj.assign(n + 1, {});
    edges.clear();
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        edges.push_back({u, v});
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }

    if (n == 1) {
        cout << "Yes\n0 0\n";
        return;
    }

    for (int i = 1; i <= n; ++i) {
        if (adj[i].size() > 3) {
            cout << "No\n";
            return;
        }
    }

    dfn.assign(n + 1, 0);
    low.assign(n + 1, 0);
    parent_node.assign(n + 1, 0);
    parent_edge.assign(n + 1, -1);
    timer = 0;
    cycles.clear();
    vertex_cycle.assign(n + 1, -1);
    is_cycle_edge.assign(m, false);

    dfs_cycles(1, 0, -1);

    for (int cid = 0; cid < (int)cycles.size(); ++cid) {
        int sz = cycles[cid].size();
        if (sz % 2 != 0) {
            cout << "No\n";
            return;
        }
        int deg3_cnt = 0;
        for (int x : cycles[cid]) {
            if (adj[x].size() > 2) deg3_cnt++;
        }
        if (deg3_cnt > 4) {
            cout << "No\n";
            return;
        }
    }

    tail_memo.assign(2 * m, -2);
    dp_memo.assign(2 * m, NINF - 1);
    choice_memo.assign(2 * m, Choice());
    ans_coords.assign(n + 1, {0, 0});

    for (int i = 0; i < m; ++i) {
        if (is_cycle_edge[i]) continue;
        int d1 = 2 * i;
        int d2 = 2 * i + 1;
        int x1 = solve_dp(d1);
        int x2 = solve_dp(d2);
        if (x1 > NINF / 2 && x2 > NINF / 2 && (long long)x1 + x2 >= 0) {
            reconstruct_dp(d2, 0, 0, -1);
            reconstruct_dp(d1, 0, 1, 1);
            cout << "Yes\n";
            for (int j = 1; j <= n; ++j) cout << ans_coords[j].first << " " << ans_coords[j].second << "\n";
            return;
        }
    }

    for (int i = 0; i < m; ++i) {
        if (is_cycle_edge[i]) continue;
        int u = edges[i].first, v = edges[i].second;
        if (vertex_cycle[u] != -1 || vertex_cycle[v] != -1) continue;

        vector<int> u_ch, v_ch;
        for (auto& e : adj[u]) if (e.id != i) u_ch.push_back(e.id * 2 + (edges[e.id].first == u ? 0 : 1));
        for (auto& e : adj[v]) if (e.id != i) v_ch.push_back(e.id * 2 + (edges[e.id].first == v ? 0 : 1));

        vector<pair<int, int>> u_as, v_as;
        if (u_ch.empty()) u_as.push_back({-1, -1});
        else if (u_ch.size() == 1) { u_as.push_back({u_ch[0], -1}); u_as.push_back({-1, u_ch[0]}); }
        else if (u_ch.size() == 2) { u_as.push_back({u_ch[0], u_ch[1]}); u_as.push_back({u_ch[1], u_ch[0]}); }

        if (v_ch.empty()) v_as.push_back({-1, -1});
        else if (v_ch.size() == 1) { v_as.push_back({v_ch[0], -1}); v_as.push_back({-1, v_ch[0]}); }
        else if (v_ch.size() == 2) { v_as.push_back({v_ch[0], v_ch[1]}); v_as.push_back({v_ch[1], v_ch[0]}); }

        for (auto& ua : u_as) {
            for (auto& va : v_as) {
                if (can_pair_right(ua.first, va.first) && can_pair_right(ua.second, va.second)) {
                    ans_coords[u] = {0, 0};
                    ans_coords[v] = {1, 0};
                    reconstruct_pair(ua.first, va.first, 0, -1, -1);
                    reconstruct_pair(ua.second, va.second, 0, 1, 1);
                    cout << "Yes\n";
                    for (int j = 1; j <= n; ++j) cout << ans_coords[j].first << " " << ans_coords[j].second << "\n";
                    return;
                }
            }
        }
    }

    if (!cycles.empty()) {
        const auto& cyc = cycles[0];
        int sz = cyc.size();
        int k = sz / 2;
        auto get_out_d = [&](int x) -> int {
            for (auto& e : adj[x]) {
                if (!is_cycle_edge[e.id]) return e.id * 2 + (edges[e.id].first == x ? 0 : 1);
            }
            return -1;
        };

        for (int idx = 0; idx < sz; ++idx) {
            bool ok = true;
            for (int step = 1; step < k - 1; ++step) {
                int x1 = cyc[(idx + step) % sz];
                int x2 = cyc[(idx + sz - 1 - step) % sz];
                if (adj[x1].size() > 2 || adj[x2].size() > 2) {
                    ok = false;
                    break;
                }
            }
            if (!ok) continue;

            int l_top = cyc[idx], l_bot = cyc[(idx + sz - 1) % sz];
            int r_top = cyc[(idx + k - 1) % sz], r_bot = cyc[(idx + k) % sz];
            int dL1 = get_out_d(l_top), dL2 = get_out_d(l_bot);
            int dR1 = get_out_d(r_top), dR2 = get_out_d(r_bot);

            if (can_pair_right(dL1, dL2) && can_pair_right(dR1, dR2)) {
                for (int step = 0; step < k; ++step) {
                    int x1 = cyc[(idx + step) % sz];
                    int x2 = cyc[(idx + sz - 1 - step) % sz];
                    ans_coords[x1] = {0, step};
                    ans_coords[x2] = {1, step};
                }
                reconstruct_pair(dL1, dL2, 0, -1, -1);
                reconstruct_pair(dR1, dR2, 0, k, 1);
                cout << "Yes\n";
                for (int j = 1; j <= n; ++j) cout << ans_coords[j].first << " " << ans_coords[j].second << "\n";
                return;
            }
        }
    }

    cout << "No\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (cin >> t) {
        while (t--) solve();
    }
    return 0;
}