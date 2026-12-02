#include "Bullet.h"

#include "Debug.h"
#include "stdafx.h"
#include <algorithm>
#include <cmath>

CVector SpriteCenter(CSprite *s) {
  return CVector(s->GetLeft() + s->GetWidth() / 2.0f,
                 s->GetBottom() + s->GetHeight() / 2.0f);
}

Bullet::Bullet(CVector center, CVector direction, Uint32 spawn_time)
    : CSpriteRect(center, 16, 16, CColor(255, 255, 0), spawn_time) {
  // The base class may treat the position as a corner. Move the sprite so
  // its center lands on the requested point.
  CVector error = center - SpriteCenter(this);
  SetPosition(GetPos() + error);

  SetVelocity(direction);
  SetSpeed(256); // pixels per second
}

void BulletManager::Shoot(CVector position, CVector direction) {
  float len =
      std::sqrt(direction.X() * direction.X() + direction.Y() * direction.Y());
  if (len == 0)
    return;

  CVector dir(direction.X() / len, direction.Y() / len);
  m_bullets.push_back(std::make_unique<Bullet>(position, dir, m_now));
}

void BulletManager::Update(Uint32 t) {
  m_now = t;

  for (auto &b : m_bullets) {
    CVector from = SpriteCenter(b.get());
    b->Update(t);
    CVector to = SpriteCenter(b.get());
    if (m_map->RayCast(from, to))
      b->dead = true;
  }

  m_bullets.erase(
      std::remove_if(m_bullets.begin(), m_bullets.end(),
                     [](const std::unique_ptr<Bullet> &b) { return b->dead; }),
      m_bullets.end());
}

void BulletManager::Draw(CGraphics *g) {
  for (auto &b : m_bullets)
    b->Draw(g);
}
