// clang-format off
#include "pch.h"
// clang-format on
#include "Tiles.h"
#include "Debug.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

constexpr float kSqrt2 = 1.41421356f;

//
// CFileMgr
//

CFileMgr<TileSet> &TileHelper::GetTSFileMgr() {
  static CFileMgr<TileSet> mgr(
#if defined(_WIN32)
      "%;%pixel_art\\;.\\;images\\pixel_art\\;game\\images\\pixel_art\\",
#elif defined(__linux__)
      "%;%pixel_art/;./;images/pixel_art/;game/images/pixel_art/",
#endif
      [](std::string filename) -> TileSet * {
        TileSet *t = new TileSet;
        if (!t->Load(filename.c_str())) {
          delete t;
          return nullptr;
        }
        return t;
      },
      [](TileSet *t) { delete t; });
  return mgr;
}

CFileMgr<TileMap> &TileHelper::GetTMFileMgr() {
  static CFileMgr<TileMap> mgr(
#if defined(_WIN32)
      "%;%pixel_art\\;.\\;images\\pixel_art\\;game\\images\\pixel_art\\",
#elif defined(__linux__)
      "%;%pixel_art/;./;images/pixel_art/;game/images/pixel_art/",
#endif
      [](std::string filename) -> TileMap * {
        TileMap *t = new TileMap;
        if (!t->Load(filename.c_str())) {
          delete t;
          return nullptr;
        }
        return t;
      },
      [](TileMap *t) { delete t; });
  return mgr;
}

//
// Helpers
//

static bool ParseCsvGids(const std::string &raw, size_t expected,
                         std::vector<uint32_t> &out) {
  // 1. Keep only digits and commas
  std::string cleaned;
  cleaned.reserve(raw.size());
  std::copy_if(raw.begin(), raw.end(), std::back_inserter(cleaned),
               [](unsigned char c) { return std::isdigit(c) || c == ','; });

  // Split on commas
  out.clear();
  out.reserve(expected);
  std::istringstream ss(cleaned);
  std::string tok;
  while (std::getline(ss, tok, ',')) {
    if (tok.empty())
      continue;
    unsigned long v = std::stoul(tok);
    if (v > UINT32_MAX)
      return false;
    out.push_back(static_cast<uint32_t>(v) & 0x1FFFFFFF); // strip flip flags
  }
  return true;
}

//
// Tile
//

bool Tile::SetProps(tinyxml2::XMLElement *e) {
  {
    // auto l = LOG_DEBUG();
  }
  const char *search_str = "property";
  int i = 0;

  for (tinyxml2::XMLElement *prop = e->FirstChildElement(search_str); prop;
       prop = prop->NextSiblingElement(search_str)) {

    std::string name;
    std::string value;
    const char *val = nullptr;
    if (prop->QueryStringAttribute("name", &val) == tinyxml2::XML_SUCCESS)
      name = val;
    else {
      return false;
    }

    if (prop->QueryStringAttribute("value", &val) == tinyxml2::XML_SUCCESS)
      value = val;
    else {
      return false;
    }

    if (name == "unused") {
    } else if (name == "walkable") {
      if (value == "true")
        walkable = true;
    } else if (name == "type") {
      type = value;
    } else {
    }
    i++;
  }

  return true;
}

void Tile::CopyProps(Tile *them) {
  walkable = them->walkable;
  type = them->type;
}

//
// TileSet
//

bool TileSet::Load(const char *filename) {
  {
    auto l = LOG_DEBUG();
    l << "tileset: " << this << " filename: " << filename;
  }
  m_filename = filename;
  tinyxml2::XMLDocument doc;
  if (doc.LoadFile(filename) != tinyxml2::XML_SUCCESS) {
    auto l = LOG_FATAL();
    l << "Loading tileset " << filename << " failed.";
    return false;
  }

  root = doc.FirstChildElement("tileset");
  if (!root)
    return false;

  // img_source = "../texture2x/*.png"
  const char *val = nullptr;
  tinyxml2::XMLElement *img = root->FirstChildElement("image");
  if (img->QueryStringAttribute("source", &val) == tinyxml2::XML_SUCCESS)
    img_source = val;

  root->QueryIntAttribute("tilewidth", &tw);
  root->QueryIntAttribute("tileheight", &th);
  root->QueryIntAttribute("columns", &columns);
  root->QueryIntAttribute("tilecount", &tilecount);

  // loop over tiles

  const char *search_str = "tile";
  int i = 0;

  for (tinyxml2::XMLElement *tile_xml = root->FirstChildElement(search_str);
       tile_xml; tile_xml = tile_xml->NextSiblingElement(search_str)) {
    int id;
    tile_xml->QueryIntAttribute("id", &id);
    if (id != i)
      break;

    int x_max = columns;
    int y_max = tilecount / columns;
    int x = i % columns;
    int y = i / columns;

    Tile *tile = new Tile(
        x * tw, y * th,
        new CGraphics("pixel_art/maps/" + img_source, x_max, y_max, x, y), 0);

    // get tile properties
    auto prop_xml = tile_xml->FirstChildElement("properties");
    if (!prop_xml)
      return false;
    tile->SetProps(prop_xml);

    tiles.push_back(tile);

    i++;
  }

  // CSprite sprite = CSprite();
  //  tiles.push_back();

  // Per-tile parsing (<tile> elements, columns, image source) goes here.
  return true;
}

//
// TileMap
//

TileSet *TileMap::TileSetFromGid(uint32_t gid, uint32_t *first_gid) {
  if (first_gids.size() <= 0 || tilesets.size() <= 0)
    return nullptr;
  TileSet *ts = nullptr;
  for (uint32_t i = 0; i < first_gids.size(); i++) {
    if (first_gids[i] <= gid) {
      ts = tilesets[i];
      *first_gid = first_gids[i];
    }
  }
  if (ts)
    return ts;
  return nullptr;
}

bool TileMap::Load(const char *filename) {
  {
    auto l = LOG_DEBUG();
    l << "tilemap: " << this << " filename: " << filename;
  }
  // parse xml file
  m_filename = filename;
  tinyxml2::XMLDocument doc;
  if (doc.LoadFile(filename) != tinyxml2::XML_SUCCESS) {
    auto l = LOG_FATAL();
    l << "Loading tilemap " << filename << " failed.";
    return false;
  }

  root = doc.FirstChildElement("map");
  if (!root)
    return false;

  root->QueryIntAttribute("tilewidth", &tw);
  root->QueryIntAttribute("tileheight", &th);
  root->QueryIntAttribute("width", &w);
  root->QueryIntAttribute("height", &h);

  if (!LoadTileSets())
    return false;
  if (!LoadLayers())
    return false;
  if (!GenerateLayerTiles())
    return false;

  return true;
};

bool TileMap::LoadTileSets() {
  {
    auto l = LOG_DEBUG();
  }

  const char *search_str = "tileset";
  int i = 0;

  for (tinyxml2::XMLElement *ts_xml = root->FirstChildElement(search_str);
       ts_xml; ts_xml = ts_xml->NextSiblingElement(search_str)) {
    int first_gid;
    ts_xml->QueryIntAttribute("firstgid", &first_gid);
    first_gids.push_back(first_gid);

    // img_source = "../texture2x/*.png"
    const char *val = nullptr;
    std::string source;
    if (ts_xml->QueryStringAttribute("source", &val) == tinyxml2::XML_SUCCESS)
      source = val;
    else
      return false;
    auto &ts_filemgr = TileHelper::GetTSFileMgr();
    TileSet *ts = ts_filemgr.Load("maps/" + source);
    if (!ts)
      return false;
    tilesets.push_back(ts);
    {
      auto l = LOG_DEBUG();
      l << "tileset loaded successfully";
    }

    i++;
  }
  return true;
}

bool TileMap::LoadLayers() {
  {
    auto l = LOG_DEBUG();
    l << "tilemap: " << this;
  }

  const char *search_str = "layer";
  int i = 0;

  for (tinyxml2::XMLElement *layer = root->FirstChildElement(search_str); layer;
       layer = layer->NextSiblingElement(search_str)) {
    LoadSingleLayer(layer);
    i++;
  }
  return true;
}

bool TileMap::LoadSingleLayer(tinyxml2::XMLElement *layer) {
  {
    auto l = LOG_DEBUG();
    l << "tilemap: " << this;
  }

  const tinyxml2::XMLElement *data = layer->FirstChildElement("data");
  {
    auto l = LOG_DEBUG();
    l << "1";
  }

  const char *encoding = data->Attribute("encoding");
  if (!encoding || std::strcmp(encoding, "csv") != 0)
    return false; // only CSV is handled here

  const char *text = data->GetText();
  std::string text_str = text;
  if (!text)
    return false; // empty <data/>

  std::vector<uint32_t> gids;
  if (!ParseCsvGids(text_str, (w * h), gids))
    return false;
  layer_gids.push_back(gids);
  return true;
};

bool TileMap::GenerateLayerTiles() {
  {
    auto l = LOG_DEBUG();
    l << "tilemap: " << this;
  }

  layers.clear();
  for (std::vector<uint32_t> gids : layer_gids) {
    if (!GenerateSingleLayerTiles(gids))
      return false;
  }
  {
    auto l = LOG_DEBUG();
    l << "FINISH    tilemap:" << this;
  }
  pather = std::make_unique<micropather::MicroPather>(
      this, static_cast<unsigned>(w * h), 8);
  return true;
}

bool TileMap::GenerateSingleLayerTiles(std::vector<uint32_t> gids) {
  {
    auto l = LOG_DEBUG();
    l << "tilemap: " << this;
  }
  std::vector<std::unique_ptr<Tile>> layer(gids.size());

  for (uint32_t i = 0; i < gids.size(); i++) {
    uint32_t gid = gids[i];
    uint32_t first_gid;
    TileSet *ts = TileSetFromGid(gid, &first_gid);
    if (!ts && gid != 0) {
      auto l = LOG_DEBUG();
      l << "tileset doesn't exist";
      return false;
    }

    if (gid == 0) {
      continue;
    }

    auto l = LOG_DEBUG();
    uint32_t ts_index = gid - first_gid;

    l << " ts_index= " << ts_index << std::endl;
    l.flush();

    Tile *src_tile = ts->tiles[ts_index];

    // inside the tileset image
    CVectorI img_max = CVector(ts->columns, ts->tilecount / ts->columns);
    CVectorI img = CVector(ts_index % ts->columns, ts_index / ts->columns);
    // position inside the csv data
    CVectorI data = CVector(i % w, i / w);
    // adjusted to gfc's y flip
    CVector gfc_graph = CVector(img.X(), img_max.X() - img.Y() - 1);
    // actual pixel position
    CVectorI sprite = CVectorI(data.X(), h - data.Y() - 1);
    CVector sprite_pos = sprite * CVectorI(tw, th);

    {
      auto l = LOG_DEBUG();
      l << "creating new tile";
    }

    auto tile = std::make_unique<Tile>(
        sprite_pos.X(), sprite_pos.Y(),
        new CGraphics("pixel_art/maps/" + ts->img_source, (short)img_max.X(),
                      (short)img_max.Y(), (short)gfc_graph.X(),
                      (short)gfc_graph.Y()),
        CColor(0, 0, 0));
    tile->CopyProps(src_tile);
    if (data.Y() < 1000) {
      auto l = LOG_DEBUG();
      l << "X= " << img.X() << " Y= " << img.Y() << std::endl;
      l << "x= " << data.X() << " y= " << data.Y() << std::endl;
      l << "gid= " << gid << " i= " << i << " img_y_max= " << img_max.Y();
      l << "ts= " << &ts;
      layer[sprite.Y() * w + sprite.X()] = std::move((tile));
    }
  }
  layers.push_back(std::move((layer)));
  return true;
}

void TileMap::Draw(CGraphics *g) {
  for (const auto &layer : layers) {
    for (const auto &tile : layer) {
      if (tile) {
        tile->Draw(g);
      }
    }
  }
}

void TileMap::Update(uint32_t t) {
  for (const auto &layer : layers) {
    for (const auto &tile : layer) {
      if (tile)
        tile->Update(t);
    }
  }
}

void TileMap::StateToXY(void *state, int *x, int *y) {
  intptr_t index = reinterpret_cast<intptr_t>(state);
  *x = static_cast<int>(index % w);
  *y = static_cast<int>(index / w);
}

void *TileMap::XYToState(int x, int y) {
  return reinterpret_cast<void *>(static_cast<intptr_t>(y * w + x));
}

float TileMap::LeastCostEstimate(void *stateStart, void *stateEnd) {
  int xStart, yStart, xEnd, yEnd;
  StateToXY(stateStart, &xStart, &yStart);
  StateToXY(stateEnd, &xEnd, &yEnd);

  /* Compute the minimum path cost using distance measurement. It is possible
     to compute the exact minimum path using the fact that you can move only
     on a straight line or on a diagonal, and this will yield a better result.
  */
  int dx = xStart - xEnd;
  int dy = yStart - yEnd;
  return (float)sqrt((double)(dx * dx) + (double)(dy * dy));
}

bool TileMap::IsWalkable(int x, int y) const {
  if (x < 0 || y < 0 || x >= w || y >= h)
    return false;
  if (layer_gids.empty())
    return false;

  const std::vector<uint32_t> &gids = layer_gids[0];
  // gfc y is up, CSV row is down
  int csv_row = h - 1 - y;
  size_t csv_index = static_cast<size_t>(csv_row) * w + x;
  if (csv_index >= gids.size())
    return false;

  return gids[csv_index] != 0;
}

bool TileMap::IsBlockingCell(int x, int y) const {
  if (x < 0 || y < 0 || x >= w || y >= h)
    return true; // the map edge stops bullets

  if (layer_gids.size() < 2)
    return false; // no collision layer, nothing blocks

  const std::vector<uint32_t> &gids = layer_gids[1];
  size_t csv_index = static_cast<size_t>(h - 1 - y) * w + x;
  if (csv_index >= gids.size())
    return true;

  return gids[csv_index] != 0;
}

// Center of cell (x, y) in world space. Tiles are drawn centered here.
CVector TileMap::CellOrigin(int x, int y) const {
  return CVector(static_cast<float>(x * tw), static_cast<float>(y * th));
}

bool TileMap::WorldToCell(const CVector &pos, int *x, int *y) const {
  CVector off = Offset();
  int cx = static_cast<int>(std::floor((pos.X() - off.X()) / tw));
  int cy = static_cast<int>(std::floor((pos.Y() - off.Y()) / th));
  if (cx < 0 || cy < 0 || cx >= w || cy >= h)
    return false;
  *x = cx;
  *y = cy;
  return true;
}

void TileMap::AdjacentCost(void *state,
                           MP_VECTOR<micropather::StateCost> *adjacent) {
  static const int dx[8] = {1, 1, 0, -1, -1, -1, 0, 1};
  static const int dy[8] = {0, 1, 1, 1, 0, -1, -1, -1};
  static const float cost[8] = {1.0f, kSqrt2, 1.0f, kSqrt2,
                                1.0f, kSqrt2, 1.0f, kSqrt2};

  int x, y;
  StateToXY(state, &x, &y);

  for (int i = 0; i < 8; i++) {
    int nx = x + dx[i];
    int ny = y + dy[i];
    if (!IsWalkable(nx, ny))
      continue;

    micropather::StateCost next = {XYToState(nx, ny), cost[i]};
    adjacent->push_back(next);
  }
}

void TileMap::PrintStateInfo(void *state) {
  int x, y;
  StateToXY(state, &x, &y);
  auto l = LOG_DEBUG();
  l << "(" << x << "," << y << ")";
}

bool TileMap::FindPath(int sx, int sy, int ex, int ey,
                       std::vector<std::pair<int, int>> *out) {
  out->clear();
  if (!pather)
    return false;

  MP_VECTOR<void *> states;
  float total_cost = 0.0f;
  int result =
      pather->Solve(XYToState(sx, sy), XYToState(ex, ey), &states, &total_cost);
  if (result != micropather::MicroPather::SOLVED)
    return false;

  for (unsigned i = 0; i < states.size(); i++) {
    int x, y;
    StateToXY(states[i], &x, &y);
    out->emplace_back(x, y);
  }
  return true;
}

bool TileMap::RayCast(const CVector &from, const CVector &to) const {
  float dx = to.X() - from.X();
  float dy = to.Y() - from.Y();
  int steps = static_cast<int>(std::ceil(std::sqrt(dx * dx + dy * dy)));

  for (int i = 0; i <= steps; i++) {
    float t = steps > 0 ? static_cast<float>(i) / steps : 0.0f;
    CVector p(from.X() + dx * t, from.Y() + dy * t);
    int x, y;
    if (!WorldToCell(p, &x, &y) || IsBlockingCell(x, y))
      return true; // off the map or inside a wall
  }
  return false;
}

//
// TileMapVisualizer
//

static void DrawDot(CGraphics *g, const CVector &center, float size,
                    CColor color) {
  const float half = size / 2.0f;
  CRectangle rect(static_cast<Sint16>(center.X() - half),
                  static_cast<Sint16>(center.Y() - half),
                  static_cast<Sint16>(size), static_cast<Sint16>(size));
  g->FillRect(rect, color);
}

CVector TileMapVisualizer::TileCenter(int x, int y) const {
  return m_map->CellOrigin(x, y);
}

static CColor TileMapVisualizerPathColor(size_t i, size_t last) {
  if (i == 0)
    return CColor(0, 255, 0); // start: green
  if (i == last)
    return CColor(255, 0, 0); // goal: red
  return CColor(255, 255, 0); // path: yellow
}

void TileMapVisualizer::Draw(CGraphics *g) const {
  if (!m_visible || m_path.empty())
    return;

  const size_t last = m_path.size() - 1;
  for (size_t i = 0; i < m_path.size(); i++) {
    CVector center = TileCenter(m_path[i].first, m_path[i].second);
    // l << "center: " << center.X() << "," << center.Y() << std::endl;
    DrawDot(g, center, m_dot_size, TileMapVisualizerPathColor(i, last));
  }
}
