#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Edge {
    int to, id;
};

struct SegTree {
    int n;
    vector<int> tree;

    void init(int size) {
        n = size;
        tree.assign(2 * n, 0);
    }

    void update(int p, int val) {
        for (tree[p += n] = val; p > 1; p >>= 1) {
            tree[p >> 1] = max(tree[p], tree[p ^ 1]);
        }
    }

    // Máximo en el rango inclusivo [l, r]
    int query(int l, int r) {
        int res = 0;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, tree[l++]);
            if (r & 1) res = max(res, tree[--r]);
        }
        return res;
    }
};

const int MAXN = 10005;
vector<Edge> adj[MAXN];
int parent_node[MAXN], depth[MAXN], heavy[MAXN], head[MAXN], pos[MAXN];
int edge_node[MAXN], edge_cost[MAXN];
int cur_pos;
SegTree seg;

int dfs_sz(int u, int p, int d) {
    parent_node[u] = p;
    depth[u] = d;
    heavy[u] = -1;
    int size = 1, max_sub = 0;

    for (const auto& e : adj[u]) {
        if (e.to == p) continue;
        edge_node[e.id] = e.to; // La arista se guarda en el nodo hijo
        int sub = dfs_sz(e.to, u, d + 1);
        size += sub;
        if (sub > max_sub) {
            max_sub = sub;
            heavy[u] = e.to;
        }
    }
    return size;
}

void dfs_hld(int u, int h) {
    head[u] = h;
    pos[u] = cur_pos++;
    if (heavy[u] != -1) {
        dfs_hld(heavy[u], h);
    }
    for (const auto& e : adj[u]) {
        if (e.to != parent_node[u] && e.to != heavy[u]) {
            dfs_hld(e.to, e.to);
        }
    }
}

int query_path(int u, int v) {
    int res = 0;
    while (head[u] != head[v]) {
        if (depth[head[u]] < depth[head[v]]) swap(u, v);
        res = max(res, seg.query(pos[head[u]], pos[u]));
        u = parent_node[head[u]];
    }
    if (u != v) {
        if (depth[u] > depth[v]) swap(u, v);
        // pos[u] + 1 excluye la arista superior al LCA
        res = max(res, seg.query(pos[u] + 1, pos[v]));
    }
    return res;
}

void solve() {
    int n;
    if (!(cin >> n)) return;

    for (int i = 1; i <= n; ++i) {
        adj[i].clear();
    }

    for (int i = 1; i < n; ++i) {
        int u, v, c;
        cin >> u >> v >> c;
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
        edge_cost[i] = c;
    }

    cur_pos = 0;
    dfs_sz(1, 0, 0);
    dfs_hld(1, 1);

    seg.init(n);
    for (int i = 1; i < n; ++i) {
        seg.update(pos[edge_node[i]], edge_cost[i]);
    }

    string cmd;
    while (cin >> cmd && cmd != "DONE") {
        int a, b;
        cin >> a >> b;
        if (cmd[0] == 'Q') {
            cout << query_path(a, b) << '\n';
        } else {
            seg.update(pos[edge_node[a]], b);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
} 