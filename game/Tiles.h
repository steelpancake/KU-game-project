#ifndef _TILES_H_
#define _TILES_H_

#include <functional>
#include <iomanip>
#include <list>
#include <map>
#include <string>
#include <vector>

#include "Debug.h"
#include "FileMgr.h"
#include "Sprite.h"
#include "Vector.h"
#include "tinyxml2.h"

#if defined(_MSC_VER)
#pragma warning(disable : 4251)
#endif

class Tile : public CSprite {
  int x, y;
  bool walkable;
  std::string type;
  std::string path;
};

class TileSet {
  int w = 0, h = 0;
  int offset_x = 0, offset_y = 0;
  std::vector<Tile> tiles;

public:
  bool Load(const char *filename);
};

class TileHelper {
public:
  static CFileMgr<TileSet> &GetFileMgr();
};

#endif // _TILES_H_
