/*************************
  Author: Defy logic guy
  19:29:32 - 13/11/2026
*************************/
#include <bits/stdc++.h>
using namespace std;
ostream &operator<<(ostream &os, const string &s)
{
    os.write(s.data(), s.size());
    return os;
}
template <typename A, typename B>
ostream &operator<<(ostream &os, const pair<A, B> &p) { return os << "(" << p.first << ", " << p.second << ")"; }
template <typename T>
auto operator<<(ostream &os, const T &c) -> typename enable_if<!is_same<T, string>::value, decltype(c.begin(), c.end(), os)>::type
{
    for (auto it = c.begin(); it != c.end(); it++)
        os << (it == c.begin() ? "{" : ", ") << *it;
    return os << "}";
}
#define dbg(x) cerr << #x << " = " << (x) << '\n';
#define int long long
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
#define maxall(x) *max_element(all(x))
#define minall(x) *min_element(all(x))
#define heap priority_queue
#define pb emplace_back
#define MOD 1000000007
#define NAME "TREEUVK"

struct edge
{
    int u, v, w;
    edge(int u = 0, int v = 0, int w = 0) : u(u), v(v), w(w) {}
};

struct queries
{
    int u, v, k, i;
    queries(int u = 0, int v = 0, int k = 0, int i = 0) : u(u), v(v), k(k), i(i) {}
};

struct BIT
{
    int n;
    vector<int> a;
    BIT(int n) : n(n), a(n + 2, 0) {}
    void upd(int idx, int x)
    {
        while (idx <= n)
        {
            a[idx] ^= x;
            idx += idx & -idx;
        }
    }
    int get(int idx)
    {
        int ans = 0;
        while (idx)
        {
            ans ^= a[idx];
            idx -= idx & -idx;
        }
        return ans;
    }
};

void solve()
{
    int n, q;
    cin >> n >> q;
    vector<vector<pair<int, int>>> adj(n + 1);
    vector<edge> e;
    for (int i = 1; i < n; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].pb(v, w);
        adj[v].pb(u, w);
        e.pb(u, v, w);
    }
    vector<queries> qry(q);
    for (int i = 0; i < q; i++)
    {
        cin >> qry[i].u >> qry[i].v >> qry[i].k;
        qry[i].i = i;
    }
    sort(all(e), [&](const edge &a, const edge &b)
         { return a.w < b.w; });
    sort(all(qry), [&](const queries &a, const queries &b)
         { return a.k < b.k; });
    vector<int> tin(n + 1), tout(n + 1), par(n + 1), sz(n + 1, 1);
    vector<int> o;
    stack<int> st;
    st.push(1);
    par[1] = -1;
    while (st.size())
    {
        int u = st.top();
        st.pop();
        tin[u] = o.size() + 1;
        o.pb(u);
        for (auto [v, w] : adj[u])
        {
            if (v == par[u])
                continue;
            par[v] = u;
            st.push(v);
        }
    }
    for (int i = n - 1; i >= 0; i--)
    {
        int u = o[i];
        if (par[u] != -1)
            sz[par[u]] += sz[u];
    }
    for (int i = 1; i <= n; i++)
        tout[i] = tin[i] + sz[i] - 1;
    BIT bit(n);
    vector<int> ans(q);
    int j = 0;
    for (auto [u, v, k, idx] : qry)
    {
        while (j < n - 1 and e[j].w <= k)
        {
            int x = e[j].u, y = e[j].v, w = e[j].w;
            if (par[x] == y)
                swap(x, y);
            bit.upd(tin[y], w);
            bit.upd(tout[y] + 1, w);
            j++;
        }
        ans[idx] = (bit.get(tin[u]) ^ bit.get(tin[v]));
    }
    for (int i : ans)
        cout << i << '\n';
}

signed main()
{
    if (fopen(NAME ".INP", "r"))
    {
        freopen(NAME ".INP", "r", stdin);
        freopen(NAME ".OUT", "w", stdout);
    }

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt = 1;
    // cin >> tt;

    while (tt--)
        solve();

    return 0;
}
