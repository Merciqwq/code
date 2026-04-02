#include <bits/stdc++.h>
using namespace std;

vector<int>f;
vector<int>u;
vector<int>t; 

int main(){
    int n,m;
    cin>>n>>m;
    for(int i=0;i<n;i++){
        int p;
        cin>>p;
        f.push_back(p);
    }
    for(int i=0;i<m;i++){
        u.clear();
        t.clear();
        int k;
        cin>>k;
        if(k==1){
            int l1;
            cin>>l1;
            for(int j=0;j<l1;j++){
                int a;
                cin>>a;
                u.push_back(a);
            }
            int l2;
            cin >> l2;
            for (int j = 0; j < l2; j++){
                int a;
                cin>>a;
                t.push_back(a);
            }
            int found = -1;
            for(int i= 0;i+l1<=f.size();i++){
                bool macth = true;
                for (int j = 0; j < l1;j++){
                    if(f[i+j]!=u[j]){
                        macth = false;
                        break;
                    }
                                }
                if(macth==true){
                    found = i;
                    break;
                }
            }
            if(found != -1){
                f.erase(f.begin() + found, f.begin()+found + l1);
                f.insert(f.begin() + found, t.begin(), t.end());
            }
        }else if(k==2){
            vector<int> temp;
            for (int i = 0; i < f.size();i++){
                temp.push_back(f[i]); 
                if (i + 1 < f.size() && (f[i] + f[i + 1]) % 2 == 0){
                    temp.push_back((f[i] + f[i + 1]) / 2);
                }
            }
            f = std::move(temp);

        }else if(k==3){
            int l, r;
            cin >> l >> r;
            l--;
            r--;
            reverse(f.begin() + l, f.begin() + r+1);
        }
    }
    for (int i = 0; i < f.size()-1;i++)cout << f[i] << " ";
    cout << f.back();
    return 0;
}