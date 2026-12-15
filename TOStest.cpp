#include <bits/stdc++.h>
using namespace std;

class TOS{
    public: 
        string name;
        int id;
        unordered_set<TOS*> lockedDesc;
        TOS* par;

        TOS(string s){
            this->name=s;
            id = -1;
            par = NULL;
        }
};

unordered_map< string, TOS*> mp;


void build(TOS* root, vector<string> arr, int m, int n){
    queue<TOS*> q;
    q.push(root);
    int j = 1;

    while(!q.empty() && j < n){
        TOS* curr = q.front();
        q.pop();
        for(int i = 0; i < m && j < n; i++){
            TOS* ch = new TOS(arr[j]);
            mp[arr[j]] = ch;
            ch->par = curr;
            q.push(ch);
            j++;
        }
    }
}

bool isAnclocked(TOS* node){
    while(node){
        if(node->id != -1) return true;

        node = node->par;
    }

    return false;
}

bool lock(TOS* node, int idx){
    if(node->id != -1) return false;

    if(!node->lockedDesc.empty()) return false;

    if(isAnclocked(node->par)) return false;

    node->id = idx;

    for(TOS* p = node->par; p; p = p->par){
        p->lockedDesc.insert(node);
    }

    return true;
}

bool unlock(TOS* node, int idx){
    if(node->id != idx) return false;

    node->id = -1;

    for(TOS* p = node->par; p; p = p->par){
        p->lockedDesc.erase(node);
    }

    return true;
}

bool upgrade(TOS* node, int idx){
    if(node->id != -1) return false;

    if(node->lockedDesc.empty()) return false;

    if(isAnclocked(node->par)) return false;

    vector<TOS*> locked;
    
    for(TOS* x : node->lockedDesc){
        if(x->id != idx) return false;

        locked.push_back(x);
    }

    for(TOS* x : locked){
        x->id = -1;
        for(TOS* p = x->par;p;p = p->par){
            p->lockedDesc.erase(x);
        }
    }

    node->id = idx;
    for(TOS* p = node->par; p; p = p->par){
        p->lockedDesc.insert(node);
    }

    return true;
}

bool process(int op, string s, int idx){
    auto it = mp.find(s);

    if(it == mp.end()) return false;

    TOS* node = it->second;

    if(op == 1) return lock(node, idx);
    if(op == 2) return unlock(node, idx);
    if(op == 3) return upgrade(node, idx);

    return false;
}

int main(){
    int m, n;
    cin>>m>>n;

    vector<string> arr(n);

    for(int i=0;i<n;i++){
        cin>>arr[i];
    }

    TOS* root = new TOS(arr[0]);
    mp[arr[0]] = root;

    build(root, arr, m, n);
    int q;
    cin>>q;
    while(q--){
        int op, idx;
        string name;
        cin>>op>>name>>idx;

        cout<< (process(op, name, idx) ? "True" : "False") << '\n';        
    }

    return 0;
}


/*
2 7
World
Asia
Africa
India
China
Egypt
Kenya
10
1 India 1
1 China 1
3 Asia 1
2 Asia 1
1 Asia 1
1 India 2
3 World 2
2 World 2
1 Africa 3
3 World 3
*/

/*True
True
True
True
True
False
False
False
True
False*/