#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int getkthLargest(int arr[],int k,int size){
    priority_queue<int, vector<int>, greater<int>> mini;

    int n = size;
    for (int i = 0; i < n; i++)
    {
        int sum = 0;
        for (int j = i; j < n; j++)
        {
            sum = sum + arr[j];
            if (mini.size() < k)
            {
                mini.push(sum);
            }
            else
            {
                if (sum > mini.top())
                {
                    mini.pop();
                    mini.push(sum);
                }
            }
        }
    }
    return mini.top();
}

int main()
{
    int arr[10] = {1,2,3,4,5,6,7,8,9,10};

    int n = sizeof(arr) / sizeof(arr[0]);
    int k;

    cout <<"Enter the Value of k: "<< endl;
    cin >> k;

    int ans = getkthLargest(arr, k, n);

    cout << k << "th Largest in sub array is: " << ans<<endl;

    return 0;
}
