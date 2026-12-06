
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <windows.h>
#include <cctype>

using namespace std;

const int LANES = 8;
const int HEIGHT = 10;
const char KEYS[LANES] = {'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K'};

int main()
{
    char board[HEIGHT][LANES];
    for (int r = 0; r < HEIGHT; r++)
    {
        for (int c = 0; c < LANES; c++)
        {
            board[r][c] = ' ';
        }
    }

    srand(time(0));

    int hits = 0;
    int wrong = 0;
    int missed = 0;
    unsigned long long lastSpawn = GetTickCount();
    unsigned long long lastFall = GetTickCount();

    while (true)
    {
        if (_kbhit())
        {
            char key = toupper(_getch());

            if (key == 'Z')
            {
                break;
            }

            bool found = false;

            for (int c = 0; c < LANES; c++)
            {
                if (key == KEYS[c])
                {
                    found = true;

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
                    }
                    break;
                }
            }

            if (!found)
            {
                wrong++;
            }
        }

        unsigned long long currentTime = GetTickCount();

        if (currentTime - lastSpawn >= 1000)
        {
            int lane = rand() % LANES;

            if (board[0][lane] == ' ')
            {
                board[0][lane] = KEYS[lane];
            }
            lastSpawn = currentTime;
        }

        if (currentTime - lastFall >= 500)
        {
            for (int c = 0; c < LANES; c++)
            {
                if (board[HEIGHT - 1][c] != ' ')
                {
                    missed++;
                    board[HEIGHT - 1][c] = ' ';
                }
            }

            for (int r = HEIGHT - 1; r > 0; r--)
            {
                for (int c = 0; c < LANES; c++)
                {
                    board[r][c] = board[r - 1][c];
                }
            }

            for (int c = 0; c < LANES; c++)
            {
                board[0][c] = ' ';
            }
            lastFall = currentTime;
        }

        system("cls");

        cout << "HOME-ROW TYPING TILES\n";

        for (int c = 0; c < LANES; c++)
        {
            cout << "   " << KEYS[c];
        }
        cout << "\n";

        for (int r = 0; r < HEIGHT; r++)
        {
            for (int c = 0; c < LANES; c++)
            {
                cout << " | " << board[r][c];
            }
            cout << " |\n";
        }
        cout << "\nHits: " << hits;
        cout << " Wrong: " << wrong;
        cout << " Missed: " << missed;
        cout << "\nPress Z to quit";
        Sleep(20);
    }
    return 0;
}


