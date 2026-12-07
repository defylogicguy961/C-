/*************************
  Author: Defy logic guy
  22:23:10 - 30/11/2026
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
#define NAME "1191"

const int LG = 19;
void solve()
{
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];
    for (int i = 0; i < n; i++)
        a.pb(a[i]);
    int l = 0, sum = 0;
    vector<vector<int>> up(2 * n + 1, vector<int>(LG));
    for (int i = 0; i < 2 * n; i++)
    {
        while (sum + a[i] > k)
            up[l][0] = i, sum -= a[l++];
        sum += a[i];
    }
    while (l < 2 * n)
        up[l++][0] = 2 * n;
    up[2 * n][0] = 2 * n;
    for (int j = 1; j < LG; j++)
        for (int i = 0; i <= 2 * n; i++)
            up[i][j] = up[up[i][j - 1]][j - 1];
    int ans = n;
    for (int i = 0; i < n; i++)
    {
        int cnt = 0, u = i;
        for (int j = LG - 1; j >= 0; j--)
            if (up[u][j] < i + n)
            {
                u = up[u][j];
                cnt += (1ll << j);
            }
        ans = min(ans, cnt + 1);
    }
    cout << ans;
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
