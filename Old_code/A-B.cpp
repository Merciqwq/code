#include <bits/stdc++.h>
using namespace std;

inline string sub(string s1,string s2){
    string ans = "";
    int n = s1.length();
    int flag = 0;
    for (int i = n - 1; i >= 0;i--){
        int dig1 = s1[i] - '0';
        int dig2 = s2[i] - '0';
        int diff = dig1 - dig2 - flag;
        if(diff<0){
            flag = 1;
            diff += 10;
        }
        else
            flag = 0;
        ans += (char)(diff + '0');
    }
    reverse(ans.begin(), ans.end());
    size_t last = ans.find_last_not_of('0');
    ans = ans.substr(0, last + 1);
    return ans;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string A, B;
    cin >> A >> B;
    string s1 = A.substr(A.find('.') + 1);
    string s2 = B.substr(B.find('.') + 1);
    int len1 = s1.length();
    int len2 = s2.length();
    if(len1<len2)
        s1.append(len2 - len1, '0');
    else if(len1>len2)
        s2.append(len1 - len2, '0');
    if(s1==s2)
        cout << "0" << endl;
    else if(s1 < s2) cout << "-0."<<sub(s2,s1);
    else if(s1>s2)
        cout << "0." << sub(s1, s2);
    return 0;
}