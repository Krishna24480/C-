#include <iostream>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

vector<int> findMedian(vector<int> &arr, int n)
{

    priority_queue<int> maxHeap;

    priority_queue<int, vector<int>, greater<int>> minHeap;

    vector<int> ans;

    for (int i = 0; i < n; i++)
    {

        maxHeap.push(arr[i]);

        minHeap.push(maxHeap.top());
        maxHeap.pop();

        if (maxHeap.size() < minHeap.size())
        {
            maxHeap.push(minHeap.top());
            minHeap.pop();
        }

        if (maxHeap.size() > minHeap.size())
        {
            ans.push_back(maxHeap.top());
        }
        else
        {
            long long sum = (long long)maxHeap.top() + minHeap.top();
            ans.push_back((int)floor((double)sum / 2));
        }
    }

    return ans;
}

int main()
{

    int n;
    cin >> n;

    vector<int> arr(n);

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    vector<int> ans = findMedian(arr, n);

    for (int i = 0; i < n; i++)
    {
        cout << ans[i] << " ";
    }

    cout << endl;

    return 0;
}