/*************************
  Author: Defy logic guy
  20:04:00 - 17/11/2026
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
#define NAME "VOI17_VIRUS"

void solve()
{
    int n;
    cin >> n;
    string s;
    cin >> s;
    int m = s.size();
    vector<int> k(n);
    for (int i = 0; i < n; i++)
        cin >> k[i];
    vector<int> ans(11, 0);
    for (int d = 1; d * 2 <= m; d++)
    {
        int cnt = 0;
        for (int i = 0; i < d; i++)
            if (s[i] != s[i + d])
                cnt++;
        for (int p = 0; p + 2 * d <= m; p++)
        {
            if (cnt <= 10)
                for (int j = cnt; j <= 10; j++)
                    ans[j] = max(ans[j], d);
            if (p + 2 * d < m)
            {
                if (s[p] != s[p + d])
                    cnt--;
                if (s[p + d] != s[p + 2 * d])
                    cnt++;
            }
        }
    }
    for (int i = 0; i < n; i++)
        cout << ans[k[i]] << '\n';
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
