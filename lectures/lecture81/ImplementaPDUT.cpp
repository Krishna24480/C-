//Implement a Phone Diractory Using Trie

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class TrieNode
{
public:
    TrieNode *children[26];
    vector<string> suggestions;

    TrieNode()
    {
        for (int i = 0; i < 26; i++)
        {
            children[i] = NULL;
        }
    }
};

class Trie
{
public:
    TrieNode *root;

    Trie()
    {
        root = new TrieNode();
    }

    void insertWord(string word)
    {
        TrieNode *curr = root;

        for (int i = 0; i < word.length(); i++)
        {
            int index = word[i] - 'a';

            if (curr->children[index] == NULL)
            {
                curr->children[index] = new TrieNode();
            }

            curr = curr->children[index];
            curr->suggestions.push_back(word);
        }
    }

    vector<vector<string>> search(string query)
    {
        vector<vector<string>> result;
        TrieNode *curr = root;

        for (int i = 0; i < query.length(); i++)
        {
            int index = query[i] - 'a';

            if (index < 0 || index >= 26 ||
                curr->children[index] == NULL)
            {

                while (result.size() < query.length())
                {
                    result.push_back({});
                }

                return result;
            }

            curr = curr->children[index];
            result.push_back(curr->suggestions);
        }

        return result;
    }
};

vector<vector<string>> phoneDirectory(
    vector<string> &contactList, string queryStr)
{

    sort(contactList.begin(), contactList.end());

    contactList.erase(
        unique(contactList.begin(), contactList.end()),
        contactList.end());

    Trie *trie = new Trie();

    for (int i = 0; i < contactList.size(); i++)
    {
        trie->insertWord(contactList[i]);
    }

    return trie->search(queryStr);
}

int main()
{
    int n;
    cin >> n;

    vector<string> contactList(n);

    for (int i = 0; i < n; i++)
    {
        cin >> contactList[i];
    }

    string queryStr;
    cin >> queryStr;

    vector<vector<string>> ans =
        phoneDirectory(contactList, queryStr);

    for (int i = 0; i < ans.size(); i++)
    {
        if (ans[i].empty())
        {
            cout << "0";
        }
        else
        {
            for (int j = 0; j < ans[i].size(); j++)
            {
                cout << ans[i][j] << " ";
            }
        }
        cout << endl;
    }

    return 0;
}