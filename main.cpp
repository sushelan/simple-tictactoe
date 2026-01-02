#include <iostream>

class TicTacToe
{
private:
    static constexpr int SIZE = 3;
    char board[SIZE][SIZE];
    char currentPlayer;

    void initializeBoard()
    {
        for (int i = 0; i < SIZE; i++)
        {
            for (int j = 0; j < SIZE; j++)
            {
                board[i][j] = ' ';
            }
        }
    }

    void printBoard() const
    {
        for (int i = 0; i < SIZE; i++)
        {
            for (int j = 0; j < SIZE; j++)
            {
                std::cout << " " << board[i][j];
                if (j < SIZE - 1)
                    std::cout << " |";
            }
            std::cout << std::endl;
            if (i < SIZE - 1)
                std::cout << "-----------" << std::endl;
        }
    }

    bool isValidMove(int row, int col) const
    {
        return row >= 0 && row < SIZE &&
               col >= 0 && col < SIZE &&
               board[row][col] == ' ';
    }

    bool checkWin(char player) const
    {
        // rows
        for (int i = 0; i < SIZE; i++)
        {
            if (board[i][0] == player &&
                board[i][1] == player &&
                board[i][2] == player)
                return true;
        }

        // columns
        for (int i = 0; i < SIZE; i++)
        {
            if (board[0][i] == player &&
                board[1][i] == player &&
                board[2][i] == player)
                return true;
        }

        // diagonals
        return (board[0][0] == player &&
                board[1][1] == player &&
                board[2][2] == player) ||
               (board[0][2] == player &&
                board[1][1] == player &&
                board[2][0] == player);
    }

    bool checkDraw() const
    {
        for (int i = 0; i < SIZE; i++)
        {
            for (int j = 0; j < SIZE; j++)
            {
                if (board[i][j] == ' ')
                    return false;
            }
        }
        return true;
    }

    void switchPlayer()
    {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

public:
    TicTacToe() : currentPlayer('X')
    {
        initializeBoard();
    }

    void play()
    {
        printBoard();

        while (true)
        {
            int row, col;
            std::cout << "\nPlayer " << currentPlayer
                      << ", enter your move (row and column): ";
            std::cin >> row >> col;

            if (!isValidMove(row, col))
            {
                std::cout << "Invalid move. Try again.\n";
                continue;
            }

            board[row][col] = currentPlayer;
            printBoard();

            if (checkWin(currentPlayer))
            {
                std::cout << "\nPlayer " << currentPlayer << " wins!\n";
                break;
            }

            if (checkDraw())
            {
                std::cout << "\nIt's a draw!\n";
                break;
            }

            switchPlayer();
        }
    }
};

int main()
{

    TicTacToe game;
    game.play();
    return 0;
}
