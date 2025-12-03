module Player;

import <iostream>;
import <string>;
import <vector>;
import <cstdlib>;
import <ctime>;
import <algorithm>;
import <set>;
import <memory>;
import Board;
import Block;
using namespace std;

Player::Player(int level, vector<char> block_order, bool graphics)
    : newBlock(nullptr), board(false), level(level), score(0),
      heavy_mode(false), autoNumDrop(0), block_order(block_order),
      randomness(), numBlocks(0), highscore(0)
{
    // set whether blocks are randomly generated depending on the level
    if (level == 0)
    {
        this->randomness = false;
    }
    else
    {
        this->randomness = true;
    }
    calculateNumDrop();
    // create the newBlock
    generateNewBlock();
    newBlock = createBlock(nextBlock->getType(),nextBlock->getid(),nextBlock->getX(),nextBlock->getY(),nextBlock->getrot(),nextBlock->getlevel()); 
    // create the nextBlock
    generateNewBlock();
}

string Player::getRow(int row)
{
    return board.getRow(row, newBlock.get());
}

char Player::getBlocktype()
{
    return newBlock->getType();
}

vector<vector<int>> Player::tilesOccupied()
{
    return newBlock->tilesoccupied();
}

char Player::getNextType()
{
    return nextBlock->getType();
}

set<pair<int, int>> Player::nextTilesOccupied()
{
    if (!nextBlock)
    {
        return {};
    }
    vector<vector<int>> tiles = nextBlock->tilesoccupied();
    set<pair<int, int>> shiftedTiles;
    int minY = 17;
    // check what the minimum Y is, this is to determine how much we will offset the block by when displaying it
    for (vector<int> &x : tiles)
    {
        minY = min(minY, x[1]);
    }
    for (vector<int> &x : tiles)
    {
        // x[0] - nextBlock->getX() returns the x position if the block is at the left
        // x[1] - minY returns the y position if the block is at the top
        shiftedTiles.insert({x[0] - nextBlock->getX(), x[1] - minY});
    }
    return shiftedTiles;
}

string Player::getNextRow(int row)
{
    set<pair<int, int>> nextBlockOccupied = nextTilesOccupied();
    string r = "";
    for (int j = 0; j < this->width; j++)
    {
        if (nextBlockOccupied.count({j, row}) != 0)
        {
            r += nextBlock->getType();
        }
    }
    return r;
}

// make into heavy mode, it will automatically be unheavy when block is dropped
void Player::makeHeavy()
{
    heavy_mode = true;
    calculateNumDrop();
}

// make into blind mode, it will automatically stop when block is dropped
void Player::makeBlind()
{
    board.makeBlind();
}

void Player::calculateNumDrop()
{
    int res = 0;
    if (heavy_mode)
        res += 2;
    if (level >= 3)
        res += 1;
    autoNumDrop = res;
}

vector<int> Player::left(int t)
{
    newBlock->move(-t, noMove);
    autoDrop();
    if (board.checkCollision(newBlock.get()))
    {
        cancelAutoDrop();
        newBlock->move(t, noMove);
    }
    return {newBlock->getX(), newBlock->getY()};
}

vector<int> Player::right(int t)
{
    newBlock->move(t, noMove);
    autoDrop();
    if (board.checkCollision(newBlock.get()))
    {
        cancelAutoDrop();
        newBlock->move(-t, noMove);
    }
    return {newBlock->getX(), newBlock->getY()};
}

vector<int> Player::down()
{
    newBlock->move(noMove, singleMove);
    if (board.checkCollision(newBlock.get()))
    {
        newBlock->move(noMove, -singleMove);
    }
    return {newBlock->getX(), newBlock->getY()};
}

vector<int> Player::clockwise()
{
    newBlock->rotate(singleMove);
    if (board.checkCollision(newBlock.get()))
    {
        newBlock->rotate(-singleMove);
    }
    return {newBlock->getX(), newBlock->getY()};
}

vector<int> Player::counterclockwise()
{
    newBlock->rotate(-singleMove);
    if (board.checkCollision(newBlock.get()))
    {
        newBlock->rotate(singleMove);
    }
    return {newBlock->getX(), newBlock->getY()};
}

void Player::autoDrop()
{
    newBlock->move(noMove, autoNumDrop);
}

void Player::cancelAutoDrop()
{
    newBlock->move(noMove, -autoNumDrop);
}

// returns 'o' for game over, 's' for special action, and 'd' for default
char Player::drop()
{
    // drop until there is a collision
    while (true)
    {
        newBlock->move(noMove, singleMove);
        // move up if there is
        if (board.checkCollision(newBlock.get()))
        {
            newBlock->move(noMove, -singleMove);
            break;
        }
    }

    // add block data to the board
    vector<int> score_and_rows = board.addblock(move(newBlock), level);
    score += score_and_rows[0];
    highscore = max(highscore, score);
    heavy_mode = false;
    calculateNumDrop();

    newBlock = createBlock(nextBlock->getType(),nextBlock->getid(),nextBlock->getX(),nextBlock->getY(),nextBlock->getrot(),nextBlock->getlevel()); 

    // if there is collision, delete everything and notify game over
    if (board.checkCollision(newBlock.get()))
    {
        newBlock.reset();
        nextBlock.reset();
        return 'o';
    }

    generateNewBlock();

    int k = board.getDropsSinceCleared();
    if (level == 4 && k % 5 == 0 && k > 0)
    {
        spawnStarBlock();
    }

    if (score_and_rows[1] >= 2)
    {
        return 's';
    }
    else
    {
        return 'd';
    }
}

void Player::spawnStarBlock()
{
    int centreCol = (board.getWidth() / 2);

    unique_ptr<Block> star = make_unique<UBlock>(numBlocks, centreCol, 0, 'N', level);
    // drop star until there is a collision
    while (!board.checkCollision(star.get())) {
        star->move(noMove, singleMove);
    }
    star->move(noMove, -singleMove);

    vector<int> result = board.addblock(move(star), level);

    score += result[0];
}

void Player::levelup()
{
    if (level < 4)
    {
        level++;
        calculateNumDrop();
    }
    if (level == 1){
        this->randomness = true;
    }
}

void Player::leveldown()
{
    if (level > 0)
    {
        level--;
        calculateNumDrop();
    }

    if (level == 0)
    {
        this->randomness = false;
    }
}

void Player::norandom(vector<char> order)
{
    this->randomness = false;
    block_order = order;
}

void Player::random()
{
    this->randomness = true;
}

void Player::changeBlockType(char type)
{
    if (type != 'I' && type != 'J' && type != 'L' && type != 'O' && type != 'S' && type != 'Z' && type != 'T')
    {
        return;
    }
    int l = newBlock->getlevel();
    int i = newBlock->getid();
    int x = newBlock->getX();
    int y = newBlock->getY();
    int rot = newBlock->getrot();
    char oldtype = newBlock->getType();
    // create newBlock with new type and same old parameters
    newBlock = createBlock(type, i, x, y, rot, l);
    if (board.checkCollision(newBlock.get()))
    {
        newBlock = createBlock(oldtype, i, x, y, rot, l);
    }
}

void Player::restart()
{
    numBlocks = 0;

    // regenerate newBlock and nextBlock
    generateNewBlock();
    newBlock = createBlock(nextBlock->getType(),nextBlock->getid(),nextBlock->getX(),nextBlock->getY(),nextBlock->getrot(),nextBlock->getlevel()); 
    generateNewBlock();

    // clear board
    board.reset();
    score = 0;
    heavy_mode = false;
    calculateNumDrop();
}

// create block of a specific type
void Player::createBlock(char type)
{
    if (type == 'I')
    {
        nextBlock = make_unique<IBlock>(numBlocks, initialstartX, initialstartY, 'N', level);
    }
    else if (type == 'J')
    {
        nextBlock = make_unique<JBlock>(numBlocks, initialstartX, initialstartY, 'N', level);
    }
    else if (type == 'L')
    {
        nextBlock = make_unique<LBlock>(numBlocks, initialstartX, initialstartY, 'N', level);
    }
    else if (type == 'O')
    {
        nextBlock = make_unique<OBlock>(numBlocks, initialstartX, initialstartY, 'N', level);
    }
    else if (type == 'S')
    {
        nextBlock = make_unique<SBlock>(numBlocks, initialstartX, initialstartY, 'N', level);
    }
    else if (type == 'Z')
    {
        nextBlock = make_unique<ZBlock>(numBlocks, initialstartX, initialstartY, 'N', level);
    }
    else if (type == 'T')
    {
        nextBlock = make_unique<TBlock>(numBlocks, initialstartX, initialstartY, 'N', level);
    }
    numBlocks++;
}

unique_ptr<Block> Player::createBlock(char type, int the_id, int the_posx, int the_posy, char the_rot, int the_level)
{
    if (type == 'I')
    {
        return make_unique<IBlock>(the_id, the_posx, the_posy, the_rot, the_level);
    }
    else if (type == 'J')
    {
        return make_unique<JBlock>(the_id, the_posx, the_posy, the_rot, the_level);
    }
    else if (type == 'L')
    {
        return make_unique<LBlock>(the_id, the_posx, the_posy, the_rot, the_level);
    }
    else if (type == 'O')
    {
        return make_unique<OBlock>(the_id, the_posx, the_posy, the_rot, the_level);
    }
    else if (type == 'S')
    {
        return make_unique<SBlock>(the_id, the_posx, the_posy, the_rot, the_level);
    }
    else if (type == 'Z')
    {
        return make_unique<ZBlock>(the_id, the_posx, the_posy, the_rot, the_level);
    }
    else if (type == 'T')
    {
        return make_unique<TBlock>(the_id, the_posx, the_posy, the_rot, the_level);
    }
    return nullptr;
}

void Player::generateNewBlock()
{
    // level 0 get the generated block from block_order, or it's not random triggered by norandom
    if (level == 0 || randomness == false)
    {
        char k = block_order[0];
        block_order.erase(block_order.begin());
        createBlock(k);
        block_order.push_back(k);
    }
    else
    {
        // randomness is determined by the level
        if (level == 1)
        {
            int pull = rand() % 12;
            if (pull == 0 || pull == 1)
            {
                createBlock('I');
            }
            else if (pull == 2 || pull == 3)
            {
                createBlock('J');
            }
            else if (pull == 4 || pull == 5)
            {
                createBlock('L');
            }
            else if (pull == 6 || pull == 7)
            {
                createBlock('O');
            }
            else if (pull == 8)
            {
                createBlock('S');
            }
            else if (pull == 9)
            {
                createBlock('Z');
            }
            else if (pull == 10 || pull == 11)
            {
                createBlock('T');
            }
        }
        else if (level == 2)
        {
            int pull = rand() % 7;
            if (pull == 0)
            {
                createBlock('I');
            }
            else if (pull == 1)
            {
                createBlock('J');
            }
            else if (pull == 2)
            {
                createBlock('L');
            }
            else if (pull == 3)
            {
                createBlock('O');
            }
            else if (pull == 4)
            {
                createBlock('S');
            }
            else if (pull == 5)
            {
                createBlock('Z');
            }
            else if (pull == 6)
            {
                createBlock('T');
            }
        }
        else if (level == 3 || level == 4)
        {
            int pull = rand() % 9;
            if (pull == 0)
            {
                createBlock('I');
            }
            else if (pull == 1)
            {
                createBlock('J');
            }
            else if (pull == 2)
            {
                createBlock('L');
            }
            else if (pull == 3)
            {
                createBlock('O');
            }
            else if (pull == 4 || pull == 5)
            {
                createBlock('S');
            }
            else if (pull == 6 || pull == 7)
            {
                createBlock('Z');
            }
            else if (pull == 8)
            {
                createBlock('T');
            }
        }
    }
}

int Player::getLevel()
{
    return level;
}

int Player::getScore()
{
    return score;
}
