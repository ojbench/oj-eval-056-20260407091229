#include <bits/stdc++.h>
using namespace std;

// Maintain disjoint intervals. A l r: remove all overlapping [l,r], insert [l,r], output removed count. B: output count.
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if(!(cin >> n)) return 0;
    map<int,int> seg; // start -> end
    for(int i=0;i<n;i++){
        char op; cin >> op;
        if(op=='A'){
            int l,r; cin >> l >> r;
            int removed = 0;
            if(!seg.empty()){
                auto it = seg.upper_bound(r); // first start > r
                if(it != seg.begin()){
                    --it; // now start <= r
                    vector<int> to_erase;
                    while(true){
                        int L = it->first;
                        int R = it->second;
                        if(R < l) break; // no more overlaps on the left
                        to_erase.push_back(L);
                        if(it == seg.begin()) break;
                        --it;
                    }
                    for(int s: to_erase){
                        seg.erase(s);
                        ++removed;
                    }
                }
            }
            seg[l] = r;
            cout << removed << '\n';
        }else if(op=='B'){
            cout << seg.size() << '\n';
        }
    }
    return 0;
}
