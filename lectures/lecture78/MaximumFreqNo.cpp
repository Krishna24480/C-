#include <iostream>
#include <map>
#include<vector>
#include<limits.h>
#include <unordered_map>
using namespace std;

int maximumFrequency(vector<int>& arr,int n){

    unordered_map<int, int> count;

    for (int i = 0; i < n; i++)
    {
        count[arr[i]]++;
    }

    int Maxi = INT_MIN;
    int ans = -1;

    for(auto i:count){
        if (i.second > Maxi)
        {
            Maxi = i.second;
            ans = i.first;
        }  
    }

    return ans;
}

int maximumFrequency2(vector<int> &arr, int n)
{
    unordered_map<int, int> count;

    int maxFreq = 0;
    int maxAns = 0;

    for (int i = 0; i < n; i++)
    {
        count[arr[i]]++;
        maxFreq = max(maxFreq, count[arr[i]]);
    }

    for (int i = 0; i < n; i++)
    {
        if (maxFreq == count[arr[i]])
        {
            maxAns = arr[i];
            break;
        }
    }

    return maxAns;
}

pair<int,int> maximumFrequency3(vector<int> &arr, int n)
{
    unordered_map<int, int> count;

    int maxFreq = 0;
    int maxAns = 0;

    for (int i = 0; i < n; i++)
    {
        count[arr[i]]++;
        maxFreq = max(maxFreq, count[arr[i]]);
    }

    for (int i = 0; i < n; i++)
    {
        if (maxFreq == count[arr[i]])
        {
            maxAns = arr[i];
            break;
        }
    }

    pair<int, int> ans = make_pair(maxAns, maxFreq);
    return ans;
}

int main()
{
    vector<int> arr = {1,2,3,3,2,2,1,5,6,3,1,1,4,55,64,3,1,3,3,3,3,3};
    int n = arr.size();

    int ans = maximumFrequency(arr, n);

    cout << "The Most Frequency No is: "<< ans << endl;

    int ans2 = maximumFrequency2(arr, n);
    cout << "The Most Frequency No is: " << ans2 << endl;

    pair<int, int> ans3 = maximumFrequency3(arr, n);
    
    cout << "The Most Frequency No is: " << ans3.first <<" and"
    <<" Total Frequency is: "<<ans3.second<< endl;
    return 0;
}