#include <bits/stdc++.h>
using namespace std;

vector<pair<int,int>> directions={{1,0},{-1,0},{0,1},{0,-1}};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, M;
    cin >> N >> M;
    vector<string> map(N);
    vector<vector<bool>> visited(N, vector<bool>(M,false));
    for(int i=0;i<N;i++){
        cin >> map[i];
    }
    int ans = 0;
    int treasure = 0;
    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            if(map[i][j]!='0'&&!visited[i][j]){
                ans++;
                queue<pair<int,int>> q;
                q.push({i,j});
                visited[i][j]=true;
                bool has_treasure = false;
                while(!q.empty()){
                    auto [x,y] = q.front();
                    q.pop();
                    if(map[x][y]>='2')has_treasure=true;
                    for(auto [dx,dy]:directions){
                        int nx=x+dx, ny=y+dy;
                        if(nx>=0&&nx<N&&ny>=0&&ny<M&&!visited[nx][ny]&&map[nx][ny]!='0'){
                            visited[nx][ny]=true;
                            q.push({nx,ny});
                        }
                    }
                }
                if(has_treasure)treasure++;
            }
        }
    }
    cout << ans << " " << treasure;
    return 0;
}