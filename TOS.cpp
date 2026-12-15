
#include <bits/stdc++.h>

using namespace std;

class TOS{
public:
    string name;
    int id;
    unordered_set<TOS*> lockedDesc;
    TOS* par;
    TOS(string name){
        this->name = name;
        id = -1;
        par = NULL;
    }
};

//building the tree structure
//map for bridging the name and the actual address of a node/name in tree
unordered_map<string, TOS*> mp;//shared state 

void build(TOS* root, vector<string> &arr, int m, int n){
    queue<TOS*> q;
    q.push(root);
    int j = 1;
    while(!q.empty() && j  < n){
        TOS* curr = q.front();//parent node
        q.pop();
        //level order traversal
        for(int i = 0; i < m && j < n; i++){
            //create the child node from the array 
            TOS* ch = new TOS(arr[j]);

            mp[arr[j]] = ch;

            ch->par = curr;
            j++;
            q.push(ch);
        }
    }
}

//to check if the ancestors are locked

bool isAnclocked(TOS* node){
    while(node){
        if(node->id != -1) return true;

        node = node -> par;
    }
    
    return false;
}

//lock function : 1) both ancestor and descendents must be unlocked 
//                2) update lockedDesc of all the parents

bool lock(TOS* node, int idx){
    if(node->id != -1) return false;

    if(!node -> lockedDesc.empty()){
        return false;
    }

    if(isAnclocked(node->par)){
        return false;
    }

    node->id = idx;

    for(TOS* p = node->par; p; p = p -> par){
        p->lockedDesc.insert(node);
    }

    return true;
    
}

//unlock function: 1)check if locked and unlock
//                 2)erase the unlocked node from lockedDesc of all the par 
bool unlock(TOS* node, int idx){
    if(node -> id != idx){
        return false;
    }

    node->id = -1;
    for(TOS* p = node -> par; p; p = p -> par){
        p->lockedDesc.erase(node);
    }

    return true;
}

//Upgrade Function: 1) Check if the node is unlocked, check the ancestors and descendent nodes
//                  2) Check for all the locked desc nodes and check if they have id = idx if not return false if yes then store in locked vector
//                  3) Now unlock all the nodes stored in locked and update the lockedDesc of all the parent
//                  4) Lock the node and update the parent nodes

bool upgrade(TOS* node, int idx){
    //1
    if(node->id != -1) return false;
    if(node->lockedDesc.empty()) return false;//at least one locked descendent
    if(isAnclocked(node->par)) return false;

    //2
    vector<TOS*> locked;

    for(TOS* x : node->lockedDesc){
        if(x->id != idx) return false;
        locked.push_back(x);
    }

    //3

    for(TOS* x : locked){
        x -> id = -1;

        for(TOS* p = x -> par; p; p = p-> par){
            p->lockedDesc.erase(x);
        }
    }

    //4

    node->id = idx;

    for(TOS* p = node->par; p; p = p ->par){
        p->lockedDesc.insert(node);
    }

    return true;

}

bool process(int op, string s, int idx){
    auto it = mp.find(s);

    if(it == mp.end()) return false; // name not in string

    TOS* node = it->second;

    if(op == 1) return lock(node, idx);

    if(op == 2) return unlock(node, idx);

    if(op == 3) return upgrade(node, idx);

    return false;
}

int main(){
    int m , n;
    

    cin>> n >> m;

    vector<string> arr(n);

    for(int i =0; i < n; i++){
        cin>>arr[i];
    }
    //creating node
    TOS* node = new TOS(arr[0]);
    //adding root to map
    mp[arr[0]] = node;

    build(node, arr, m, n);

    int q;
    cin>>q;
    while(q--){
        int op, idx;
        string name;
        cin >> op >> name >> idx;

        cout<< (process(op, name, idx) ? "True" : "False") << '\n';
    }

    return 0;
}

