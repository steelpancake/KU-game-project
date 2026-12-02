#include "Enemy.h"

#include <cmath>

namespace {
const Uint32 kReplanIntervalMs = 250; // minimum time between searches
const float kArriveDist = 6.0f; // pixels from a waypoint to count as reached
} // namespace

void Enemy::Think(const CVector &target_pos, Uint32 now) {
  int sx, sy, gx, gy;
  if (!m_map)
    return;
  m_map->WorldToCell(GetPos() + m_map->Offset(), &sx, &sy);
  m_map->WorldToCell(target_pos + m_map->Offset(), &gx, &gy);

  bool goal_changed = !m_has_goal || m_goal != std::make_pair(gx, gy);
  bool path_finished = m_next >= m_path.size();
  bool throttle_ok =
      !m_planned_once || (now - m_last_plan) >= kReplanIntervalMs;

  CVector delta = CVector(gx, gy) - CVector(sx, sy);

  if ((goal_changed || path_finished) && throttle_ok && delta.Length() > 0.5f)
    Replan(sx, sy, gx, gy, now);

  FollowPath();
}

void Enemy::Replan(int sx, int sy, int gx, int gy, Uint32 now) {
  m_planned_once = true;
  m_last_plan = now;
  m_has_goal = true;
  m_goal = std::make_pair(gx, gy);
  m_next = 0;

  // FindPath clears m_path, and leaves it empty when no route exists.
  m_map->FindPath(sx, sy, gx, gy, &m_path);
}

void Enemy::FollowPath() {
  if (m_next >= m_path.size()) {
    SetVelocity(0, 0);
    return;
  }

  const auto &cell = m_path[m_next];
  CVector target = m_map->CellOrigin(cell.first, cell.second);
  CVector pos = GetPos();
  float dx = target.X() - pos.X();
  float dy = target.Y() - pos.Y();
  float dist = std::sqrt(dx * dx + dy * dy);

  if (dist <= kArriveDist) {
    m_next++;
    SetVelocity(0, 0);
    return;
  }

  SetVelocity(CVector(dx / dist, dy / dist));
  SetSpeed(speed);
}
