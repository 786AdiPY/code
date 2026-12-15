//Reverse the words in a string
#include <bits/stdc++.h>
using namespace std;

// string ReverseString(string s){
//     stringstream ss(s);
//     string word;
//     vector<string> words;

//     while(ss >> word){//extract each word without whitespac
//         words.push_back(word);
//     }

//     string result;
//     for(int i = words.size() - 1; i >= 0; i--){
//         result += words[i];
//         if(i > 0){
//             result+=" ";
//         }
//     }

//     return result;
// }

string ReverseString(string s){
    int i = s.size() - 1;
    string result;

    while(i >= 0){
        while(i >=0 && s[i] == ' '){
            i--;
        }

        int end = i;

        //to find the start of the word":

        while(i >=0 && s[i] != ' '){
            i--;
        }

        //to add space if result is not empty
        if(!result.empty()){
            result += " ";
        }

        result += s.substr(i + 1, end - i); //start, length of the word 
    }

    return result;
}

int main(){
    string s;
    getline(cin, s);

    cout << ReverseString(s) << "\n";
    string ans = ReverseString(s);
    cout << ans << " (Length: " << ans.size() << ")\n";

    return 0;
}