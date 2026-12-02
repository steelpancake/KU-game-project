#pragma once

#include <utility>
#include <vector>

#include "Entity.h"
#include "Tiles.h"

class Enemy : public Entity {
public:
  using Entity::Entity;

  void SetMap(TileMap *map) { m_map = map; }

  void Think(const CVector &target_pos, Uint32 now);

  const std::vector<std::pair<int, int>> &GetPath() const { return m_path; }

private:
  void Replan(int sx, int sy, int gx, int gy, Uint32 now);
  void FollowPath();

  TileMap *m_map = nullptr;
  std::vector<std::pair<int, int>> m_path;
  size_t m_next = 0;
  bool m_planned_once = false;
  Uint32 m_last_plan = 0;
  bool m_has_goal = false;
  std::pair<int, int> m_goal{-1, -1};
};
