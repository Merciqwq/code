#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++){
        string str;
        int ans, cnt;
        ans = 0, cnt = 0;
        cin >> str;
        for (int j = 0; j <= str.length();j++){
            if(str[j]=='O'){
                cnt++;
                ans += cnt;
            }else{
                cnt = 0;
            }
        }
        cout << ans << endl;
    }
    return 0;
}