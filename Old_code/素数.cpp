#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin>>n;
    for(int j=1;j<=n;j++){
        long long p;
        int u=0;
        scanf("%lld",&p)
        if(p==2){
            printf("Yes\n");
            continue;
        }
        if(p<2||p%2==0){
            printf("No\n");
            continue;
        }
        for(long long i=2;i*i<=p;i+=2){
            if(p%i==0){
                u=1;
                printf("No\n");
                break;
            }
        }
        if(u==0)printf("Yes\n");
    }
    return 0;
}