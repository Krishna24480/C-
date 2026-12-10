// C++ program to implement Trie data structure Using AI(CHATGPT);
#include <iostream>
#include <string>
using namespace std;

class TrieNode
{
public:
    char data;
    TrieNode *children[52];
    bool isTerminal;

    TrieNode(char ch)
    {
        data = ch;

        for (int i = 0; i < 52; i++)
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

    // Convert character into array index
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

    // Validate word
    bool isValidWord(string word)
    {
        if (word.empty())
            return false;

        for (char ch : word)
        {
            if (getIndex(ch) == -1)
                return false;
        }

        return true;
    }

    // Check whether node has no children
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

    // ================= INSERT =================

    void insertUtil(TrieNode *root, string word, int pos)
    {
        // Base case
        if (pos == word.length())
        {
            root->isTerminal = true;
            return;
        }

        int index = getIndex(word[pos]);

        TrieNode *child;

        // Present
        if (root->children[index] != NULL)
        {
            child = root->children[index];
        }
        else
        {
            // Absent
            child = new TrieNode(word[pos]);
            root->children[index] = child;
        }

        // Recursion
        insertUtil(child, word, pos + 1);
    }

    void insertWord(string word)
    {
        if (!isValidWord(word))
        {
            cout << "Invalid word!" << endl;
            return;
        }

        insertUtil(root, word, 0);
    }

    // ================= SEARCH =================

    bool searchUtil(TrieNode *root, string word, int pos)
    {
        // Base case
        if (pos == word.length())
        {
            return root->isTerminal;
        }

        int index = getIndex(word[pos]);

        TrieNode *child = root->children[index];

        // Absent
        if (child == NULL)
        {
            return false;
        }

        // Recursion
        return searchUtil(child, word, pos + 1);
    }

    bool searchWord(string word)
    {
        if (!isValidWord(word))
        {
            return false;
        }

        return searchUtil(root, word, 0);
    }

    // ================= DELETE =================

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

    // ================= UPDATE =================

    bool updateWord(string oldWord, string newWord)
    {
        if (!isValidWord(oldWord) ||
            !isValidWord(newWord))
        {
            return false;
        }

        // Old word must exist
        if (!searchWord(oldWord))
        {
            return false;
        }

        // Same word
        if (oldWord == newWord)
        {
            return true;
        }

        // Insert new word first
        insertWord(newWord);

        // Delete old word
        deleteWord(oldWord);

        return true;
    }

    // ================= MEMORY MANAGEMENT =================

    void clearUtil(TrieNode *node)
    {
        for (int i = 0; i < 52; i++)
        {
            if (node->children[i] != NULL)
            {
                clearUtil(node->children[i]);
            }
        }

        delete node;
    }

    ~Trie()
    {
        clearUtil(root);
    }
};

// ================= MAIN FUNCTION =================

int main()
{
    Trie *t = new Trie();

    // INSERT WORDS
    t->insertWord("Apple");
    t->insertWord("apple");
    t->insertWord("Application");
    t->insertWord("BANANA");
    t->insertWord("banana");

    cout << "========== SEARCH ==========" << endl;

    cout << "Apple: "
         << t->searchWord("Apple") << endl;

    cout << "apple: "
         << t->searchWord("apple") << endl;

    cout << "APPLE: "
         << t->searchWord("APPLE") << endl;

    cout << "\n========== DELETE ==========" << endl;

    cout << "Delete Apple: "
         << t->deleteWord("Apple") << endl;

    cout << "Apple exists: "
         << t->searchWord("Apple") << endl;

    cout << "apple exists: "
         << t->searchWord("apple") << endl;

    cout << "\n========== UPDATE ==========" << endl;

    cout << "Update banana to Mango: "
         << t->updateWord("banana", "Mango") << endl;

    cout << "banana exists: "
         << t->searchWord("banana") << endl;

    cout << "Mango exists: "
         << t->searchWord("Mango") << endl;

    cout << "\n========== FINAL CHECK ==========" << endl;

    cout << "Application: "
         << t->searchWord("Application") << endl;

    cout << "BANANA: "
         << t->searchWord("BANANA") << endl;

    delete t;

    return 0;
}
