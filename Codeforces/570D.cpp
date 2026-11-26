/*************************
  Author: Defy logic guy
  22:41:31 - 24/11/2026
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
#define NAME "570D"

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 2; i <= n; i++)
    {
        int x;
        cin >> x;
        adj[x].pb(i);
    }
    vector<vector<int>> h(n + 1);
    vector<int> tin(n + 1), tout(n + 1), pos(n + 1);
    int t = 1;
    auto dfs = [&](auto &&dfs, int u, int hh) -> void
    {
        tin[u] = t;
        h[hh].pb(t);
        pos[t++] = u;
        for (int v : adj[u])
            dfs(dfs, v, hh + 1);
        tout[u] = t;
    };
    dfs(dfs, 1, 1);
    string s;
    cin >> s;
    vector<vector<int>> pf(n + 1);
    for (int i = 1; i <= n; i++)
    {
        if (h[i].empty())
            continue;
        pf[i].resize(h[i].size() + 1);
        pf[i][0] = 0;
        for (int j = 0; j < h[i].size(); j++)
            pf[i][j + 1] = (pf[i][j] ^ (1ll << (s[pos[h[i][j]] - 1] - 'a')));
    }
    while (m--)
    {
        int a, b;
        cin >> a >> b;
        if (h[b].empty())
        {
            cout << "Yes\n";
            continue;
        }
        auto it1 = lower_bound(all(h[b]), tin[a]);
        auto it2 = lower_bound(all(h[b]), tout[a]);
        int mask = (pf[b][it2 - h[b].begin()] ^ pf[b][it1 - h[b].begin()]);
        cout << (__builtin_popcountll(mask) > 1 ? "No\n" : "Yes\n");
    }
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
