#include <iostream>
#include <map>
#include <unordered_map>
using namespace std;

int main()
{
    // Creation
    unordered_map<string, int> m;

    // Insertion

    // 1
    int a = 8;
    cout << "a" << endl;
    pair<string, int> q = make_pair("babbar", 3);
    m.insert(q);

    // 2
    pair<string, int> p("love", 2);
    m.insert(p);

    // 3
    m["mera"] = 1;

    // Search
    cout << m["mera"] << endl;
    cout << m.at("babbar") << endl;

    cout << m["UnknownKey"] << endl;    // answer 0;
    cout << m.at("UnknownKey") << endl; // answer Error; //but if you do after previous step a new inseration done and create entery with data 0;

    // Size
    cout << "Size:" << m.size() << endl;

    // Search
    cout << m.count("bro") << endl;  // Absent 0
    cout << m.count("love") << endl; // Present 1

    // Erase
    cout << "Erase:" << m.erase("love") << endl; // if key Present output 1 and erase key
    cout << "Size:" << m.size() << endl;

    cout << "Erase:" << m.erase("bro") << endl; // if key Absent output 0 and nothing happen
    cout << "Size:" << m.size() << endl;

    // Use Iterator to traverse map;
    unordered_map<string, int>::iterator it = m.begin();
    while (it != m.end())
    {
        cout << it->first << " " << it->second << endl;
        it++;
    }

    return 0;
}