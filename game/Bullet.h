#pragma once

// clang-format off
#include "pch.h"
// clang-format on
#include <memory>
#include <vector>

#include "Debug.h"
#include "Sprite.h"
#include "SpriteRect.h"
#include "Tiles.h"
#include "stdafx.h"

class Bullet : public CSpriteRect {
public:
  Bullet(CVector position, CVector direction, Uint32 spawn_time);
  bool dead = false;
};

class BulletManager {
public:
  BulletManager(TileMap *map) : m_map(map) {}

  void Shoot(CVector position, CVector direction);
  void Update(Uint32 t);
  void Draw(CGraphics *g);

private:
  TileMap *m_map;
  Uint32 m_now = 0;
  std::vector<std::unique_ptr<Bullet>> m_bullets;
};
