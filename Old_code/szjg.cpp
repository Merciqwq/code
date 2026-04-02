#include <bits/stdc++.h>
using namespace std;

struct Date{
    int year;
    int month;
    int day;
}

int
main()
{
    int n, f[10000],ans;
    ans = -999999999;
    for (int i = 1; i <= n; i++)
    {
        cin >> f[i];
    }
    for (int i = 1; i <= n;i++){
        if(ans<f[i])
            ans = f[i];
    }
    return 0;
}