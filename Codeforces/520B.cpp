/*************************
  Author: Defy logic guy
  13:09:53 - 01/12/2026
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
#define NAME "520B"

const int N = 2e4 + 5;
int vis[N];
void solve()
{
    int n, m;
    cin >> n >> m;
    queue<int> q;
    q.push(n);
    vis[n] = 0;
    while (q.size())
    {
        auto u = q.front();
        cerr << u << '\n';
        q.pop();
        if (u == m)
        {
            cout << vis[m];
            return;
        }
        if (u < m and !vis[u * 2])
            vis[u * 2] = vis[u] + 1, q.push(u * 2);
        if (u >= 1 and !vis[u - 1])
            vis[u - 1] = vis[u] + 1, q.push(u - 1);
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
