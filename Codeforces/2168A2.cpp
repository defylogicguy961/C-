/*************************
  Author: Defy logic guy
  21:15:20 - 16/11/2026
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
#define NAME "2168A2"

void solve()
{
    string s;
    cin >> s;
    if (s[0] == 'f')
    {
        int n;
        cin >> n;
        string ans = "";
        for (int i = 0, x; i < n; i++)
        {
            cin >> x;
            vector<int> v;
            while (x)
            {
                v.pb(x % 26);
                x /= 26;
            }
            for (int i = 0; i < 7; i++)
                v.pb(0);
            cerr << v << '\n';
            for (int i = 6; i >= 0; i--)
                ans += char(v[i] + 'a');
        }
        cout << ans << '\n';
    }
    else
    {
        string t;
        cin >> t;
        vector<int> ans;
        int cur = 0;
        for (int i = 0; i < t.size(); i++)
            if (i % 7 == 6)
            {
                cur = cur * 26 + (t[i] - 'a');
                ans.pb(cur);
                cur = 0;
            }
            else
                cur = cur * 26 + (t[i] - 'a');
        cout << ans.size() << '\n';
        for (int i : ans)
            cout << i << ' ';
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
