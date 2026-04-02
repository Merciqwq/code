#include <bits/stdc++.h>
using namespace std;

int main(){
    int n,cnt=1;
    int n1[2000], n2[2000];
    int s[2000], g[2000];
    while (cin >> n && n != 0)
    {
        memset(n1, 0, sizeof(n1));
        for (int i = 1; i <= n;i++){
            cin >> s[i];
            n1[s[i]]++;
        }
        cout << "Game " << cnt << ":" <<endl;
        cnt++;
        while(true){
            memset(n2, 0, sizeof(n2));
            int strong = 0;
            int flag = 0;
            int total = 0;
            if (n == 0)
                return 0;
            for (int i = 1; i <= n;i++){
                cin >> g[i];
                n2[g[i]]++;
                if (g[i] != 0)flag = 1;
            }
            if(flag==0)break;
            for (int i = 1; i <= n;i++){
                if(s[i]==g[i])strong++;
            }
            for (int i = 1; i <= 9;i++){
                total += min(n1[i], n2[i]);
            }
            cout << "    " << "(" << strong << "," << total - strong << ")" << endl;
        }
    }
    return 0;
}