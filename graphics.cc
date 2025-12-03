export module Graphics;

import <iostream>;
import xwindow;

using namespace std;

export void graphics()
{
  Xwindow w;

  w.fillRectangle(100, 200, 50, 250, Xwindow::Blue);

  w.drawString(50, 50, "Hello!");

  char c;
  cin >> c;
}
