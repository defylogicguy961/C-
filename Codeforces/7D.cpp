/*************************
  Author: Defy logic guy
  21:06:05 - 17/11/2026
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
#define NAME "7D"

const int b = 311;
void solve()
{
    string s;
    cin >> s;
    int n = s.size();
    vector<int> pf(n + 1, 0), sf(n + 1, 0), pw(n + 1, 1);
    string t = s;
    reverse(all(t));
    for (int i = 1; i <= n; i++)
    {
        pf[i] = (pf[i - 1] * b + s[i - 1]) % MOD;
        sf[i] = (sf[i - 1] * b + t[i - 1]) % MOD;
        pw[i] = pw[i - 1] * b % MOD;
    }
    vector<int> dp(n + 1, 0);
    int ans = 0;
    for (int i = 1; i <= n; i++)
    {
        int h1 = pf[i];
        int h2 = (sf[n] - sf[n - i] * pw[i] % MOD + MOD) % MOD;
        if (h1 == h2)
            dp[i] = dp[i / 2] + 1;
        ans += dp[i];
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
