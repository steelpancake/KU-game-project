// clang-format off
#include "pch.h"
// clang-format on
#include "Tiles.h"
#include "Debug.h"
#include <string>

CFileMgr<TileSet> &TileHelper::GetFileMgr() {
  static CFileMgr<TileSet> mgr(
#if defined(_WIN32)
      "%;%pixel_art\\;.\\;pixel_art\\;game\\pixel_art\\",
#elif defined(__linux__)
      "%;%pixel_art/;./;pixel_art/;game/pixel_art/",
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

bool TileSet::Load(const char *filename) {
  tinyxml2::XMLDocument doc;
  if (doc.LoadFile(filename) != tinyxml2::XML_SUCCESS) {
    auto l = LOG_FATAL();
    l << "Loading tileset " << filename << " failed.";
    return false;
  }

  tinyxml2::XMLElement *root = doc.FirstChildElement("tileset");
  if (!root)
    return false;

  root->QueryIntAttribute("tilewidth", &w);
  root->QueryIntAttribute("tileheight", &h);
  // Per-tile parsing (<tile> elements, columns, image source) goes here.
  return true;
}
