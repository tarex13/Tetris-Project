export module Board;

import <iostream>;
import <string>;
import <vector>;
import <algorithm>;
import <set>;
import <memory>;
import Block;

using namespace std;

export class Board
{
  static const int width = 11;

  static const int height = 18;

  // activeBoard updates every move
  vector<vector<int>> board;

  vector<unique_ptr<Block>> blocks;

  bool blind;

  int dropsSinceCleared;

public:
  // -2 represents *

  // constructor
  Board(bool blind);

  // int occupied(row, col) returns 1 if the block is occupied and 0 otherwise.
  // Precondition: 0 <= row < height, 0 <= col < width
  bool occupied(int row, int col, Block *block);

  // bool checkCollision(Block* block) return true is there a block that collides with the board, false otherwise
  bool checkCollision(Block *block);

  // rowCleared() clears row if the row is fully occupied
  int checkRowClear();

  void makeBlind();

  // printRow(row) returns a string containing the row
  // Precondition: 0 <= row < height
  string getRow(int row, Block *block);

  int getDropsSinceCleared();

  int getWidth();

  vector<int> addblock(unique_ptr<Block> block, int level);

  void reset();
};
