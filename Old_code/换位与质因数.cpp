#include <bits/stdc++.h>
using namespace std;

set<int> get_factor(int num){
    set<int> factor;
    int p = num;
    for (int i = 2; i * i <= p;i++){
        if(p%i==0){
            factor.insert(i);
            while (p%i==0)
            {
                p /= i;
            }
        }
    }
    if(p>1)
        factor.insert(p);
    return factor;
}

int conut_intersection(int m,set<int> f){
    int d = m;
    int cnt = 0;
    for (const auto &p : f)
    {
        if(d%p==0){
            cnt++;
            while(d%p==0)
                d /= p;
        }
    }
    return cnt;
}

int main(){
    string s;
    cin >> s;
    int n = stoi(s);
    set<int> n_intersection=get_factor(n);
    int max = -1;
    long long min_m = -1;
    int len = s.length();
    for (int i = 0; i < len;i++){
        for (int j = i + 1; j < len;j++){
            if(s[i]==s[j])continue;
            string temp = s;
            swap(temp[i], temp[j]);
            int now = stoi(temp);
            int current_intersection = conut_intersection(now, n_intersection);
            if(current_intersection>max){
                max = current_intersection;
                min_m = now;
            }else if(current_intersection==max){
                if(min_m==-1||now<min_m){
                    min_m = now;
                }
            }
        }
    }
    cout << max << " " << min_m;
    return 0;
}