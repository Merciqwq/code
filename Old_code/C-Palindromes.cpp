#include <bits/stdc++.h>
using namespace std;

char rev[128] = {0};

void init_map() {
    rev['A'] = 'A'; rev['E'] = '3'; rev['H'] = 'H'; rev['I'] = 'I';
    rev['J'] = 'L'; rev['L'] = 'J'; rev['M'] = 'M'; rev['O'] = 'O';
    rev['S'] = '2'; rev['T'] = 'T'; rev['U'] = 'U'; rev['V'] = 'V';
    rev['W'] = 'W'; rev['X'] = 'X'; rev['Y'] = 'Y'; rev['Z'] = '5';
    rev['1'] = '1'; rev['2'] = 'S'; rev['3'] = 'E'; rev['5'] = 'Z';
    rev['8'] = '8';
}

int main(){
    init_map();
    string str;
    while(cin>>str){
        int mark = 0;
        int is_mirrored = 1;
        int is_pal = 1;
        for (int i = 0; i < (str.length() + 1)/ 2; i++)
        {
            char l = str[i];
            char r = str[str.length() - i - 1];

            if(l!=r)
                is_pal = 0;
            if(rev[l]!=r)
                is_mirrored = 0;
        }
        if(is_pal==1&&is_mirrored==1)
            cout << str << " " << "--" << " " << "is a mirrored palindrome.";
        else if(is_pal==0&&is_mirrored==1)cout << str << " " << "--" << " " << "is a mirrored string.";
        else if(is_pal==1&&is_mirrored==0)cout << str << " " << "--" << " " << "is a regular palindrome.";
        else cout << str << " " << "--" << " " << "is not a palindrome.";
        cout << endl;
        cout << endl;
    }
    return 0;
}