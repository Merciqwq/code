#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    for (int i = 1; i <= n;i++){
        string oy;
        cin >> oy;
        double now = 0;
        double ans = 0;
        for (int j = 0; j < oy.length();)
        {
            if(oy[j]=='C')
                now = 12.01;
            else if(oy[j]=='N')
                now = 14.01;
            else if(oy[j]=='O')
                now = 16.0;
            else if(oy[j]=='H')
                now = 1.008;
            j++;

            int cnt = 0;
            bool num = false;
            while(j<oy.length()&&isdigit(oy[j])){
                cnt = cnt * 10 + (oy[j] - 48);
                j++;
                num = true;
            }
            if(!num)
                cnt = 1;
            ans += now * cnt;
        }
        printf("%.3f\n", ans);
    }
    return 0;
}