export module Player;

import <iostream>;
import <string>;
import <vector>;
import <set>;
import <memory>;
import Board;
import Block;

using namespace std;
// should we make some of fields static?
export class Player
{
  unique_ptr<Block> newBlock; // the block that is being dropped 
  unique_ptr<Block> nextBlock;
  Board board;
  int level;
  int score; // needs current and high score. Depends on how you wanna do it we could store it in main(more stressful though)
  bool heavy_mode;
  int autoNumDrop;
  vector<char> block_order;
  int randomness;
  int numBlocks;
  int highscore;
  const int noMove = 0;
  const int singleMove = 1;
  const int width = 11;
  const int height = 18;
  const int initialstartY = 3;
  const int initialstartX = 0;

public:
  Player(int level, vector<char> block_order, bool graphics);

  string getRow(int row);

  char getBlocktype(); // return what block type newBlock is

  vector<vector<int>> tilesOccupied(); // returns what (x,y) tiles newBlock occupies

  char getNextType();

  set<pair<int, int>> nextTilesOccupied();

  string getNextRow(int row);

  void makeHeavy();

  void makeBlind();

  void calculateNumDrop();

  vector<int> left(int t);

  vector<int> right(int t);

  vector<int> down();

  vector<int> clockwise();

  vector<int> counterclockwise();

  void autoDrop();

  void cancelAutoDrop();

  char drop();

  void levelup();

  void leveldown();

  void norandom(vector<char> order); // you already have block order no?

  void random();

  void changeBlockType(char type);

  void restart();

  int getLevel();

  int getScore();

  void createBlock(char x);

  unique_ptr<Block> createBlock(char type, int the_id, int the_posx, int the_posy, char the_rot, int the_level);

  void generateNewBlock(); // returns whether the new block has a collision

  void spawnStarBlock();
};
