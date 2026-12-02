#ifndef _TILES_H_
#define _TILES_H_

#include <functional>
#include <iomanip>
#include <list>
#include <map>
#include <memory>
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

static bool ParseCsvGids(const std::string &raw, size_t expected,
                         std::vector<uint32_t> &out);

class Tile : public CSprite {
public:
  using CSprite::CSprite;
  bool walkable;
  std::string type;
  std::string path;

  bool SetProps(tinyxml2::XMLElement *e);
  void CopyProps(Tile *them);
};

class TileContainer {
public:
  int tw = 0, th = 0;
  std::string m_filename;
  tinyxml2::XMLElement *root;

  bool Load(const char *filename) {};
};

class TileSet : TileContainer {
public:
  std::vector<Tile *> tiles;
  bool is_map = false;
  int tilecount = 0;
  int columns = 0;
  std::string img_source;

  bool Load(const char *filename);
};

class TileMap : TileContainer {
public:
  int w = 0, h = 0;
  std::vector<TileSet *> tilesets;
  std::vector<uint32_t> first_gids;
  std::vector<std::vector<std::unique_ptr<Tile>>> layers;
  std::vector<std::vector<uint32_t>> layer_gids;

  TileSet *TileSetFromGid(uint32_t gid, uint32_t *first_gid);

  bool Load(const char *filename);
  bool LoadTileSets();
  bool LoadLayers();
  bool LoadSingleLayer(tinyxml2::XMLElement *layer);
  bool GenerateLayerTiles();
  bool GenerateSingleLayerTiles(std::vector<uint32_t> gids);

  void Draw(CGraphics *g);
  void Update(uint32_t t);
};

class TileHelper {
public:
  static CFileMgr<TileSet> &GetTSFileMgr();
  static CFileMgr<TileMap> &GetTMFileMgr();
};

#endif // _TILES_H_
