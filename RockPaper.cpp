#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <windows.h>
#include <conio.h>
using namespace std;

class RockPaperScissors
{
private:
    int player1Wins;
    int player2Wins;

public:
    RockPaperScissors() : player1Wins(0), player2Wins(0) {}

    char getUserChoiceConcealed(string playerName)
    {
        char choice;
        cout << playerName << ", whats your choice (R - Rock, P - Paper, S - Scissors): ";
        choice = toupper(getch());
        cout << "\n";
        Sleep(500);
        while (choice != 'R' && choice != 'P' && choice != 'S')
        {
            cout << "Invalid input. Please try again.\n";
            cout << playerName << ", whats your choice (R - Rock, P - Paper, S - Scissors): ";
            choice = toupper(getch());
            cout << "\n";
            Sleep(500);
        }
        return choice;
    }

    char getComputerChoice()
    {
        char options[] = {'R', 'P', 'S'};
        return options[rand() % 3];
    }

    string determineWinner(char choice1, char choice2)
    {
        if (choice1 == choice2)
        {
            return "It's a tie!";
        }
        if ((choice1 == 'R' && choice2 == 'S') ||
            (choice1 == 'P' && choice2 == 'R') ||
            (choice1 == 'S' && choice2 == 'P'))
        {
            player1Wins++;
            return "Player 1 wins!";
        }
        player2Wins++;
        return "Player 2 wins!";
    }

    void displayScore() const
    {
        cout << "\nCurrent Score:\n";
        cout << "Player 1 Wins: " << player1Wins << endl;
        cout << "Player 2 Wins: " << player2Wins << endl;
    }

    void playWithPlayer()
    {
        while (true)
        {
            cout << "\n--- Player vs Player ---\n";
            char choice1 = getUserChoiceConcealed("Player 1");
            Sleep(250);
            char choice2 = getUserChoiceConcealed("Player 2");
            Sleep(500);
            cout << "Player 1 chose " << choiceToString(choice1) << endl;

            cout << "Player 2 chose " << choiceToString(choice2) << endl;

            cout << determineWinner(choice1, choice2) << endl;
            displayScore();

            if (checkExit())
            {
                break;
            }
        }
    }

    void playWithComputer()
    {
        while (true)
        {
            cout << "\n--- Player vs Computer ---\n";
            char playerChoice = getUserChoiceConcealed("Player");
            char computerChoice = getComputerChoice();

            cout << "Player chose " << choiceToString(playerChoice) << endl;
            cout << "Computer chose " << choiceToString(computerChoice) << endl;

            cout << determineWinner(playerChoice, computerChoice) << endl;
            displayScore();

            if (checkExit())
            {
                break;
            }
        }
    }

    string choiceToString(char choice) const
    {
        switch (choice)
        {
        case 'R':
            return "Rock";
        case 'P':
            return "Paper";
        case 'S':
            return "Scissor";
        default:
            return "Invalid";
        }
    }

    bool checkExit()
    {
        int input;
        cout << "\nEnter 0 to return to main menu, or 1 to continue: ";
        cin >> input;
        return input == 0;
    }
};

// Main function
int main()
{
    srand(static_cast<unsigned>(time(0)));
    RockPaperScissors game;

    while (true)
    {
        cout << "\n ## Rock Paper Game ##\n";
        cout << "1. Play with Computer\n";
        cout << "2. Play with Another Player\n";
        cout << "0. Exit\n";
        cout << "Whats your choice: ";
        int choice;
        cin >> choice;

        switch (choice)
        {
        case 1:
            game.playWithComputer();
            break;
        case 2:
            game.playWithPlayer();
            break;
        case 0:
            cout << "Thanks for playing! byeee!\n";
            return 0;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}