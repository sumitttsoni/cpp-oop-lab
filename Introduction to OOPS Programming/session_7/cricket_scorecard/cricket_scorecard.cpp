#include<iostream>
#include<fstream>
#include<string>
using namespace std;

const int MAX = 20;

class Match
{
public:
    string team_a;
    string team_b;
    int runs_a;
    int runs_b;
};

void write_matches()
{
    Match data[] = {
        {"Lions", "Sharks", 182, 175},
        {"Tigers", "Eagles", 140, 140},
        {"Wolves", "Panthers", 201, 198},
        {"Hawks", "Bears", 155, 149},
        {"Cobras", "Falcons", 180, 173},
        {"Royals", "Knights", 210, 205}
    };
    int n = sizeof(data) / sizeof(data[0]);

    ofstream file("matches.txt");
    if(!file.is_open())
    {
        cout << "Cannot open matches.txt" << endl;
        return;
    }

    for(int i = 0; i < n; i++)
    {
        file << data[i].team_a << " " << data[i].runs_a << " "
             << data[i].team_b << " " << data[i].runs_b << endl;
    }
    file.close();
}

int load_matches(Match m[])
{
    ifstream file("matches.txt");
    if(!file.is_open())
        return 0;

    int count = 0;
    while(count < MAX && file >> m[count].team_a >> m[count].runs_a
                              >> m[count].team_b >> m[count].runs_b)
    {
        count++;
    }
    return count;
}

void show_scorecard()
{
    Match m[MAX];
    int count = load_matches(m);

    if(count == 0)
    {
        cout << "No matches saved yet" << endl;
        return;
    }

    cout << "Matches read: " << count << endl;
    for(int i = 0; i < count; i++)
    {
        if(m[i].runs_a > m[i].runs_b)
            cout << m[i].team_a << " " << m[i].runs_a << " beat "
                 << m[i].team_b << " " << m[i].runs_b << endl;
        else if(m[i].runs_b > m[i].runs_a)
            cout << m[i].team_b << " " << m[i].runs_b << " beat "
                 << m[i].team_a << " " << m[i].runs_a << endl;
        else
            cout << m[i].team_a << " " << m[i].runs_a << " tied with "
                 << m[i].team_b << " " << m[i].runs_b << endl;
    }
}

void add_match()
{
    Match x;
    cout << "Team A (one word): ";
    cin >> x.team_a;
    cout << "Runs of Team A: ";
    cin >> x.runs_a;
    cout << "Team B (one word): ";
    cin >> x.team_b;
    cout << "Runs of Team B: ";
    cin >> x.runs_b;

    ofstream file("matches.txt", ios::app);
    if(!file.is_open())
    {
        cout << "Cannot open matches.txt" << endl;
        return;
    }

    file << x.team_a << " " << x.runs_a << " "
         << x.team_b << " " << x.runs_b << endl;
    file.close();
    cout << "Match added" << endl;
}

void show_highest()
{
    Match m[MAX];
    int count = load_matches(m);

    if(count == 0)
    {
        cout << "No matches saved yet" << endl;
        return;
    }

    string best_team = m[0].team_a;
    int best_runs = m[0].runs_a;

    for(int i = 0; i < count; i++)
    {
        if(m[i].runs_a > best_runs)
        {
            best_runs = m[i].runs_a;
            best_team = m[i].team_a;
        }
        if(m[i].runs_b > best_runs)
        {
            best_runs = m[i].runs_b;
            best_team = m[i].team_b;
        }
    }

    cout << "Highest innings: " << best_team << " " << best_runs << endl;
}

int main()
{
    int choice;

    do
    {
        cout << "\n1 Show scorecard" << endl;
        cout << "2 Add match" << endl;
        cout << "3 Highest score" << endl;
        cout << "4 Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if(choice == 1)
            show_scorecard();
        else if(choice == 2)
            add_match();
        else if(choice == 3)
            show_highest();
        else if(choice != 4)
            cout << "Invalid choice!" << endl;

    } while(choice != 4);

    return 0;
}