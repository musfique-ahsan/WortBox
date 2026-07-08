#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;


class Translation {
protected:
    string german;
    string english;

public:
    Translation(string ger, string eng) {
        german = ger;
        english = eng;
    }

    string getGerman() { return german; }
    string getEnglish() { return english; }
};


class Word : public Translation {
private:
    string germanSentence;
    string englishSentence;
    bool learned;

public:
    Word(string gerWord, string engWord, string gerSen, string engSen)
        : Translation(gerWord, engWord)
    {
        germanSentence = gerSen;
        englishSentence = engSen;
        learned = false;
    }

    void show() {
        cout << "\nGerman Word      : " << german << endl;
        cout << "English Word     : " << english << endl;
        cout << "German Sentence  : " << germanSentence << endl;
        cout << "English Sentence : " << englishSentence << endl;
        cout << "Learned          : " << (learned ? "Yes\n" : "No\n");
    }

    bool isLearned() { return learned; }
    void markLearned() { learned = true; }
};

int main()
{
    vector<Word> words;
    int option;

    do
    {
        cout << "\n========== WORTBOX ==========\n";
        cout << "1. Add Word\n";
        cout << "2. Learn Words\n";
        cout << "3. Search Word\n";
        cout << "4. Show All Words\n";
        cout << "5. Exit\n";

        cout << "\nChoose: ";
        cin >> option;
        cin.ignore();

        switch (option)
        {
        case 1:
        {
            string germanWord, englishWord, germanSentence, englishSentence;

            do {
                cout << "\nGerman Word: ";
                getline(cin, germanWord);
            } while (germanWord.empty());

            do {
                cout << "English Translation: ";
                getline(cin, englishWord);
            } while (englishWord.empty());

            do {
                cout << "German Sentence: ";
                getline(cin, germanSentence);
            } while (germanSentence.empty());

            do {
                cout << "English Translation of Sentence: ";
                getline(cin, englishSentence);
            } while (englishSentence.empty());

            words.push_back(Word(germanWord, englishWord, germanSentence, englishSentence));

            cout << "\nWord added successfully!\n";
            break;
        }

        case 2:
        {
            if (words.empty())
            {
                cout << "\nNo words available. Please add some words first.\n";
                break;
            }

            cout << "\n--- Starting Learning Session ---\n";


            for (int i = 0; i < words.size(); i++)
            {
                cout << "\n--- Learning Word " << (i + 1) << " of " << words.size() << " ---";
                words[i].show();

                cout << "\n1. Mark as Learned and go to Next\n";
                cout << "2. Skip and go to Next\n";
                cout << "3. Back to Main Menu\n";

                int choice;
                cout << "Choice: ";
                cin >> choice;
                cin.ignore();

                if (choice == 1)
                {
                    words[i].markLearned();
                    cout << ">>> Word marked as learned!\n";
                }
                else if (choice == 3)
                {
                    break;
                }

            }

            cout << "\n*** Learning session ended! Returning to menu... ***\n";
            break;
        }

            case 3:
        {
            try {
                if (words.empty()) {
                    throw runtime_error("\n[Error] The WortBox is empty. Cannot search!");
                }

                string search;
                cout << "\nSearch (German or English Word): ";
                getline(cin, search);

                bool found = false;
                for (int i = 0; i < words.size(); i++)
                {
                    if (words[i].getGerman() == search || words[i].getEnglish() == search)
                    {
                        words[i].show();
                        found = true;
                        break; // <-- ADD THIS: Stops the loop once a match is found
                    }
                }

                if (!found) {
                    throw runtime_error("\n[Error: 404] Word not found!");
                }
            } catch (const runtime_error& e) {
                cout << e.what() << "\n";
            }
            break;
        }

        case 4:
        {
            if (words.empty())
            {
                cout << "\nNo words stored.\n";
                break;
            }

            for (int i = 0; i < words.size(); i++)
            {
                cout << "\nWord " << i + 1 << endl;
                words[i].show();
            }
            break;
        }

        case 5:
            cout << "\nGoodbye!\n";
            break;

        default:
            cout << "\nInvalid option, Please choose from 1-5.\n";
        }

    } while (option != 5);

    return 0;
}