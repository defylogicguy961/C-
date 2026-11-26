/*************************
  Author: Defy logic guy
  18:43:03 - 13/11/2026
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
#define NAME "FKAND"

void solve()
{
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];
    vector<int> pf(n + 1, 0);
    partial_sum(all(a), pf.begin() + 1);
    auto can = [&](int m)
    {
        vector<vector<int>> dp(n + 1, vector<int>(k + 1, 0));
        dp[0][0] = true;
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= min(k, i); j++)
                for (int l = j - 1; l < i; l++)
                    if (dp[l][j - 1] && ((pf[i] - pf[l]) & m) == m)
                    {
                        dp[i][j] = true;
                        break;
                    }
        return dp[n][k];
    };
    int ans = 0;
    for (int b = 60; b >= 0; b--)
        if (can((ans | (1ll << b))))
            ans |= (1ll << b);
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
