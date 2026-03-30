#include <iostream>
#include <map>
#include <list>
#include <fstream>
#include <string>
using namespace std;

class Dictionary
{
private:
    map<string, list<string>> dic;
public:
    void AddWord(const string& word, const list<string>& meanings)
    {
        dic[word] = meanings;
    }
    void FindWord(const string& word)
    {
        if (dic.find(word) != dic.end())
        {
            cout << "Translations: ";
            for (auto w : dic[word])
                cout << w << " ";
            cout << endl;
        }
        else
            cout << "Word not found" << endl;
    }
    void AddTranslation(const string& word, const string& translation)
    {
        if (dic.find(word) != dic.end())
        {
            dic[word].push_back(translation);
        }
        else
            cout << "Word not found" << endl;
    }
    void RemoveWord(const string& word)
    {
        dic.erase(word);
    }
    void ShowAll()
    {
        for (auto item : dic)
        {
            cout << "Key: " << item.first << " - ";
            for (auto w : item.second)
                cout << w << " ";
            cout << endl;
        }
    }
    void SaveToFile(const string& filename)
    {
        ofstream fout(filename);
        for (auto item : dic)
        {
            fout << item.first;
            for (auto w : item.second)
                fout << " " << w;
            fout << endl;
        }
        fout.close();
    }
    void LoadFromFile(const string& filename)
    {
        ifstream fin(filename);
        dic.clear();
        string word, translation;
        while (fin >> word)
        {
            list<string> meanings;
            getline(fin, translation);
            string temp = "";
            for (char c : translation)
            {
                if (c == ' ')
                {
                    if (!temp.empty())
                    {
                        meanings.push_back(temp);
                        temp = "";
                    }
                }
                else temp += c;
            }
            if (!temp.empty())
                meanings.push_back(temp);
            dic[word] = meanings;
        }
        fin.close();
    }
};

int main()
{
    Dictionary d;
    int choice;
    string word, trans;
    do
    {
        cout << "1 - Add word" << endl;
        cout << "2 - Find word" << endl;
        cout << "3 - Add translation" << endl;
        cout << "4 - Remove word" << endl;
        cout << "5 - Show all" << endl;
        cout << "6 - Save to file" << endl;
        cout << "7 - Load from file" << endl;
        cout << "0 - Exit" << endl;
        cout << "Choice : ";
        cin >> choice;
        switch (choice)
        {
        case 1:
        {
            cout << "Enter word : ";
            cin >> word;
            list<string> meanings;
            int n;
            cout << "How many translations : ";
            cin >> n;
            for (int i = 0; i < n; i++)
            {
                cin >> trans;
                meanings.push_back(trans);
            }
            d.AddWord(word, meanings);
            break;
        }
        case 2:
            cout << "Enter word : ";
            cin >> word;
            d.FindWord(word);
            break;
        case 3:
            cout << "Enter word : ";
            cin >> word;
            cout << "Enter translation : ";
            cin >> trans;
            d.AddTranslation(word, trans);
            break;
        case 4:
            cout << "Enter word : ";
            cin >> word;
            d.RemoveWord(word);
            break;
        case 5:
            d.ShowAll();
            break;
        case 6:
            d.SaveToFile("dict.txt");
            break;
        case 7:
            d.LoadFromFile("dict.txt");
            break;
        }
    } while (choice != 0);
}
