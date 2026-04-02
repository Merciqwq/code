#include <bits/stdc++.h>
using namespace std;

struct Node{
    int state;
    vector<int> path;
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, M;
    cin>>N>>M;
    vector<vector<int>> toy(M+1, vector<int>(N));
    for(int i=1;i<=M;i++){
        for(int j=0;j<N;j++){
            cin>>toy[i][j];
        }
    }
    vector<bool> visited(1 << N, false);
    visited[0] = true;
    int taget = (1<<N)-1;
    queue<Node> q;
    q.push({0, {}});
    while(!q.empty()){
        Node curr=q.front();
        q.pop();
        for (int i = 1; i <= M;i++){
            int next_state=curr.state;
            for(int j=0;j<N;j++){
                if(toy[i][j]==1){
                    next_state|=(1<<j);
                }else if(toy[i][j]==-1){
                    next_state&=~(1<<j);
                }
            }
            if(next_state==taget){
                vector<int> res = curr.path;
                res.push_back(i);
                for (int k = 0; k < (int)res.size(); k++) {
                    cout << res[k] << (k == (int)res.size() - 1 ? "" : " ");
                }
                cout << endl;
                return 0;
            }
            if(!visited[next_state]){
                visited[next_state]=true;
                vector<int> next_path=curr.path;
                next_path.push_back(i);
                q.push({next_state, next_path});
            }
        }
    }
    return 0;
}