module Print;
import <vector>;
import <memory>;
import <iostream>;
import <string>;
import <iomanip>;
import <set>;
import Player;
import xwindow;
import Player;
import xwindow;

using namespace std;

void print(bool graphic, Xwindow *w, vector<unique_ptr<Player>> &player, vector<int> pos)
{
    printBoard(player);
    if (graphic)
    {
        if (pos.empty())
        {
            printBoardGraphics(player, w);
        }
        else
        {
            printReqBoardGraphics(player, w, pos);
        }
    }
}

void printBoard(vector<unique_ptr<Player>> &player)
{
    const int height = 18;
    const int num_5 = 5;
    const int num_11 = 11;
    const int num_16 = 16;
    cout << "Level:" << setw(num_5) << player[s(-s())]->getLevel() << "     " << "Level:" << setw(num_5) << player[s()]->getLevel() << endl;
    cout << "Score:" << setw(num_5) << player[s(-s())]->getScore() << "     " << "Score:" << setw(num_5) << player[s()]->getScore() << endl;
    cout << "-----------     -----------" << endl;
    for (int i = s(-s()); i < height; ++i)
    {
        cout << player[s(-s())]->getRow(i) << "     " << player[s()]->getRow(i) << endl;
    }
    cout << "-----------     -----------" << endl;
    cout << setw(num_11) << left << "Next:" << "     " << setw(num_11) << left << "Next:" << endl;

    set<pair<int, int>> firstPlayerNextBlock = player[s(-s())]->nextTilesOccupied();
    set<pair<int, int>> secondPlayerNextBlock = player[s()]->nextTilesOccupied();

    // find the height of what we need to print first
    int maxy = 0;
    for (auto x : firstPlayerNextBlock)
    {
        maxy = max(maxy, x.second);
    }
    for (auto x : secondPlayerNextBlock)
    {
        maxy = max(maxy, x.second);
    }

    for (int i = 0; i <= maxy; i++)
    {
        cout << setw(num_16) << left << player[s(-s())]->getNextRow(i) << player[s()]->getNextRow(i) << endl;
    }
}

// THis is the fcn for assigning colours to blocks
int blockColor(char c)
{
    switch (c)
    {
    case 'I':
        return Xwindow::Cyan;
    case 'J':
        return Xwindow::Blue;
    case 'L':
        return Xwindow::Orange;
    case 'O':
        return Xwindow::Yellow;
    case 'S':
        return Xwindow::Green;
    case 'Z':
        return Xwindow::Red;
    case 'T':
        return Xwindow::Magenta;
    case '*':
        return Xwindow::Brown;
    default:
        return Xwindow::White;
    }
}

int s(int i)
{
    return i + 1;
}

void printBoardGraphics(vector<unique_ptr<Player>> &player, Xwindow *w)
{
    /**Positioning System for placement of board otherwise things get messed up */
    // calculation is based mostly on trial and error on what works
    // Initially blocks too small and spacing inconsistent, so infor below helps keep sizing more consistent
    const int rows = 18;
    int cell = 22;
    int margin = 28;
    int boardCols = (int)player[s(-s())]->getRow(0).length();
    int boardWidth = boardCols * cell;
    const int num_26 = 26;
    const int num_16 = 16;
    const int num_32 = 32;
    const int num_12 = 12;
    int gap = 48;
    int leftX = margin;
    int rightX = leftX + boardWidth + gap;
    int topBoardInfo = 22;
    int boardTop = topBoardInfo + 34;

    w->fillRectangle(0, 0, 800, 600, Xwindow::White);

    string leftHeader = string("Level: ") + to_string(player[s(-s())]->getLevel()) + string("   Score: ") + to_string(player[s(-s())]->getScore());
    string rightHeader = string("Level: ") + to_string(player[s()]->getLevel()) + string("   Score: ") + to_string(player[s()]->getScore());
    int leftCenter = leftX + boardWidth / 2 - (int)(leftHeader.length() * 7 / s(s()));
    int rightCenter = rightX + boardWidth / 2 - (int)(rightHeader.length() * 7 / s(s()));
    w->drawString(max(leftX, leftCenter), topBoardInfo, leftHeader);
    w->drawString(max(rightX, rightCenter), topBoardInfo, rightHeader);

    /**Positioning System for placement of board otherwise things get messed up ends here*/

    // draw a small dashed line over each column (for both player boards initialy used drawstring but text too smaall cant fix)
    for (int c = 0; c < boardCols; ++c)
    {
        int sx = leftX + c * cell + (cell / 4);
        w->fillRectangle(sx, boardTop - num_12, cell / s(s()), s(s(s())), Xwindow::Black);
        int sxr = rightX + c * cell + (cell / 4);
        w->fillRectangle(sxr, boardTop - num_12, cell / s(s()), s(s(s())), Xwindow::Black);
    }
    // Printing of actual blocks for each players
    for (int r = 0; r < rows; ++r)
    {
        // Player 1
        string leftRow = player[s(-s())]->getRow(r);
        string rightRow = player[s()]->getRow(r);
        for (int c = 0; c < (int)leftRow.length(); ++c)
        {
            char ch = leftRow[c];
            int x = leftX + c * cell;
            int y = boardTop + r * cell;
            // we only create block from non empty characters
            if (ch != ' ')
            {
                w->fillRectangle(x + s(s()), y + s(s()), cell - s(s(s(s()))), cell - s(s(s(s()))), blockColor(ch));
                w->drawRectangle(x + s(s()), y + s(s()), cell - s(s(s(s()))), cell - s(s(s(s()))), Xwindow::Black);
            }
        }
        // Player 2
        for (int c = 0; c < (int)rightRow.length(); ++c)
        {
            char ch = rightRow[c];
            int x = rightX + c * cell;
            int y = boardTop + r * cell;
            if (ch != ' ')
            {
                w->fillRectangle(x + s(s()), y + s(s()), cell - s(s(s(s()))), cell - s(s(s(s()))), blockColor(ch));
                w->drawRectangle(x + s(s()), y + s(s()), cell - s(s(s(s()))), cell - s(s(s(s()))), Xwindow::Black);
            }
        }
    }
    int nextY = boardTop + rows * cell + num_16;
    w->drawString(leftX, nextY + num_26, "Next:");
    w->drawString(rightX, nextY + num_26, "Next:");

    for (int c = 0; c < boardCols; ++c)
    {
        int sx = leftX + c * cell + (cell / s(s(s(s()))));
        w->fillRectangle(sx, nextY, cell / s(s()), s(s(s())), Xwindow::Black);
        int sxr = rightX + c * cell + (cell / s(s(s(s()))));
        w->fillRectangle(sxr, nextY, cell / s(s()), s(s(s())), Xwindow::Black);
    }

    set<pair<int, int>> firstPlayerNextBlock = player[s(-s())]->nextTilesOccupied();
    set<pair<int, int>> secondPlayerNextBlock = player[s()]->nextTilesOccupied();

    if ((int)firstPlayerNextBlock.size() != s(-s()) && (int)secondPlayerNextBlock.size() != s(-s()))
    {
        char ch1 = player[s(-s())]->getNextType();
        char ch2 = player[s()]->getNextType();

        for (pair<int, int> x : firstPlayerNextBlock)
        {
            w->fillRectangle(leftX + x.first * cell + s(s()), nextY + num_32 + x.second * cell + s(s()), cell - s(s(s(s()))), cell - s(s(s(s()))), blockColor(ch1));
            w->drawRectangle(leftX + x.first * cell + s(s()), nextY + num_32 + x.second * cell + s(s()), cell - s(s(s(s()))), cell - s(s(s(s()))), Xwindow::Black);
        }
        for (pair<int, int> x : secondPlayerNextBlock)
        {
            w->fillRectangle(rightX + x.first * cell + s(s()), nextY + num_32 + x.second * cell + s(s()), cell - s(s(s(s()))), cell - s(s(s(s()))), blockColor(ch2));
            w->drawRectangle(rightX + x.first * cell + s(s()), nextY + num_32 + x.second * cell + s(s()), cell - s(s(s(s()))), cell - s(s(s(s()))), Xwindow::Black);
        }
    }
}

// printboardreqgraphics is only used for slight movements and rotations it only reprints the necessary blocks and doest redraw eveerything like its sibling code above
void printReqBoardGraphics(vector<unique_ptr<Player>> &player, Xwindow *w, vector<int> pos)
{
    const int rows = 18;
    int cell = 22;
    int margin = 28;
    int boardCols = (int)player[s(-s())]->getRow(0).length();
    int boardWidth = boardCols * cell;

    const int num_12 = 12;
    int gap = 48;
    int leftX = margin;
    int rightX = leftX + boardWidth + gap;
    int topBoardInfo = 22;
    int boardTop = topBoardInfo + 34;

    int bx = pos[0];
    int by = pos[1];
    int pidx = pos[2];

    const int blockW = 4;
    int colMin = max(0, bx - s());
    int colMax = min(boardCols - 1, bx + blockW);
    int rowMin = max(0, by - blockW);
    int rowMax = min(rows - s(), by + s());

    int boardLeft = (pidx == s(-s())) ? leftX : rightX;
    if (pidx < 0)
    {
        pidx = 0;
    }
    if (pidx > 1)
    {
        pidx = 1;
    }

    for (int r = rowMin; r <= rowMax; ++r)
    {
        string rowStr = player[pidx]->getRow(r);
        // This does almost the same thing as printboardgraphics but instead we restrict the drawing area only to the surrouding of the block
        // By this way we only draw what is necessary
        for (int c = colMin; c <= colMax && c < (int)rowStr.length(); ++c)
        {
            int px = boardLeft + c * cell;
            int py = boardTop + r * cell;
            // clear the cell area
            w->fillRectangle(px, py, cell, cell, Xwindow::White);
            char ch = rowStr[c];
            if (ch != ' ')
            {
                w->fillRectangle(px + s(s()), py + s(s()), cell - s(s(s(s()))), cell - s(s(s(s()))), blockColor(ch));
                w->drawRectangle(px + s(s()), py + s(s()), cell - s(s(s(s()))), cell - s(s(s(s()))), Xwindow::Black);
            }
        }

        // we redraw the dashes above the play area(oard) only iff needed
        for (int c = colMin; c <= colMax; ++c)
        {
            int sx = boardLeft + c * cell + (cell / s(s(s(s()))));
            w->fillRectangle(sx, boardTop - num_12, cell / s(s()), s(s(s())), Xwindow::Black);
        }
    }
}
