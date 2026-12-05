#include<bits/stdc++.h>
using namespace std;

int main(){
    int m,n,ar,ac,br,bc;
    cin >> n >> m;
    vector<vector<char>> grid(n , vector<char> (m)); // you cant use '' to initalize
    for(int i=0;i<n;i++){
        for(int j = 0; j < m ; j++){
            char b;
            cin >> b;
            grid[i][j] = b;
            if(b == 'A'){
                ar = i;
                ac = j;
            }
            if(b == 'B'){
                br = i;
                bc = j;
            }
        }
    }
    vector<char> move{'U','R','D','L'};
    vector<int> dirR{-1,0,1,0};
    vector<int> dirC{0,1,0,-1};
    queue<pair<int,int>> q;
    q.push({ar,ac});
    vector<vector<pair<int,string>>> moves(n , vector<pair<int,string>> (m,{-1,""}));
    moves[ar][ac].first = 0;
    while(!(q.empty())){
        int newR,newC;
        pair<int,int> s;
        s = q.front();
        q.pop();
        for(int i=0;i<4;i++){
            newR = s.first;
            newC  = s.second;
            newR += dirR[i];
            newC += dirC[i];
            if(newR <0 || newR >= n || newC < 0 || newC >= m){continue;}
            if(grid[newR][newC] == '#'){continue;}
            if(moves[newR][newC].first != -1) continue;
            moves[newR][newC].first = moves[s.first][s.second].first + 1;
            moves[newR][newC].second.push_back(move[i]);
            q.push({newR,newC});
      
        }
    }
    if(moves[br][bc].first == -1){
        cout << "NO";
        return 0;
    }
    cout << "YES\n";
    cout << moves[br][bc].first << "\n";
int dist = moves[br][bc].first;
    int curR = br, curC = bc;
    stack<char> path;

    while (dist > 0) {
        for (int i = 0; i < 4; i++) {
            int prevR = curR - dirR[i];
            int prevC = curC - dirC[i];
            if (prevR < 0 || prevR >= n || prevC < 0 || prevC >= m) continue;

            if (moves[prevR][prevC].first == dist - 1) {
                path.push(move[i]);
                curR = prevR;
                curC = prevC;
                dist--;
                break;
            }
        }
    }

    while (!path.empty()) {
        cout << path.top();
        path.pop();
    }
    cout << "\n";
    


    return 0;
}