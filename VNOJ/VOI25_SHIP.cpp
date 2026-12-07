/*************************
  Author: Defy logic guy
  13:43:22 - 30/11/2026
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
#define NAME "SHIP"

const int LG = 20;
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    vector<vector<int>> adj(n + 1);
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v), adj[v].pb(u);
    }
    vector<int> dp(n + 1, LLONG_MIN), h(n + 1, 0);
    dp[1] = 0;
    vector<vector<pair<int, int>>> up(n + 1, vector<pair<int, int>>(LG, {0, 0}));
    auto dfs = [&](auto &&dfs, int u) -> void
    {
        for (int v : adj[u])
            if (!h[v])
            {
                h[v] = h[u] + 1;
                up[v][0] = {u, max(a[u], a[v])};
                dfs(dfs, v);
            }
    };
    h[1] = 1;
    dfs(dfs, 1);
    for (int j = 1; j < LG; j++)
        for (int i = 1; i <= n; i++)
            up[i][j].first = up[up[i][j - 1].first][j - 1].first,
            up[i][j].second = max(up[up[i][j - 1].first][j - 1].second, up[i][j - 1].second);
    auto f = [&](int u, int v) -> int
    {
        if (h[u] > h[v])
            swap(u, v);
        int k = h[v] - h[u], mx = 0;
        for (int i = LG - 1; i >= 0; i--)
            if (k >> i & 1)
                mx = max(mx, up[v][i].second), v = up[v][i].first;
        if (u == v)
            return mx;
        for (int i = LG - 1; i >= 0; i--)
            if (up[u][i].first != up[v][i].first)
                mx = max({mx, up[u][i].second, up[v][i].second}),
                u = up[u][i].first, v = up[v][i].first;
        return max({mx, up[u][0].second, up[v][0].second});
    };
    int q;
    cin >> q;
    while (q--)
    {
        int u, v;
        cin >> u >> v;
        dp[v] = max(dp[v], dp[u] + f(u, v));
    }
    cout << *max_element(1 + all(dp));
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
