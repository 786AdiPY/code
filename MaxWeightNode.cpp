//max weight node
#include <bits/stdc++.h>

using namespace std;


int max_weight(vector<int> arr){
    int n = arr.size();
    vector<int> weight(n, 0);
    for(int i = 0; i < n; i++){
        if(arr[i] != -1){
            weight[arr[i]] += i;
        }
    }

    int max_weight = INT_MIN, idx = -1;

    for(int i = 0; i < n; i++){
        if(max_weight < weight[i]){
            max_weight = weight[i];
            idx = i;
        }
    }

    return idx;
}

int main(){
    int q;
    cin>>q;
    vector<int> arr(q);
    for(int i = 0; i < q; i++){
        cin>>arr[i];
    }

    cout << max_weight(arr);

    return 0;
}