#include <bits/stdc++.h>
using namespace std;

int main(){
    string keys = "`1234567890-=QWERTYUIOP[]\\ASDFGHJKL;'ZXCVBNM,./";
    char str;
    while ((str = getchar()) != EOF)
    {
        size_t pos = keys.find(str);
        if(pos!=string::npos){
            cout << keys[pos - 1];
        }else
            cout << str;
    }
    return 0;
}