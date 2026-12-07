/*************************
  Author: Defy logic guy
  19:40:17 - 01/12/2026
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
#define NAME "VR_DIJKSTRA_POWERPLANT"

void solve()
{
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v), adj[v].pb(u);
    }
    vector<int> d(n + 1, -1);
    heap<pair<int, int>> pq;
    while (k--)
    {
        int p, r;
        cin >> p >> r;
        if (d[p] < r)
        {
            d[p] = r;
            pq.push({r, p});
        }
    }
    while (pq.size())
    {
        auto [r, p] = pq.top();
        pq.pop();
        if (!r or d[p] != r)
            continue;
        for (int u : adj[p])
            if (d[u] < r - 1)
            {
                d[u] = r - 1;
                pq.push({r - 1, u});
            }
    }
    for (int i = 1; i <= n; i++)
        cout << (d[i] != -1);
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
