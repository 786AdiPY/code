//shared_mutex
#include <bits/stdc++.h>
#include <shared_mutex>
#include <thread>
using namespace std;

// -------------------- NODE --------------------

class TOS {
public:
    string name;
    int id = -1;
    TOS* par = nullptr;

    unordered_set<TOS*> lockedDesc;

    shared_mutex nodeLock;
    mutex descMutex;

    TOS(string name) : name(name) {}
};

// -------------------- TREE BUILD --------------------

unordered_map<string, TOS*> mp;

void build(TOS* root, const vector<string>& arr, int m, int n) {
    queue<TOS*> q;
    q.push(root);

    int j = 1;

    while (!q.empty() && j < n) {
        TOS* curr = q.front();
        q.pop();

        for (int i = 0; i < m && j < n; i++) {
            TOS* ch = new TOS(arr[j]);

            mp[arr[j]] = ch;
            ch->par = curr;

            q.push(ch);
            j++;
        }
    }
}

// -------------------- HELPERS --------------------

bool isAncLocked(TOS* node) {
    while (node) {
        if (node->id != -1)
            return true;

        node = node->par;
    }

    return false;
}

vector<TOS*> getpath(TOS* node) {
    vector<TOS*> path;

    while (node) {
        path.push_back(node);
        node = node->par;
    }

    reverse(path.begin(), path.end());
    return path;
}

// -------------------- STATE PATH GUARD --------------------

class StatePathGuard {
    vector<shared_lock<shared_mutex>> sharedLocks;
    unique_lock<shared_mutex> targetLock;

public:
    StatePathGuard(const vector<TOS*>& path) {
        // Shared locks on ancestors, root to parent
        for (int i = 0; i < (int)path.size() - 1; i++) {
            sharedLocks.emplace_back(path[i]->nodeLock);
        }

        // Exclusive lock on target
        targetLock = unique_lock<shared_mutex>(
            path.back()->nodeLock
        );
    }
};

// -------------------- METADATA HELPERS --------------------

void addLockedDesc(TOS* node) {
    for (TOS* p = node->par; p; p = p->par) {
        lock_guard<mutex> guard(p->descMutex);
        p->lockedDesc.insert(node);
    }
}

void removeLockedDesc(TOS* node) {
    for (TOS* p = node->par; p; p = p->par) {
        lock_guard<mutex> guard(p->descMutex);
        p->lockedDesc.erase(node);
    }
}

vector<TOS*> getLockedDesc(TOS* node) {
    lock_guard<mutex> guard(node->descMutex);

    return vector<TOS*>(
        node->lockedDesc.begin(),
        node->lockedDesc.end()
    );
}

// -------------------- LOCK --------------------

bool lock(TOS* node, int idx) {
    vector<TOS*> path = getpath(node);

    StatePathGuard stateGuard(path);

    if (node->id != -1)
        return false;

    if (!getLockedDesc(node).empty()) return false;

    if (isAncLocked(node->par))
        return false;

    node->id = idx;

    addLockedDesc(node);

    return true;
}

// -------------------- UNLOCK --------------------

bool unlock(TOS* node, int idx) {
    vector<TOS*> path = getpath(node);

    StatePathGuard stateGuard(path);

    if (node->id != idx)
        return false;

    node->id = -1;

    removeLockedDesc(node);

    return true;
}

// -------------------- UPGRADE --------------------

bool upgrade(TOS* node, int idx) {
    vector<TOS*> path = getpath(node);

    StatePathGuard stateGuard(path);

    if (node->id != -1)
        return false;

    vector<TOS*> locked = getLockedDesc(node);

    if (locked.empty()) return false;

    if (isAncLocked(node->par))
        return false;

    

    for (TOS* x : locked) {
        if (x->id != idx)
            return false;
    }   

    // Unlock descendants and update metadata
    for (TOS* x : locked) {
        x->id = -1;
        removeLockedDesc(x);
    }

    // Lock target
    node->id = idx;

    addLockedDesc(node);

    return true;
}

// -------------------- PROCESS --------------------

bool process(int op, const string& name, int idx) {
    auto it = mp.find(name);

    if (it == mp.end())
        return false;

    TOS* node = it->second;

    if (op == 1)
        return lock(node, idx);

    if (op == 2)
        return unlock(node, idx);

    if (op == 3)
        return upgrade(node, idx);

    return false;
}

// -------------------- QUERY --------------------

struct Query {
    int type;
    string name;
    int userId;
};

// -------------------- MAIN --------------------

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<string> arr(n);

    for (int i = 0; i < n; i++)
        cin >> arr[i];

    TOS* root = new TOS(arr[0]);
    mp[arr[0]] = root;

    build(root, arr, m, n);

    int q;
    cin >> q;

    vector<Query> queries(q);

    for (int i = 0; i < q; i++) {
        cin >> queries[i].type
            >> queries[i].name
            >> queries[i].userId;
    }

    // Separate bytes: safe for concurrent writes
    vector<char> results(q, false);

    // Fixed worker pool
    size_t workerCount = min<size_t>(
        q,
        max(1u, thread::hardware_concurrency())
    );

    atomic<size_t> nextQuery{0};

    vector<thread> workers;
    workers.reserve(workerCount);

    for (size_t t = 0; t < workerCount; t++) {
        workers.emplace_back([&]() {
            while (true) {
                size_t i = nextQuery.fetch_add(
                    1, memory_order_relaxed
                );

                if (i >= (size_t)q)
                    break;

                results[i] = process(
                    queries[i].type,
                    queries[i].name,
                    queries[i].userId
                );
            }
        });
    }

    for (auto& worker : workers)
        worker.join();

    // Output in input order
    for (int i = 0; i < q; i++) {
        cout << (results[i] ? "true" : "false") << '\n';
    }

    // Cleanup
    for (auto& entry : mp)
        delete entry.second;

    mp.clear();

    return 0;
}
