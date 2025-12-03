import <sstream>;
import <string>;
import <iostream>;
import xwindow;
import <fstream>;
import <map>;
import <vector>;
import <memory>;
import <cstdlib>;
import <ctime>;
import <algorithm>;
import Graphics;
import Board;
import Print;
import Player;

// working on this

// Still majorly a work in progress
// Need to align with ctors of player

using namespace std;

//! no args for now change as requirement changes
// note that s() represents 1 and s(s()) represents 2 and so on
// not sure what to do with this for now will figure out later, but this is how we handle the inputs
void handleCMD(bool graphicsEnabled, Xwindow *w, vector<unique_ptr<Player>> &players, int seed, bool printCurrent = true, int counter = s(-s()), const vector<string> &v = {})
{
    int playerCounter = counter; // To know which player is playing we use playerCounter%2 and then we know which player to call a new block for, and who to send commands for
    int sequenceCounter = 0;
    const int num_10 = 10;
    map<string, string> commandConversion = {
        {"lef", "left"}, // or maybe check if you can use maps with fcns instead this would be better for calling
        {"ri", "right"},
        {"do", "down"},
        {"dr", "drop"},
        {"cl", "clockwise"},
        {"co", "counterclockwise"},
        {"levelu", "levelup"},
        {"leveld", "leveldown"},
        {"no", "norandom"},
        {"ra", "random"},
        {"se", "sequence"},
        {"re", "restart"},
        // The blocks dont need conversions
    };

    string cmd;
    while ((v.empty() && (cin >> cmd)) || (!v.empty() && (sequenceCounter < (int)v.size())))
    {

        // Testing purpose begin

        if (cmd == "heavy")
        {

            players[playerCounter % s(s())]->makeHeavy();
            print(graphicsEnabled, w, players);
            continue;
        }
        else if (cmd == "blind")
        {
            players[playerCounter % s(s())]->makeBlind();
            print(graphicsEnabled, w, players);
            continue;
        }
        // Testing purpose end

        int prefix;

        if (!v.empty())
        {
            cmd = v[sequenceCounter];
            sequenceCounter++;
        }
        string is(s(), cmd[s(-s())]);
        string js = is + cmd[s()];
        istringstream inp{is};
        istringstream inp2{js};
        string firstChars = "";
        if (!((inp2 >> prefix) || (inp >> prefix)) || prefix < 0)
        {
            prefix = -s();
        } // use -1 since 0 is allowed

        // cout << "Prefix: " << prefix << endl;
        if (prefix == s(-s())) // if prefix is 0 then we dont execute any command but we still print through
        {
            if (printCurrent)
            {
                print(graphicsEnabled, w, players);
            }
            continue;
        }

        firstChars = "";

        if ((int)cmd.length() == s())
        { // check if length is 1
            // Then it is a block command and we do sth with that
            // probably use the changeBlockType Function
            istringstream n{cmd};
            char p;
            n >> p;
            players[playerCounter % s(s())]->changeBlockType(p);
            if (printCurrent)
            {
                print(graphicsEnabled, w, players);
            }
            continue;
        }

        // we do this different from below because the logic for commands(getting only the first two letter) with l is different;
        // below we check if the first character is l if no prefix or if 2nd is l if prefix
        // cout << "<<HI<<" << prefix << endl;
        if ((prefix != -s() && (cmd[s()] == 'l' || cmd[s(s())] == 'l')) || cmd[s(-s())] == 'l')
        {
            // for l's since theres different l commands we iterate over each letter of cmd to
            // see if we can find the shortened accepted form in commandConversion
            // only works for single digit prefix
            for (size_t i = prefix == -s() ? s(-s()) : prefix < num_10 ? s()
                                                                       : s(s());
                 i < cmd.length(); i++)
            {
                firstChars += cmd[i];
                // cout << "firstchars: "<<firstChars;
                // cout << firstChars << "<<HI<<" << endl;
                if ((int)commandConversion.count(firstChars) == s())
                {
                    // if its found then  break and let the if block handle the rest
                    break;
                }
            }
        }
        else
        {
            // The logic below relies on the fact that each command only relies on the first two characters to identify the comman
            firstChars = (prefix == -s()) ? (string(s(), cmd[s(-s())]) + cmd[s()]) : ((prefix < num_10) ? (string(s(), cmd[s()]) + cmd[s(s())]) : (string(s(), cmd[s(s())]) + cmd[s(s(s()))]));
        }

        // if prefix is greater than one then we do send the commands as if it is a sequence unless it is norandom, random, or restart
        // question also included hint but no hint command definition given

        if (prefix > s() && !(firstChars == "no" || firstChars == "ra" || firstChars == "re" || firstChars == "lef" || firstChars == "ri" || firstChars == "dr"))
        {
            vector<string> temp_vec;
            for (int i = s(-s()); i < prefix; i++)
            {
                temp_vec.emplace_back(cmd.substr(s()));
            }
            handleCMD(graphicsEnabled, w, players, seed, false, playerCounter, temp_vec);
            print(graphicsEnabled, w, players);
            continue;
        }
        // prefix is -1 make it 1 now
        prefix = max(1, prefix);
        // not sure if this is the most efficient way yet(could use a lambda fcn in the map but meh)
        // we are calling the right methods for the players
        if (commandConversion[firstChars] == "drop")
        {
            for (int i = 0; i < prefix; i++)
            {
                //  This logic for player counting just uses the fact that there's only two players and uses an even odd logic
                char result = players[playerCounter % s(s())]->drop();
                int actionChoice;
                // drop lets us know if we should trigger a special function request
                if (result == 's')
                {
                    cout << "Congratulations. You earned a special effect!!!" << endl;
                    cout << "1. Blind: Make the opp's blind" << endl;
                    cout << "2. Heavy: Make the opp's blocks heavy" << endl;
                    cout << "3. Force: Change opp's new block" << endl;

                    cout << "Make your choice(Number: 1-3): " << endl;
                    cin >> actionChoice;
                    cout << "\n";
                    if (actionChoice == s(s(s())))
                    {
                        char newBlock;
                        cout << "Choose opp's block:\n";
                        cout << "1. I   2. J    3. L\n";
                        cout << "4. O   5. S    6. Z\n";
                        cout << "7. T" << endl;
                        cout << "Enter Block Type(Uppercase): ";
                        cin >> newBlock;
                        cout << "\n";
                        players[(playerCounter + s()) % s(s())]->changeBlockType(newBlock);
                    }
                    else if (actionChoice == s(s()))
                    {
                        players[(playerCounter + s()) % s(s())]->makeHeavy();
                    }
                    else if (actionChoice == s())
                    {
                        players[(playerCounter + s()) % s(s())]->makeBlind();
                    }
                }
                if (result == 'o')
                {
                    print(graphicsEnabled, w, players);
                    cout << "Game over" << endl;
                    return;
                }
            }
            playerCounter++;
            // so the command becomes commandConversion(firstTwoChars)
        }
        else if (commandConversion[firstChars] == "left")
        {
            // Thsi logic below send the coordinates so print only prints the necessary graphic
            vector<int> ret = players[playerCounter % s(s())]->left(prefix);
            ret.emplace_back(playerCounter % s(s()));
            if (printCurrent)
            {
                // We use regular printing for prefixed movement commands
                if (prefix > s())
                {
                    print(graphicsEnabled, w, players);
                    continue;
                }
                print(graphicsEnabled, w, players, ret);
            }
            continue;
        }
        else if (commandConversion[firstChars] == "right")
        {
            vector<int> ret = players[playerCounter % s(s())]->right(prefix);
            ret.emplace_back(playerCounter % s(s()));
            if (printCurrent)
            {
                if (prefix > s())
                {
                    print(graphicsEnabled, w, players);
                    continue;
                }
                print(graphicsEnabled, w, players, ret);
            }
            continue;
        }
        else if (commandConversion[firstChars] == "counterclockwise")
        {
            vector<int> ret = players[playerCounter % s(s())]->counterclockwise();
            ret.emplace_back(playerCounter % s(s()));
            if (printCurrent)
            {
                print(graphicsEnabled, w, players, ret);
            }
            continue;
        }
        else if (commandConversion[firstChars] == "clockwise")
        {
            vector<int> ret = players[playerCounter % s(s())]->clockwise();
            ret.emplace_back(playerCounter % s(s()));
            if (printCurrent)
            {
                print(graphicsEnabled, w, players, ret);
            }
            continue;
        }
        else if (commandConversion[firstChars] == "down")
        {
            vector<int> ret = players[playerCounter % s(s())]->down();
            ret.emplace_back(playerCounter % s(s()));
            if (printCurrent)
            {
                if (prefix > s())
                {
                    print(graphicsEnabled, w, players);
                    continue;
                }
                print(graphicsEnabled, w, players, ret);
            }
            continue;
        }
        else if (commandConversion[firstChars] == "levelup")
        {
            players[playerCounter % s(s())]->levelup();
        }
        else if (commandConversion[firstChars] == "leveldown")
        {
            players[playerCounter % s(s())]->leveldown();
        }
        else if (commandConversion[firstChars] == "random")
        {
            players[playerCounter % s(s())]->random();
        }
        else if (commandConversion[firstChars] == "norandom")
        {
            vector<char> temp_seq;
            string file;
            char input;
            cin >> file;
            ifstream file_temp{file};
            while (file_temp >> input)
            {
                temp_seq.emplace_back(input);
            }
            players[playerCounter % s(s())]->norandom(temp_seq);
        }
        else if (commandConversion[firstChars] == "sequence")
        {
            vector<string> temp_seq;
            string file;
            string input;
            cin >> file;
            ifstream file_temp{file};
            while (file_temp >> input)
            {
                temp_seq.emplace_back(input);
            }
            handleCMD(graphicsEnabled, w, players, seed, true, counter, temp_seq); // currently no change sequence file but this would be needed for this or sth similar
        }
        else if (commandConversion[firstChars] == "restart")
        {
            srand(seed);
            players[playerCounter % s(s())]->restart();
            players[(playerCounter + 1) % s(s())]->restart();
        }
        // so the command becomes commandConversion(firstTwoChars)
        if (printCurrent)
        {
            print(graphicsEnabled, w, players);
        }
    }
}

int main(int argc, char *argv[])
{

    bool graphicsEnabled = true;
    int seed = -1; // -1 signalling default not sure what seed is yet so need to check if seed can be negative. so the seed is provided to the rnd num generator
    int level = 0;
    string scriptfile1 = "sequence1.txt";
    string scriptfile2 = "sequence2.txt";
    vector<char> seq1;
    vector<char> seq2;
    char input;

    // iteration thru the command line input
    for (int i = s(); i < argc; i++)
    {
        string cmd{argv[i]};
        if (cmd == "-text")
        {
            // Run the program in text-mode only
            // NO graphic is displayed
            graphicsEnabled = false;
        }
        else if (cmd == "-seed")
        {
            istringstream iss{argv[i + s()]};
            // This is safety to ensure user provides an int

            // ./prog -seed 13
            if (!(iss >> seed))
            {
                cout << "Input seed value: ";
                // I could keep iterating until they provide a valid input but not really necessary.
                cin >> seed;
                cout << "\n";
            }
            else
            {
                i++;
            }
        }
        else if (cmd == "-scriptfile1")
        {
            // This is a safety to handle the user not giving a value
            if (argv[i + s()] == nullptr)
            {
                cout << "Input Script File 1: ";
                cin >> scriptfile1;
                cout << "\n";
            }
            else
            {
                scriptfile1 = argv[i + 1];
            }
            i++;
        }
        else if (cmd == "-scriptfile2")
        {
            // This is a safety to handle the user not giving a value
            if (argv[i + s()] == nullptr)
            {
                cout << "Input Script File 2: ";
                cin >> scriptfile2;
                cout << "\n";
            }
            else
            {
                scriptfile2 = argv[i + 1];
            }
            i++;
        }
        else if (cmd == "-startlevel")
        {
            // This is a safety to handle the user not giving a value or giving a non int
            if (argv[i + 1] == nullptr)
            {
                cout << "Input Level: ";
                cin >> level;
                cout << "\n";
            }
            else
            {
                istringstream iss{argv[i + 1]};
                if (!(iss >> level))
                {
                    cout << "Input level value: ";
                    cin >> level;
                    cout << "\n";
                }
                else
                {
                    i++;
                }
            }
        }
    }
    // this is defined down here because changes might occur to scriptfile1 or 2
    ifstream scriptFile_1{scriptfile1};
    ifstream scriptFile_2{scriptfile2};

    // If the file is invalid prompt user for the right file
    if (scriptFile_1.fail())
    {
        cout << "Input Correct File 1: ";
        cin >> scriptfile1;
        cout << "\n";
        // This is how we open the new file given by the user
        scriptFile_1.open(scriptfile1);
    }
    // If the file is invalid prompt user for the right file
    if (scriptFile_2.fail())
    {
        cout << "Input Correct File 2: ";
        cin >> scriptfile2;
        cout << "\n";
        scriptFile_2.open(scriptfile2);
    }
    //! I'll probably need to pass the sequence files forward to board to let it handle it doing it in main might not be the best option
    // NO need i can just make the vector to pass forward

    while (scriptFile_1 >> input)
    {
        seq1.emplace_back(input);
    }
    while (scriptFile_2 >> input)
    {
        seq2.emplace_back(input);
    }

    std::unique_ptr<Xwindow> w; // declared once, in scope for later
    if (graphicsEnabled)
    {
        w = std::make_unique<Xwindow>(); // construct when needed
    } // if false, w remains nullptr

    vector<unique_ptr<Player>> players;
    srand(seed);
    players.push_back(make_unique<Player>(level, seq1, graphics));
    players.push_back(make_unique<Player>(level, seq2, graphics));
    players[s(-s())]->getScore();
    print(graphicsEnabled, w.get(), players);
    handleCMD(graphicsEnabled, w.get(), players, seed); 
}
