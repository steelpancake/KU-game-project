#ifndef _TILES_H_
#define _TILES_H_

#include <cstring>
#include <functional>
#include <iomanip>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Debug.h"
#include "FileMgr.h"
#include "Sprite.h"
#include "Vector.h"
#include "micropather/micropather.h"
#include "tinyxml2.h"

#if defined(_MSC_VER)
#pragma warning(disable : 4251)
#endif

static bool ParseCsvGids(const std::string &raw, size_t expected,
                         std::vector<uint32_t> &out);

class Tile : public CSprite {
public:
  using CSprite::CSprite;
  bool walkable = false;
  std::string type = "";
  std::string path = "";

  bool SetProps(tinyxml2::XMLElement *e);
  void CopyProps(Tile *them);
};

class TileContainer {
public:
  int tw = 0, th = 0;
  std::string m_filename;
  tinyxml2::XMLElement *root;

  bool Load(const char *filename);
  CVector Offset() const { return CVector(tw * 0.5f, th * 0.5f); }
};

class TileSet : public TileContainer {
public:
  std::vector<Tile *> tiles;
  bool is_map = false;
  int tilecount = 0;
  int columns = 0;
  std::string img_source;

  bool Load(const char *filename);
};

class TileMap : public TileContainer, public micropather::Graph {
public:
  int w = 0, h = 0;
  CVectorI offset = CVectorI(0, 0);
  std::vector<TileSet *> tilesets;
  std::vector<uint32_t> first_gids;
  std::vector<std::vector<std::unique_ptr<Tile>>> layers;
  std::vector<std::vector<uint32_t>> layer_gids;

  std::unique_ptr<micropather::MicroPather> pather;

  TileSet *TileSetFromGid(uint32_t gid, uint32_t *first_gid);

  bool Load(const char *filename);
  bool LoadTileSets();
  bool LoadLayers();
  bool LoadSingleLayer(tinyxml2::XMLElement *layer);
  bool GenerateLayerTiles();
  bool GenerateSingleLayerTiles(std::vector<uint32_t> gids);

  void Draw(CGraphics *g);
  void Update(uint32_t t);

  void StateToXY(void *state, int *x, int *y);
  void *XYToState(int x, int y);
  CVector CellOrigin(int x, int y) const;
  bool WorldToCell(const CVector &pos, int *x, int *y) const;
  bool IsWalkable(int x, int y) const;
  float LeastCostEstimate(void *stateStart, void *stateEnd) override;
  void AdjacentCost(void *state,
                    MP_VECTOR<micropather::StateCost> *adjacent) override;
  void PrintStateInfo(void *state) override;
  bool FindPath(int sx, int sy, int ex, int ey,
                std::vector<std::pair<int, int>> *out);

  bool IsBlockingCell(int x, int y) const;
  bool RayCast(const CVector &from, const CVector &to) const;
};

class TileHelper {
public:
  static CFileMgr<TileSet> &GetTSFileMgr();
  static CFileMgr<TileMap> &GetTMFileMgr();
};

class TileMapVisualizer {
public:
  explicit TileMapVisualizer(const TileMap *map) : m_map(map) {}

  void SetPath(const std::vector<std::pair<int, int>> &path) { m_path = path; }
  void Clear() { m_path.clear(); }
  void SetVisible(bool visible) { m_visible = visible; }

  // Draws one dot per path cell. Call after map->Draw(g).
  void Draw(CGraphics *g) const;

  // World position of the center of gfc cell (x, y).
  CVector TileCenter(int x, int y) const;

private:
  const TileMap *m_map;
  std::vector<std::pair<int, int>> m_path;
  bool m_visible = true;
  float m_dot_size = 6.0f;
};

#endif // _TILES_H_
