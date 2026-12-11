#include <iostream>
using namespace std;

class TrieNode
{
public:
    char data;
    TrieNode *children[26];
    bool isTerminal;

    TrieNode(char ch)
    {
        data = ch;
        for (int i = 0; i < 26; i++)
        {
            children[i] = NULL;
        }
        isTerminal = false;
    }
};

class Trie
{
public:
    TrieNode *root;

    Trie()
    {
        root = new TrieNode('\0');
    }

    bool hasNoChildren(TrieNode *node)
    {
        for (int i = 0; i < 52; i++)
        {
            if (node->children[i] != NULL)
            {
                return false;
            }
        }

        return true;
    }

    int getIndex(char ch)
    {
        if (ch >= 'A' && ch <= 'Z')
        {
            return ch - 'A';
        }
        else if (ch >= 'a' && ch <= 'z')
        {
            return ch - 'a' + 26;
        }

        return -1;
    }

    void insertUtil(TrieNode *root, string word)
    {
        // base case
        if (word.length() == 0)
        {
            root->isTerminal = true;
            return;
        }

        // asumption the word in capital letters
        int index = word[0] - 'A';
        TrieNode *child;

        // present
        if (root->children[index] != NULL)
        {
            child = root->children[index];
        }
        else
        {
            // Absent
            child = new TrieNode(word[0]);
            root->children[index] = child;
        }

        // Recursion
        insertUtil(child, word.substr(1));
    }

    void insertWord(string word)
    {
        insertUtil(root, word);
    }

    bool searchUtil(TrieNode *root, string word)
    {
        if (word.length() == 0)
        {
            return root->isTerminal;
        }

        int index = word[0] - 'A';

        TrieNode *child;

        // present
        if (root->children[index] != NULL)
        {
            child = root->children[index];
        }
        else // Absent
        {
            return false;
        }

        // Recursion
        return searchUtil(child, word.substr(1));
    }

    bool searchWord(string word)
    {
        return searchUtil(root, word);
    }

    bool deleteUtil(TrieNode *root, string word, int pos)
    {
        // Base case
        if (pos == word.length())
        {
            root->isTerminal = false;

            return hasNoChildren(root);
        }

        int index = getIndex(word[pos]);

        TrieNode *child = root->children[index];

        bool shouldDeleteChild =
            deleteUtil(child, word, pos + 1);

        if (shouldDeleteChild)
        {
            delete child;
            root->children[index] = NULL;
        }

        return !root->isTerminal && hasNoChildren(root);
    }

    bool deleteWord(string word)
    {
        if (!searchWord(word))
        {
            return false;
        }

        deleteUtil(root, word, 0);

        return true;
    }

    bool prefixUtil(TrieNode *root, string word)
    {
        if (word.length() == 0)
        {
            return true;
        }

        int index = word[0] - 'A';

        TrieNode *child;

        // present
        if (root->children[index] != NULL)
        {
            child = root->children[index];
        }
        else // Absent
        {
            return false;
        }

        // Recursion
        return prefixUtil(child, word.substr(1));
    }

    bool startWith(string word)
    {
        return prefixUtil(root, word);
    }
};

int main()
{
    Trie *t = new Trie();
    t->insertWord("ABCD");
    t->insertWord("ARM");
    t->insertWord("DO");
    t->insertWord("TIME");

    cout << "Present or Not:" << t->searchWord("TIME") << endl;
    t->deleteWord("TIME");
    cout << "Present or Not:" << t->searchWord("TIME") << endl;
    return 0;
}