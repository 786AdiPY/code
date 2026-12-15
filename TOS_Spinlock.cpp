//TOS Mutex Implementation

#include <bits/stdc++.h>

using namespace std;

//SpinMutex Class to lock each node

class SpinLock{
    atomic_flag busy = ATOMIC_FLAG_INIT;

    public:

        void acquire(){
            while(busy.test_and_set(memory_order_acquire)){//returns the "prev state" of the busy flag and returns it + changes the busy flag to true
                this_thread::yield();//allows the cpu scheduler to handle other threads while a thread is waiting
            }
        }

        void release(){
            busy.clear(memory_order_release);
        }
};


class TOS{
    public:
        string name;
        int id;
        unordered_set<TOS*> lockedDesc;
        SpinLock nodeLock;
        TOS* par;

        TOS(string s){
            this->name = s;
            id = -1;
            par = NULL;
        }
};
//function to get the path from the target node
vector<TOS*> getpath(TOS* node){
    vector<TOS*> path;
    while(node){
        path.push_back(node);
        node = node->par;
    }

    reverse(path.begin(), path.end());
    return path;
}

//Class to lock the path

class PathLockGuard{
    vector<TOS*> path;
 public:   
    PathLockGuard(vector<TOS*> p){
        path = p;
        for(TOS* x : path){
            x->nodeLock.acquire();
        }
    }

    ~PathLockGuard(){
        reverse(path.begin(), path.end()); // unlocking the nodes that were locked first

        for(TOS* x : path){
            x->nodeLock.release();
        }
    }
};

//building tree
unordered_map<string, TOS*> mp;
void build(TOS* root, vector<string> &arr, int m, int n){
    queue<TOS*> q;
    q.push(root);
    int j = 1;
    while(!q.empty() && j < n){
        TOS* curr = q.front(); q.pop();

        for(int i = 0; i < m && j < n; i++){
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

        node = node->par;
    }

    return false;
}

//Lock

bool Lock(TOS* node, int idx){
    //locking the function, consturctor runs initially and destructor runs when the function is over
    PathLockGuard guard(getpath(node));

    if(node->id != -1) return false;
    if(!node->lockedDesc.empty()) return false;
    if(isAncLocked(node->par)) return false;

    node->id = idx;

    for(TOS* p = node->par; p; p = p->par){
        p->lockedDesc.insert(node);
    }

    return true;

}

//unlock

bool Unlock(TOS* node, int idx){
    PathLockGuard guard(getpath(node));

    if(node->id != idx) return false;

    node->id = -1;

    for(TOS* p = node->par; p; p = p->par){
        p->lockedDesc.erase(node);
    }

    return true;
}

//Upgrade

bool Upgrade(TOS* node, int idx){

    PathLockGuard guard(getpath(node));

    if(node->id != -1) return false;
    if(node->lockedDesc.empty()) return false;
    if(isAncLocked(node->par)) return false;

    //storing all the locked nodes which has same idx
    vector<TOS*> locked;
    for(TOS* x : node->lockedDesc){
        if(x->id != idx) return false;

        locked.push_back(x);
    }
    //unlocking the locked descendants
    for(TOS* x : locked){
        x->id = -1;

        for(TOS* p = x->par; p; p = p->par){
            p->lockedDesc.erase(x);
        }
    }

    //lock the target node
    node->id = idx;
    for(TOS* p = node->par;p; p = p->par){
        p->lockedDesc.insert(node);
    }

    return true;

}

bool process(int op, string s, int idx){

    auto it = mp.find(s);
    if(it == mp.end()){
        return false;
    }

    TOS* node = it->second;

    if(op == 1) return Lock(node, idx);
    if(op==2) return Unlock(node, idx);
    if(op == 3) return Upgrade(node, idx);

    return false;

}

struct Query{
    int op;
    string name;
    int idx;
};

int main(){
    int m, n;
    cin >> n>> m;

    vector<string> arr(n);

    for(int i =0; i < n; i++){
        cin>>arr[i];
    }

    TOS* root = new  TOS(arr[0]);

    mp[arr[0]] = root;

    build(root, arr, m , n);
    int q;
    cin>>q;
    //store the input in Query vector
    vector<Query> queries(q);
    for(int i = 0; i < q;i++){
        cin>>queries[i].op >> queries[i].name >> queries[i].idx;
    }
    vector<thread> worker;
    worker.reserve(q); //reserving space for q threads

    vector<char> result(q);
    //allow multiple threads to start executing at the same time
    for(int i = 0; i < q; i++){
        worker.emplace_back([&, i](){
            result[i] = process(queries[i].op, queries[i].name, queries[i].idx);
        });
    }

    //once the thread are done executing then we combine them to the main thread

    for(thread &t : worker){
        t.join();
    }

    for(int i = 0; i < q; i++){
        cout << (result[i] ? "TRUE" : "False") << '\n';
    }

    return 0;

}
