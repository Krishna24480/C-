#include <iostream>
#include<vector>
using namespace std;

string LongestCommonPrefix(vector<string>&arr,int n){

    string ans = "";

    for (int i = 0; i < arr[0].length(); i++)
    {
        char ch = arr[0][i];

        bool match = true;

        for (int j = 1; j < n; j++)
        {
            if (arr[j].size() < i ||ch != arr[j][i])
            {
                match = false;
                break;
            }  
        }
        if (match == false)
        {
            break;
        }
        else
        {
            ans.push_back(ch);
        }    
    }
    return ans;
}

int main()
{
    vector<string> arr = {"Cook","Code","Coding","Coder", "Codex", "CodinHome"};
    int n = arr.size();

   string ans = LongestCommonPrefix(arr, n);

   cout << "The Prefix that match in all words in an array is: " << ans << endl;
   return 0;
}