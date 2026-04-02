#include <iostream>
using namespace std;

long long f(long long n){
    if(n==0)return 1;
    if(n==1)return 1;
    return n*f(n-1);
}

int main(){
    long long k;
    scanf("%lld",&k);
    if(k<0){
        printf("非法数据");
        return 0;
    }
    printf("%lld",f(k));
    return 0;
}