
#include <bits/stdc++.h>
using namespace std;

long long largestSumCycle(vector<int>& arr) {
    int n = arr.size();
    vector<int> seen(n, -1);
    vector<long long> pre(n, 0);
    long long mx = -1;

    for (int i = 0; i < n; i++) {
        if (seen[i] != -1) continue;

        int x = i, id = i;
        long long sum = 0;

        while (x != -1 && seen[x] == -1) {
            seen[x] = id;
            pre[x] = sum;
            sum += x;
            x = arr[x];
        }

        if (x != -1 && seen[x] == id)
            mx = max(mx, sum - pre[x]);
    }

    return mx;
}
int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << largestSumCycle(arr) << endl;

    return 0;
}