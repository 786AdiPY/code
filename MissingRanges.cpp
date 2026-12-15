//given a sorted integer array where the range of elements are [0,99] return its missing ranges;

//[0,1,3,50,75]

//["2", "4 - 49", "51-74", "76 - 99"]

#include <bits/stdc++.h>

using namespace std;

vector<string> MissingRange(vector<int> arr, int start, int end){
    int prev = start;
    
    //setting virtual boundary
    arr.push_back(end + 1);
    vector<string> result;

    for(int x : arr){
        if(x > prev){//main concept
            if(x - 1 == prev) result.push_back(to_string(prev));
            else result.push_back(to_string(prev) + "->" +  to_string(x - 1)); 
        }
        prev = x + 1;
    }

    return result;

}

int main() {
    vector<int> arr = {0, 1, 3, 50, 75};

    int start = 0, end = 99;

    vector<string> result = MissingRange(arr, start, end);

    for (string range : result) {
        cout << range << endl;
    }

    return 0;
}