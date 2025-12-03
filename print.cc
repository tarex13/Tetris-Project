
export module Print;
import xwindow;

import Player;
import <memory>;
import <vector>;

export void print(bool graphics, Xwindow *w, std::vector<std::unique_ptr<Player>> &player, std::vector<int> pos = {});

export void printBoard(std::vector<std::unique_ptr<Player>> &player);

export void printBoardGraphics(std::vector<std::unique_ptr<Player>> &player, Xwindow *w);

export void printReqBoardGraphics(std::vector<std::unique_ptr<Player>> &player, Xwindow *w, std::vector<int> pos);

// successor function just adds 1 utilizing cs245 knowledge
export int s(int i = 0);
