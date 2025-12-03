export module Block;

import <iostream>;
import <string>;
import <vector>;

using namespace std;

// rotation characters are N E S W
export class Block
{
protected:
    int id;
    int posx;
    int posy;
    char rotation;
    int level;

public:
    Block(int id, int posx, int posy, char rotation, int level);

    void move(int x, int y);

    void rotate(int dir);

    int getlevel();

    int getid();

    int getX();

    int getY();

    int getrot();

    virtual char getType() const = 0;
    virtual vector<vector<int>> tilesoccupied() const = 0;

    virtual ~Block() {};
};

export class IBlock : public Block
{
public:
    IBlock(int id, int x, int y, char rot, int lvl);
    char getType() const override;
    vector<vector<int>> tilesoccupied() const override;
    ~IBlock() = default;
};

export class JBlock : public Block
{
public:
    JBlock(int id, int x, int y, char rot, int lvl);
    char getType() const override;
    vector<vector<int>> tilesoccupied() const override;
    ~JBlock() = default;
};

export class LBlock : public Block
{
public:
    LBlock(int id, int x, int y, char rot, int lvl);
    char getType() const override;
    vector<vector<int>> tilesoccupied() const override;
    ~LBlock() = default;
};

export class OBlock : public Block
{
public:
    OBlock(int id, int x, int y, char rot, int lvl);
    char getType() const override;
    vector<vector<int>> tilesoccupied() const override;
    ~OBlock() = default;
};

export class SBlock : public Block
{
public:
    SBlock(int id, int x, int y, char rot, int lvl);
    char getType() const override;
    vector<vector<int>> tilesoccupied() const override;
    ~SBlock() = default;
};

export class ZBlock : public Block
{
public:
    ZBlock(int id, int x, int y, char rot, int lvl);
    char getType() const override;
    vector<vector<int>> tilesoccupied() const override;
    ~ZBlock() = default;
};

export class TBlock : public Block
{
public:
    TBlock(int id, int x, int y, char rot, int lvl);
    char getType() const override;
    vector<vector<int>> tilesoccupied() const override;
    ~TBlock() = default;
};

export class UBlock : public Block
{
public:
    UBlock(int id, int x, int y, char rot, int lvl);
    char getType() const override;
    vector<vector<int>> tilesoccupied() const override;
    ~UBlock() = default;
};
