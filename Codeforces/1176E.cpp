/*************************
  Author: Defy logic guy
  13:42:57 - 01/12/2026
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
        os << (it == c.begin() ? "" : " ") << *it;
    return os << "";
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
#define NAME "1176E"

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v), adj[v].pb(u);
    }
    vector<int> c(n + 1, -1), a, b;
    for (int i = 1; i <= n; i++)
    {
        if (c[i] != -1)
            continue;
        queue<int> q;
        q.push(i);
        c[i] = 0;
        while (q.size())
        {
            int u = q.front();
            q.pop();
            for (int v : adj[u])
                if (c[v] == -1)
                {
                    c[v] = c[u] ^ 1;
                    q.push(v);
                }
        }
    }
    for (int i = 1; i <= n; i++)
        if (c[i] == 0)
            a.pb(i);
        else
            b.pb(i);
    if (a.size() <= b.size())
        cout << a.size() << '\n'
             << a << '\n';
    else
        cout << b.size() << '\n'
             << b << '\n';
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
    cin >> tt;

    while (tt--)
        solve();

    return 0;
}
