#include <iostream>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <windows.h>
#include <cctype>
#include <iomanip>
#include <fstream>

using namespace std;

const int LANES = 8;
const int HEIGHT = 10;
const char KEYS[LANES] = {'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K'};

void saveScore(int score)
{
    int scores[5];
    int count = 0;
    int oldScore;

    ifstream inFile("highscores.txt");

    while (inFile >> oldScore && count < 5)
    {
        if (oldScore >= 0)
        {
            scores[count] = oldScore;
            count++;
        }
    }

    inFile.close();

    if (count < 5)
    {
        scores[count] = score;
        count++;
    }
    else if (score > scores[4])
    {
        scores[4] = score;
    }

    for (int i = 0; i < count; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (scores[j] > scores[i])
            {
                int temp = scores[i];
                scores[i] = scores[j];
                scores[j] = temp;
            }
        }
    }

    ofstream outFile("highscores.txt");

    for (int i = 0; i < count; i++)
        outFile << scores[i] << endl;

    outFile.close();
}

void showScores()
{
    system("cls");

    int score;
    int count = 0;

    ifstream file("highscores.txt");

    cout << "========== HIGH SCORES ==========\n\n";

    if (!file)
    {
        cout << "No scores available yet.\n";
    }
    else
    {
        while (file >> score && count < 5)
        {
            if (score >= 0)
            {
                count++;
                cout << count << ". " << score << " points\n";
            }
        }

        if (count == 0)
            cout << "No valid scores available.\n";
    }

    file.close();

    cout << "\nPress any key to return...";
    getch();
}

void difficulty(int &fallSpeed, int &spawnSpeed)
{
    system("cls");

    cout << "========== DIFFICULTY ==========\n\n";
    cout << "1. Easy\n";
    cout << "2. Normal\n";
    cout << "3. Hard\n";

    cout << "\nChoose difficulty: ";

    char choice = getch();

    if (choice == '1')
    {
        fallSpeed = 700;
        spawnSpeed = 1500;
    }
    else if (choice == '2')
    {
        fallSpeed = 500;
        spawnSpeed = 1000;
    }
    else if (choice == '3')
    {
        fallSpeed = 250;
        spawnSpeed = 650;
    }
}

void playGame(int fallSpeed, int spawnSpeed)
{
    char board[HEIGHT][LANES];

    for (int r = 0; r < HEIGHT; r++)
    {
        for (int c = 0; c < LANES; c++)
            board[r][c] = ' ';
    }

    int hits = 0;
    int wrong = 0;
    int missed = 0;

    int score = 0;
    int combo = 0;
    int bestCombo = 0;

    system("cls");

    cout << "HOME-ROW TYPING TILES\n\n";
    cout << "Press any key to start (Z to return)...";

    if (toupper(getch()) == 'Z') {
        return;
    }

    system("cls");

    unsigned long long startTime = GetTickCount();
    unsigned long long lastSpawn = GetTickCount() - spawnSpeed;
    unsigned long long lastFall = GetTickCount();

    while (missed < 10)
    {
        if (kbhit())
        {
            char key = toupper(getch());

            if (key == 'Z')
                break;

            if (key == 'P')
            {
                system("cls");

                cout << "GAME PAUSED\n";
                cout << "Press P to resume or Z to quit.";

                unsigned long long pauseStart = GetTickCount();

                char pauseKey;

                do
                {
                    pauseKey = toupper(_getch());
                }
                while (pauseKey != 'P' && pauseKey != 'Z');

                unsigned long long pauseTime =
                    GetTickCount() - pauseStart;

                startTime += pauseTime;
                lastFall += pauseTime;
                lastSpawn += pauseTime;

                if (pauseKey == 'Z')
                    break;
            }
            else
            {
                bool correct = false;

                for (int c = 0; c < LANES; c++)
                {
                    if (key == KEYS[c])
                    {
                        int lowestRow = -1;

                        for (int r = HEIGHT - 1; r >= 0; r--)
                        {
                            if (board[r][c] != ' ')
                            {
                                lowestRow = r;
                                break;
                            }
                        }

                        if (lowestRow != -1)
                        {
                            board[lowestRow][c] = ' ';
                            hits++;
                            correct = true;

                            int multiplier = 1 + combo / 10;
                            score += 10 * multiplier;

                            combo++;

                            if (combo > bestCombo)
                                bestCombo = combo;
                        }

                        break;
                    }
                }

                if (!correct)
                {
                    wrong++;
                    combo = 0;
                }
            }
        }

        unsigned long long now = GetTickCount();

        int elapsed = (now - startTime) / 1000;
        int speedLevel = elapsed / 15 + 1;

        int currentFall = fallSpeed - (speedLevel - 1) * 30;
        int currentSpawn = spawnSpeed - (speedLevel - 1) * 50;

        if (currentFall < 150)
            currentFall = 150;

        if (currentSpawn < 300)
            currentSpawn = 300;

        if (now - lastSpawn >= currentSpawn)
        {
            int lane = rand() % LANES;

            if (board[0][lane] == ' ')
                board[0][lane] = KEYS[lane];

            lastSpawn = now;
        }

        if (now - lastFall >= currentFall)
        {
            for (int c = 0; c < LANES; c++)
            {
                if (board[HEIGHT - 1][c] != ' ')
                {
                    missed++;
                    combo = 0;
                    board[HEIGHT - 1][c] = ' ';
                }
            }

            if (missed >= 10)
                break;

            for (int r = HEIGHT - 1; r > 0; r--)
            {
                for (int c = 0; c < LANES; c++)
                    board[r][c] = board[r - 1][c];
            }

            for (int c = 0; c < LANES; c++)
                board[0][c] = ' ';

            lastFall = now;
        }

        double accuracy = 0;

        if (hits + wrong > 0)
            accuracy = hits * 100.0 / (hits + wrong);

        system("cls");

        cout << "HOME-ROW TYPING TILES\n\n";

        for (int c = 0; c < LANES; c++)
            cout << "   " << KEYS[c];

        cout << "\n";

        for (int r = 0; r < HEIGHT; r++)
        {
            for (int c = 0; c < LANES; c++)
                cout << " | " << board[r][c];

            cout << " |\n";
        }

        cout << "------------------------------- HIT LINE\n";

        cout << "\nScore: " << score;
        cout << "   Hits: " << hits;
        cout << "   Wrong: " << wrong;
        cout << "   Missed: " << missed << "/10";

        cout << "\nCombo: " << combo;
        cout << "   Best Combo: " << bestCombo;

        cout << "\nAccuracy: " << fixed << setprecision(1)
             << accuracy << "%";

        cout << "\nSpeed Level: " << speedLevel;
        cout << "\nP = Pause | Z = Quit";

        Sleep(20);
    }

    unsigned long long endTime = GetTickCount();

    double totalTime = (endTime - startTime) / 1000.0;

    double accuracy = 0;

    if (hits + wrong > 0)
        accuracy = hits * 100.0 / (hits + wrong);

    system("cls");

    cout << "========== GAME OVER ==========\n\n";

    cout << "Score: " << score << endl;
    cout << "Hits: " << hits << endl;
    cout << "Wrong keys: " << wrong << endl;
    cout << "Missed: " << missed << endl;

    cout << "Accuracy: " << fixed << setprecision(1)
         << accuracy << "%" << endl;

    cout << "Best combo: " << bestCombo << endl;
    cout << "Time: " << totalTime << " seconds\n";

    saveScore(score);

    cout << "\nHigh score saved!";
    cout << "\nPress any key to return...";

    getch();
}

int main()
{
    srand(time(0));

    int fallSpeed = 500;
    int spawnSpeed = 1000;

    while (true)
    {
        system("cls");

        cout << "==================================\n";
        cout << "      HOME-ROW TYPING TILES\n";
        cout << "==================================\n\n";

        cout << "1. Play Game\n";
        cout << "2. Difficulty\n";
        cout << "3. High Scores\n";
        cout << "4. Quit\n";

        char choice = _getch();

        if (choice == '1')
            playGame(fallSpeed, spawnSpeed);

        else if (choice == '2')
            difficulty(fallSpeed, spawnSpeed);

        else if (choice == '3')
            showScores();

        else if (choice == '4')
            break;
    }

    system("cls");

    cout << "Thanks for playing!\n";

    return 0;
}


