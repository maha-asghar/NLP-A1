#include <iostream>
#include <unistd.h>

using namespace std;

class Node
{
public:
    char cell;
    Node *next;
    Node *prev;
    Node *down;
    Node *up;
    int index;
    char hiddenCell;
    Node() : cell('.'), next(nullptr), prev(nullptr), down(nullptr), up(nullptr), hiddenCell('.') {}
};

class Game
{
public:
    Node *head;
    Node *tail;
    int level;
    int score;

    Game() : head(nullptr), tail(nullptr),level(1),score(0) {}
    void makeGrid()
    {
        int index1 = 0;
        Node *row = new Node();
        head = row;

        for (int i = 0; i < 8; ++i)
        {
            Node *newRow = row;
            Node *prevRow = NULL;
            if (row->up != NULL)
                prevRow = row->up;

            for (int j = 0; j < 8; ++j)
            {
                if (j == 0 && i == 0)
                {
                    // First node / head node
                    newRow->index = index1++;
                }
                else if (j == 0 && i > 0)
                {
                    // First node of each new row
                    newRow->index = index1++;
                }

                if (j < 7)
                {
                    Node *newCell = new Node();
                    newRow->next = newCell;
                    newCell->prev = newRow;
                    newCell->index = index1++;
                    cout << "Node index: " << newCell->index << endl; // Print the index for the new cell

                    if (prevRow != nullptr)
                    {
                        prevRow = prevRow->next;
                        newCell->up = prevRow;

                        if (newCell->up != nullptr)
                            prevRow->down = newCell;
                    }
                    newRow = newCell;
                }
            }

            if (i < 7)
            {
                row->down = new Node();
                row->down->up = row;
                row = row->down;
            }
        }
    }

    void randomPos()
    {
        int randPLayerPos = rand() % 64;
        int randBombPos;
        int randCoinPos;
        int randKeyPos = rand() % 64;
        int randDoorPos = rand() % 64;

        cout << "PLayer Pos: " << randPLayerPos << endl;
        Node *temp = head;
        bool pPlaced = false;
        while (temp != nullptr && !pPlaced)
        {
            Node *currentCell = temp;
            while (currentCell != nullptr)
            {
                if (currentCell->index == randPLayerPos)
                {
                    currentCell->cell = 'P';
                    cout << "Curr Indx: " << currentCell->index << endl;
                    pPlaced = true;
                    break;
                }
                currentCell = currentCell->next;
            }
            temp = temp->down;
        }

        cout << "Key Pos: " << randKeyPos << endl;
        temp = head;
        bool kPlaced = false;
        while (temp != nullptr && !kPlaced)
        {
            Node *currentCell = temp;
            while (currentCell != nullptr)
            {
                if (currentCell->index == randKeyPos)
                {
                    currentCell->hiddenCell = 'K';
                    kPlaced = true;
                    break;
                }
                currentCell = currentCell->next;
            }
            temp = temp->down;
        }

        cout << "Door Pos: " << randDoorPos << endl;
        temp = head;
        bool dPlaced = false;
        while (temp != nullptr && !dPlaced)
        {
            Node *currentCell = temp;
            while (currentCell != nullptr)
            {
                if (currentCell->index == randDoorPos)
                {
                    currentCell->hiddenCell = 'D';
                    dPlaced = true;
                    break;
                }
                currentCell = currentCell->next;
            }
            temp = temp->down;
        }

        for (int i = 0; i < 3; i++)
        {
            randCoinPos = rand() % 64;
            while (randCoinPos == randPLayerPos)
            {
                randCoinPos = rand() % 64;
            }
            cout << "Coin Pos: " << randCoinPos << endl;

            Node *temp = head;
            bool cPlaced = false;
            while (temp != nullptr && !cPlaced)
            {
                Node *currentCell = temp;
                while (currentCell != nullptr)
                {
                    if (currentCell->index == randCoinPos)
                    {
                        currentCell->cell = 'C';
                        cPlaced = true;
                        break;
                    }
                    currentCell = currentCell->next;
                }
                temp = temp->down;
            }
        }

        for (int i = 0; i < 2; i++)
        {
            randBombPos = rand() % 64;

            while (randBombPos == randPLayerPos || randBombPos == randCoinPos)
            {
                randBombPos = rand() % 64;
            }
            cout << "Bomb Pos: " << randBombPos << endl;

            Node *temp = head;
            bool bPlaced = false;
            while (temp != nullptr && !bPlaced)
            {
                Node *currentCell = temp;
                while (currentCell != nullptr)
                {
                    if (currentCell->index == randBombPos)
                    {
                        currentCell->cell = 'B';
                        bPlaced = true;
                        break;
                    }
                    currentCell = currentCell->next;
                }
                temp = temp->down;
            }
        }
    }

    void movePLayer(char ch)
    {
        Node *temp = head;
        bool isMoved = false;
        while (temp != nullptr)
        {
            Node *currentCell = temp;
            while (currentCell != nullptr && !isMoved)
            {
                if (currentCell->cell == 'P')
                {
                    if (ch == 'w' && currentCell->up != nullptr)
                    {
                        currentCell->cell = '.';           
                        currentCell->up->cell = 'P';
                    }
                    isMoved = true;
                    break;
                }
                currentCell = currentCell->next;
            }
            temp = temp->down;
        }
    }
    void resetGrid()
    {
        Node *row = head;
        for (int i = 0; i < 8; ++i)
        {
            Node *cellCol = row;
            for (int j = 0; j < 8; ++j)
            {
                cellCol->cell = '.';
                cellCol = cellCol->next;
            }
            row = row->down;
        }
    }

    void displayGrid()
    {
        Node *row = head;
        cout << "# # # # # # # # # #\n";

        for (int i = 0; i < 8; ++i)
        {                 // 8 rows
            cout << "# "; // Left boundary
            Node *cell = row;
            for (int j = 0; j < 8; ++j)
            { // 8 columns
                cout << cell->cell << " ";
                cell = cell->next;
            }
            cout << "#\n"; // Right boundary
            row = row->down;
        }
        cout << "# # # # # # # # # #\n";
    }
};

int main()
{
    srand(time(0));
    Game g;
    char input;

    if (g.level == 1)
    {
        cout << "\tMODE EASY\n";
    }
    g.makeGrid();
    g.displayGrid();
    g.randomPos();
    g.displayGrid();
    while(g.score==0)
    {
        cin>>input;
        g.movePLayer(input);
        g.displayGrid(); 
    }
    // while (true)
    // {
    //     g.randomPos();   // Mark a random position with 'P'
    //     g.displayGrid(); // Display the grid after marking

    //     // Pause for 5 seconds
    //     sleep(5);
    //     g.resetGrid();
    // }

    return 0;
}