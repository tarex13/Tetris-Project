module Block;

import <iostream>;
import <vector>;
import <string>;

using namespace std;

Block::Block(int id, int posx, int posy, char rotation, int level)
    : id{id}, posx{posx}, posy{posy}, rotation{rotation}, level{level} {}

void Block::move(int x, int y){
    posx += x;
    posy += y;
}

void Block::rotate(int dir){
    for (int i = 0; i < dir; i++)
    {
        if (rotation == 'N')
        {
            rotation = 'E';
        }
        else if (rotation == 'E')
        {
            rotation = 'S';
        }
        else if (rotation == 'S')
        {
            rotation = 'W';
        }
        else
        {
            rotation = 'N';
        }
    }
    for (int i = 0; i < -dir; i++)
    {
        if (rotation == 'N')
        {
            rotation = 'W';
        }
        else if (rotation == 'W')
        {
            rotation = 'S';
        }
        else if (rotation == 'S')
        {
            rotation = 'E';
        }
        else if (rotation == 'E')
        {
            rotation = 'N';
        }
    }
}

int Block::getlevel(){
    return level;
}

int Block::getid()
{
    return id;
}

int Block::getX()
{
    return posx;
}

int Block::getY()
{
    return posy;
}

int Block::getrot()
{
    return rotation;
}

IBlock::IBlock(int id, int x, int y, char rot, int lvl)
    : Block(id, x, y, rot, lvl) {}

char IBlock::getType() const {
    return 'I';
}
vector<vector<int>> IBlock::tilesoccupied() const {
    vector<vector<int>> k;
    if (rotation == 'N' || rotation == 'S'){
        // I
        // I
        // I
        // I
        k.push_back({posx,posy});
        k.push_back({posx,posy-1});
        k.push_back({posx,posy-2});
        k.push_back({posx,posy-3});
    } else if (rotation == 'E' || rotation == 'W'){
        // I I I I
        k.push_back({posx,posy});
        k.push_back({posx+1,posy});
        k.push_back({posx+2,posy});
        k.push_back({posx+3,posy});
    }
    return k;
}

JBlock::JBlock(int id, int x, int y, char rot, int lvl)
    : Block(id, x, y, rot, lvl) {}

char JBlock::getType() const {
    return 'J';
}

vector<vector<int>> JBlock::tilesoccupied() const {
    vector<vector<int>> k;
    if (rotation == 'N'){
        // J
        // JJJ
        k.push_back({posx,posy});
        k.push_back({posx+1,posy});
        k.push_back({posx+2,posy});
        k.push_back({posx,posy-1});
    } else if (rotation == 'E') {
        // JJ
        // J
        // J
        k.push_back({posx,posy});
        k.push_back({posx,posy-1});
        k.push_back({posx,posy-2});
        k.push_back({posx+1,posy-2});
    } else if (rotation == 'S'){
        // JJJ
        //   J
        k.push_back({posx,posy-1});
        k.push_back({posx+1,posy-1});
        k.push_back({posx+2,posy-1});
        k.push_back({posx+2,posy});
    } else if (rotation == 'W') {
        //  J
        //  J
        // JJ
        k.push_back({posx,posy});
        k.push_back({posx+1,posy});
        k.push_back({posx+1,posy-1});
        k.push_back({posx+1,posy-2});
    }
    return k;
}

LBlock::LBlock(int id, int x, int y, char rot, int lvl)
    : Block(id, x, y, rot, lvl) {}

char LBlock::getType() const {
    return 'L';
}

vector<vector<int>> LBlock::tilesoccupied() const {
    vector<vector<int>> k;
    if (rotation == 'N'){
        //   L
        // LLL
        k.push_back({posx,posy});
        k.push_back({posx+1,posy});
        k.push_back({posx+2,posy});
        k.push_back({posx+2,posy-1});
    } else if (rotation == 'E') {
        // L
        // L
        // LL
        k.push_back({posx,posy});
        k.push_back({posx,posy-1});
        k.push_back({posx,posy-2});
        k.push_back({posx+1,posy});
    } else if (rotation == 'S'){
        // LLL
        // L
        k.push_back({posx,posy});
        k.push_back({posx,posy-1});
        k.push_back({posx+1,posy-1});
        k.push_back({posx+2,posy-1});
    } else if (rotation == 'W') {
        // LL
        //  L
        //  L
        k.push_back({posx+1,posy});
        k.push_back({posx+1,posy-1});
        k.push_back({posx+1,posy-2});
        k.push_back({posx,posy-2});
    }
    return k;
}

OBlock::OBlock(int id, int x, int y, char rot, int lvl)
    : Block(id, x, y, rot, lvl) {}

char OBlock::getType() const {
    return 'O';
}

vector<vector<int>> OBlock::tilesoccupied() const {
    vector<vector<int>> k;
    k.push_back({posx,posy});
    k.push_back({posx,posy-1});
    k.push_back({posx+1,posy});
    k.push_back({posx+1,posy-1});
    return k;
}

SBlock::SBlock(int id, int x, int y, char rot, int lvl)
    : Block(id, x, y, rot, lvl) {}

char SBlock::getType() const {
    return 'S';
}

vector<vector<int>> SBlock::tilesoccupied() const {
    vector<vector<int>> k;
     if (rotation == 'N' || rotation == 'S'){
        //  SS
        // SS
        k.push_back({posx,posy});
        k.push_back({posx+1,posy});
        k.push_back({posx+1,posy-1});
        k.push_back({posx+2,posy-1});
    } else if (rotation == 'E' || rotation == 'W'){
        // S
        // SS
        //  S
        k.push_back({posx+1,posy});
        k.push_back({posx,posy-1});
        k.push_back({posx+1,posy-1});
        k.push_back({posx,posy-2});
    }
    return k;
}

ZBlock::ZBlock(int id, int x, int y, char rot, int lvl)
    : Block(id, x, y, rot, lvl) {}

char ZBlock::getType() const {
    return 'Z';
}

vector<vector<int>> ZBlock::tilesoccupied() const {
    vector<vector<int>> k;
     if (rotation == 'N' || rotation == 'S'){
        // ZZ
        //  ZZ
        k.push_back({posx,posy-1});
        k.push_back({posx+1,posy});
        k.push_back({posx+1,posy-1});
        k.push_back({posx+2,posy});
    } else if (rotation == 'E' || rotation == 'W'){
        //  Z
        // ZZ
        // Z
        k.push_back({posx,posy});
        k.push_back({posx,posy-1});
        k.push_back({posx+1,posy-1});
        k.push_back({posx+1,posy-2});
    }
    return k;
}

TBlock::TBlock(int id, int x, int y, char rot, int lvl)
    : Block(id, x, y, rot, lvl) {}

char TBlock::getType() const {
    return 'T';
}

vector<vector<int>> TBlock::tilesoccupied() const {
    vector<vector<int>> k;
     if (rotation == 'N'){
        // TTT
        //  T
        k.push_back({posx+1,posy});
        k.push_back({posx,posy-1});
        k.push_back({posx+1,posy-1});
        k.push_back({posx+2,posy-1});
    } else if (rotation == 'E'){
        // T
        // TT
        // T
        k.push_back({posx,posy});
        k.push_back({posx,posy-1});
        k.push_back({posx,posy-2});
        k.push_back({posx+1,posy-1});
    } else if (rotation == 'S'){
        //  T
        // TTT
        k.push_back({posx,posy});
        k.push_back({posx+1,posy});
        k.push_back({posx+2,posy});
        k.push_back({posx+1,posy-1});
    } else if (rotation == 'W'){
        //  T
        // TT
        //  T
        k.push_back({posx,posy-1});
        k.push_back({posx+1,posy});
        k.push_back({posx+1,posy-1});
        k.push_back({posx+1,posy-2});
    }
    return k; 
}

UBlock::UBlock(int id, int x, int y, char rot, int lvl)
    : Block(id, x, y, rot, lvl) {}

char UBlock::getType() const {
    return '*';
}

vector<vector<int>> UBlock::tilesoccupied() const {
    return {{posx, posy}};
}
