module Board;

import <iostream>;
import <string>;
import <vector>;
import <algorithm>;
import <set>;
import <utility>;
import <memory>;
import Block;

using namespace std;
 
Board::Board(bool blind = false)
    : board(height, vector<int>(width, -1)),
      blocks(),
      blind(blind),
      dropsSinceCleared(0)
{}

bool Board::occupied(int row, int col, Block *block)
{
    if (row < 0 || row >= height || col < 0 || col >= width)
    {
        cerr << "Block::occupied arguments out of bound" << endl;
        cerr << "row = " << row << endl;
        cerr << "col = " << col << endl;
        return false;
    }
    set<pair<int, int>> blocksoccupied;
    if (block)
    {
        for (auto &tile : block->tilesoccupied())
        {
            blocksoccupied.insert({tile[0], tile[1]});
        }
    }
    if (board[row][col] != -1 || blocksoccupied.count({col, row}))
        return true;
    return false;
}

bool Board::checkCollision(Block *block)
{
    vector<vector<int>> blocksoccupied = block->tilesoccupied();
    for (vector<int> tile : blocksoccupied)
    {
        int x = tile[0];
        int y = tile[1];
        if (x >= this->width || x < 0 || y < 0 || y >= this->height || board[y][x] != -1)
        {
            return true;
        }
    }
    return false;
}

int Board::checkRowClear()
{
    int rowscleared = 0;
    for (int i = 0; i < height; i++)
    {
        bool full = true;
        for (int j = 0; j < width; j++)
        {
            if (board[i][j] == -1)
            {
                full = false;
                break;
            }
        }
        if (full)
        {
            // clear row and add an empty row to the beginning
            rowscleared += 1;
            board.erase(board.begin() + i);
            board.insert(board.begin(), vector<int>(width, -1));
        }
    }
    return rowscleared;
}

void Board::makeBlind()
{
    blind = true;
}

string Board::getRow(int row, Block *block)
{
    if (row < 0 || row >= height)
    {
        cerr << "Block::printRow arguments out of bound" << endl;
        cerr << "row = " << row << endl;
        return "";
    }
    string res = "";
    set<pair<int, int>> blocksoccupied;
    if (block)
    {
        for (auto &tile : block->tilesoccupied())
        {
            blocksoccupied.insert({tile[0], tile[1]});
        }
    }
    for (int i = 0; i < width; i++)
    {
        if (blind && i >= 2 && i <= 8 && row >= 3 && row <= 11)
        {
            // blocked by blind
            res += "?";
        } else if (board[row][i] == -2){
            // is a unit block
            res += '*';
        } else if (board[row][i] != -1)
        {
            // get block type from the blocks array
            res += blocks[board[row][i]]->getType();
        }
        else if (blocksoccupied.count({i, row}))
        {
            res += block->getType();
        }
        else
        {
            res += " ";
        }
    }
    return res;
}

int Board::getDropsSinceCleared() {
    return dropsSinceCleared;
}

int Board::getWidth() {
    return width;
}

vector<int> Board::addblock(unique_ptr<Block> block, int level)
{
    int score = 0;
    Block* lastBlock;
    if (block->getType() != '*'){
        blocks.push_back(move(block));
        lastBlock = blocks.back().get();
    } else{
        lastBlock = block.get();
    }

    // add to board any tiles that the new block is occupying
    vector<vector<int>> blocksoccupied = lastBlock->tilesoccupied();
    for (size_t i = 0; i < blocksoccupied.size(); i++)
    {
        int row = blocksoccupied[i][1];
        int col = blocksoccupied[i][0];
        if (lastBlock->getType() != '*'){
            board[row][col] = lastBlock->getid();
        } else{
            board[row][col] = -2;
        }
    }
    // check which blocks are in the board
    set<int> blocks_present_before;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (board[i][j] != -1 && board[i][j] != -2)
            {
                blocks_present_before.insert(board[i][j]);
            }
        }
    }
    int rowscleared = checkRowClear();
    if (rowscleared > 0){
        score += ((rowscleared + level) * (rowscleared + level));
    }
    // check if there's any blocks that are removed
    set<int> newblockspresent;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (board[i][j] != -1 && board[i][j] != -2)
            {
                newblockspresent.insert(board[i][j]);
            }
        }
    }

    // add score accordingly for any blocks present before but now removed
    for (int blockid : blocks_present_before)
    {
        if (!newblockspresent.count(blockid))
        {
            int blockLevel = blocks[blockid]->getlevel();
            score += ((blockLevel + 1) * (blockLevel + 1));
        }
    }
    blind = false;
    if (rowscleared > 0) dropsSinceCleared = 0;
    else dropsSinceCleared++;
    return {score, rowscleared};
}

void Board::reset()
{
    blocks.clear();
    board = vector<vector<int>>(height, vector<int>(width, -1));
}
