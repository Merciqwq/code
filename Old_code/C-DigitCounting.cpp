#include <bits/stdc++.h>
using namespace std;

int cnt[100];

int main(){
    int T;
    cin >> T;
    while(T--){
        memset(cnt, 0, 100);
        long long n;
        cin >> n;
        for (int i = 1; i <= n;i++){
            int now = i;
            while(now>0){
                cnt[now % 10]++;
                now /= 10;
            }
        }
        for (int i = 0; i <= 8;i++)cout << cnt[i]<<" ";
        cout <<cnt[9]<< endl;
    }
    return 0;
}