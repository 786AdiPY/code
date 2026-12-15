//cas read and write lock
#include <bits/stdc++.h>
#include <atomic>
#include <thread>
using namespace std;




// -------------------- CUSTOM CAS RW LOCK --------------------

// state:
//  0  = unlocked
// -1  = writer holds lock
// >0  = number of readers


//Multithreading on a single-core processor provides concurrency through context switching, whereas multithreading on a multi-core processor can provide true parallelism by executing multiple threads simultaneously on different cores.

class CASRWLock {
    atomic<int> state{0};

public:
    // Exclusive lock
    void lock() {
        int expected;

        while (true) {
            expected = 0;

            if (state.compare_exchange_weak(
                    expected, -1,
                    memory_order_acquire,
                    memory_order_relaxed)) {
                return;
            }

            this_thread::yield();
        }
    }

    // Exclusive unlock
    void unlock() {
        state.store(0, memory_order_release);
    }

    // Shared lock
    void lock_shared() {
        while (true) {
            int current = state.load(memory_order_relaxed);

            if (current >= 0 && state.compare_exchange_weak(current, current + 1,memory_order_acquire,memory_order_relaxed)) {
                return;
            }

            this_thread::yield();
        }
    }
    

    // Shared unlock
    void unlock_shared() {
        state.fetch_sub(1, memory_order_release);
    }
};

// -------------------- CUSTOM CAS SPINLOCK --------------------
//for descendents
class CASSpinLock {
    atomic<bool> busy{false};

public:
    void lock() {
        bool expected;

        while (true) {
            expected = false;

            if (busy.compare_exchange_weak(
                    expected, true,
                    memory_order_acquire,
                    memory_order_relaxed)) {
                return;
            }

            this_thread::yield();
        }
    }

    void unlock() {
        busy.store(false, memory_order_release);
    }
};

// -------------------- NODE --------------------

class TOS {
public:
    string name;
    int id = -1;
    TOS* par = nullptr;

    unordered_set<TOS*> lockedDesc;

    CASRWLock nodeLock;
    CASSpinLock descLock;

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
    vector<TOS*> sharedHeld;
    TOS* target = nullptr;

public:
    StatePathGuard(const vector<TOS*>& path) {
        // Shared locks on ancestors
        for (int i = 0; i < (int)path.size() - 1; i++) {
            path[i]->nodeLock.lock_shared();
            sharedHeld.push_back(path[i]);
        }

        // Exclusive lock on target
        target = path.back();
        target->nodeLock.lock();
    }

    ~StatePathGuard() {
        // Release target first
        target->nodeLock.unlock();

        // Release ancestors in reverse order
        for (int i = (int)sharedHeld.size() - 1; i >= 0; i--) {
            sharedHeld[i]->nodeLock.unlock_shared();
        }
    }
};

// -------------------- METADATA GUARD --------------------

class DescPathLock {
    CASSpinLock& lockRef;

public:
    DescPathLock(CASSpinLock& lock) : lockRef(lock) {
        lockRef.lock();
    }

    ~DescPathLock() {
        lockRef.unlock();
    }
};

// -------------------- METADATA HELPERS --------------------

void addLockedDesc(TOS* node) {
    for (TOS* p = node->par; p; p = p->par) {
        DescPathLock guard(p->descLock);
        p->lockedDesc.insert(node);
    }
}

void removeLockedDesc(TOS* node) {
    for (TOS* p = node->par; p; p = p->par) {
        DescPathLock guard(p->descLock);
        p->lockedDesc.erase(node);
    }
}

// -------------------- LOCK --------------------

bool lock(TOS* node, int idx) {
    vector<TOS*> path = getpath(node);

    StatePathGuard stateGuard(path);

    if (node->id != -1)
        return false;

    if (!node->lockedDesc.empty())
        return false;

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

    if (node->lockedDesc.empty())
        return false;

    if (isAncLocked(node->par))
        return false;

    vector<TOS*> locked;

    for (TOS* x : node->lockedDesc) {
        if (x->id != idx)
            return false;

        locked.push_back(x);
    }

    for (TOS* x : locked) {
        x->id = -1;
        removeLockedDesc(x);
    }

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

    vector<char> results(q, false);

    // Fixed worker pool
    size_t workerCount = min<size_t>(
        q,
        max(1u, thread::hardware_concurrency())
    );

    atomic<size_t> nextQuery{0};

    vector<thread> workers;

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

    for (int i = 0; i < q; i++) {
        cout << (results[i] ? "true" : "false") << '\n';
    }

    // Cleanup
    for (auto& entry : mp)
        delete entry.second;

    mp.clear();

    return 0;
}
