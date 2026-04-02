#include <bits/stdc++.h>
using namespace std;

int main(){
    char str;
    int p = 0;
    while ((str = getchar()) != EOF)
    {
        if(str == '"'&&p==0){
            cout << "``";
            p = 1;
        }
        else if(str == '"'&&p==1){
            cout << "''";
            p = 0;
        }else
            cout << str;
    }
    return 0;
}