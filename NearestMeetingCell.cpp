#include <bits/stdc++.h>

using namespace std;

vector<int> build(vector<int> &arr, int x, int n){
    vector<int> dist(n, -1);
    int d = 0;
    
    while(x != -1 && dist[x] == -1){
        dist[x] = d++;
        x = arr[x];
    }

    return dist;
}

int NearestMeeting(vector<int> &arr, int c1, int c2){
    //checking if the given points are valid
    int n = arr.size(); 
    if(c1 < 0 || c1 >= n || c2 < 0 || c2 >= n) return -1;

    // build dist vectors for both points which will contain the distance of all the reachable nodes 
    vector<int> dist1 = build(arr, c1, n);
    vector<int> dist2 = build(arr, c2, n);

    int sum = INT_MAX, idx = -1;
    //checking each nodes in the graph
    for(int i = 0; i < n; i++){
        if(dist1[i] == -1 || dist2[i] == -1 ) continue;
        
        int s = dist1[i] + dist2[i];

        if(s < sum){
            sum = s;
            idx = i;
        }
    }

    return idx;
}

int main(){
    int c1, c2;

    cin>>c1>>c2;
    

    
    int q;
    cin>>q;

    vector<int> arr(q);
    for(int i = 0; i < q; i++){
        cin>>arr[i];
    }

    cout<<NearestMeeting(arr, c1, c2);

    return 0;
}