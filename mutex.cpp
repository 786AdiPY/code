//mutex
#include <bits/stdc++.h>

using namespace std;

class TOS{
    public:
        string name;
        int id;
        unordered_set<TOS*> lockedDesc;
        TOS* par;
        mutex nodeLock;

        TOS(string s){
            this->name = s;
            id = -1;
            par = NULL;
        }
};

//class to lock all the nodes in the path

class PathLockGuard{
    vector<TOS*> path;
    public:

        PathLockGuard(vector<TOS*> p){
            path = p;
            for(TOS* x : path){
                x->nodeLock.lock();
            }
        }

        ~PathLockGuard(){
            reverse(path.begin(), path.end());
            for(TOS* x : path){
                x->nodeLock.unlock();
            }
        }
};
//shared resources
unordered_map<string ,TOS*> mp;

void build(TOS* root, vector<string> arr, int m, int n ){
    queue<TOS*> q;
    q.push(root);
    int j = 1;
    while(!q.empty() && j < n){
        TOS* curr = q.front();
        q.pop();
        for(int i = 0; i<m && j < n; i++){
            TOS* ch = new TOS(arr[j]);
            mp[arr[j]] = ch;
            ch->par = curr;
            q.push(ch);
            j++;
        }
    }
}

bool isAncLocked(TOS* node){
    while(node){
        if(node->id != -1) return true;
        node = node -> par;
    }

    return false;
}

vector<TOS*> getpath(TOS* node){
    vector<TOS*> path;
    while(node){
        path.push_back(node);
        node = node->par;
    }

    reverse(path.begin(), path.end());
    return path;
}

bool lock(TOS* node, int idx){

    PathLockGuard(getpath(node));
    if(node->id != -1) return false;
    if(!node->lockedDesc.empty()) return false;
    if(isAncLocked(node->par)) return false;

    node->id = idx;

    for(TOS* p = node->par; p; p = p->par){
        p->lockedDesc.insert(node);
    }

    return true;
}

bool unlock(TOS* node, int idx){

    PathLockGuard(getpath(node));
    if(node->id != idx) return false;

    node->id = -1;
    for(TOS* p = node->par; p; p=p->par){
        p->lockedDesc.erase(node);
    }

    return true;
}

bool upgrade(TOS* node, int idx){
    PathLockGuard(getpath(node));
    if(node->id != -1) return false;
    if(node->lockedDesc.empty()) return false;
    if(isAncLocked(node->par)) return false;

    vector<TOS*> locked;
    for(TOS* x : node->lockedDesc){
        if(x->id != idx) return false;

        locked.push_back(x);
    }

    for(TOS* x : locked){

        x->id = -1;
        
        for(TOS* p=x->par;p;p=p->par){
            p->lockedDesc.erase(x);
        }
    }

    node->id = idx;

    for(TOS* p = node->par; p; p=p->par){
        p->lockedDesc.insert(node);
    }

    return true;
}

bool process(int op, string name, int idx){
    auto it = mp.find(name);
    
    if(it == mp.end()) return false;

    TOS* node = it->second;

    if(op == 1) return lock(node, idx);

    if(op == 2) return unlock(node, idx);

    if(op == 3) return upgrade(node, idx);

    return false;
}

struct Query{
    int op;
    string name;
    int idx;
};

int main() {
    int n, m, q;
    cin >> n >> m >> q;

    vector<string> arr(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    TOS* root = new TOS(arr[0]);
    mp[arr[0]] = root;

    build(root, arr, m, n);

    while (q--) {
        int op, idx;
        string name;

        cin >> op >> name >> idx;

        cout << (process(op, name, idx) ? "true" : "false") << '\n';
    }

    return 0;
}


