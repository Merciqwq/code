#include <bits/stdc++.h>
using namespace std;

#define maxn 100005

long long ans[maxn];

void inti(){
    for (int i = 1; i <= maxn;i++){
        int p = i;
        int q = i;
        while(q>0){
            p += q % 10;
            q /= 10;
        }
        if(p<maxn&&ans[p]==0)
            ans[p] = i;
    }
}

int main(){
    inti();
    int T, N;
    cin >> T;
    while(T--){
        cin >> N;
        cout << ans[N] << endl;
    }
    return 0;
}