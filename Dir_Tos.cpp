


#include <bits/stdc++.h>
using namespace std;

class TOS {
public:
    string name;
    TOS* par;

    vector<TOS*> children;
    unordered_map<string, TOS*> childMap;

    int descChild;

    TOS(string name) {
        this->name = name;
        par = NULL;
        descChild = 0;
    }
};

// Find a node using its complete path.
TOS* getNode(TOS* root, string path) {
    if (root == NULL || path.empty()) return NULL;

    stringstream ss(path);
    string name;

    getline(ss, name, '/');

    if (name != root->name) return NULL;

    TOS* curr = root;

    while (getline(ss, name, '/')) {
        if (name.empty()) return NULL;

        if (curr->childMap.find(name) == curr->childMap.end())
            return NULL;

        curr = curr->childMap[name];
    }

    return curr;
}

// Update descendant count of a node and its ancestors.
void updateAncestors(TOS* node, int delta) {
    while (node != NULL) {
        node->descChild += delta;
        node = node->par;
    }
}

// Check whether destination is inside source's subtree. as when we find src in dest subtree then the dest subtree is present under src subtree
bool isInside(TOS* src, TOS* dest) {
    TOS* curr = dest;

    while (curr != NULL) {
        if (curr == src) return true;
        curr = curr->par;
    }

    return false;
}

// Add a new directory.
void addDirectory(TOS* root, string parentPath, string childName) {
    TOS* parent = getNode(root, parentPath);

    if (parent == NULL || childName.empty()) return;

    if (parent->childMap.find(childName) != parent->childMap.end())
        return;

    TOS* newNode = new TOS(childName);
    newNode->par = parent;

    parent->children.push_back(newNode);
    parent->childMap[childName] = newNode;

    updateAncestors(parent, 1);
}

// Count descendants.
int countDescendants(TOS* root, string path) {
    TOS* node = getNode(root, path);

    if (node == NULL) return -1;

    return node->descChild;
}

// Cut and paste a directory.
void cutPaste(TOS* root, string src, string dest) {
    TOS* source = getNode(root, src);
    TOS* destination = getNode(root, dest);

    if (source == NULL || destination == NULL) return;
    if (source->par == NULL) return;
    if (isInside(source, destination)) return;

    if (destination->childMap.find(source->name) !=
        destination->childMap.end())
        return;

    TOS* oldParent = source->par;
    int subtreeSize = source->descChild + 1;

    // Remove from old parent's vector.
    auto it = find(oldParent->children.begin(),
                   oldParent->children.end(), source);

    if (it != oldParent->children.end())
        oldParent->children.erase(it);

    // Remove from old parent's map.
    oldParent->childMap.erase(source->name);

    // Update old ancestors.
    updateAncestors(oldParent, -subtreeSize);

    // Attach to new parent.
    destination->children.push_back(source);
    destination->childMap[source->name] = source;

    source->par = destination;

    // Update new ancestors.
    updateAncestors(destination, subtreeSize);
}

// Deep copy a subtree.
TOS* clone(TOS* node) {
    TOS* parNode = new TOS(node->name);
    parNode->descChild = node->descChild;

    for (TOS* child : node->children) {//acts as a base case
        TOS* childNode = clone(child);

        childNode->par = parNode;

        parNode->children.push_back(childNode);
        parNode->childMap[childNode->name] = childNode;
    }

    return parNode;
}

// Copy and paste a directory.
void copyPaste(TOS* root, string src, string dest) {
    TOS* source = getNode(root, src);
    TOS* destination = getNode(root, dest);

    if (source == NULL || destination == NULL) return;
    if (isInside(source, destination)) return;

    if (destination->childMap.find(source->name) !=
        destination->childMap.end())
        return;

    TOS* sourceNode = clone(source);
    sourceNode->par = destination;

    destination->children.push_back(sourceNode);
    destination->childMap[sourceNode->name] = sourceNode;

    updateAncestors(destination, sourceNode->descChild + 1);
}

// Print the tree in insertion order.
void printTree(TOS* node) {
    if (node == NULL) return;


    cout << node->name << "\n";

    for (TOS* child : node->children)
        printTree(child);
}

int main() {
    string rootName;
    cin >> rootName;

    TOS* root = new TOS(rootName);

    int q;
    cin >> q;

    while (q--) {
        string operation;
        cin >> operation;

        if (operation == "ADD") {
            string parentPath, childName;
            cin >> parentPath >> childName;

            addDirectory(root, parentPath, childName);
        }
        else if (operation == "COUNT") {
            string path;
            cin >> path;

            cout << countDescendants(root, path) << "\n";
        }
        else if (operation == "CUT") {
            string src, dest;
            cin >> src >> dest;

            cutPaste(root, src, dest);
        }
        else if (operation == "COPY") {
            string src, dest;
            cin >> src >> dest;

            copyPaste(root, src, dest);
        }
        else if (operation == "PRINT") {
            printTree(root);
        }
    }

    return 0;
}
