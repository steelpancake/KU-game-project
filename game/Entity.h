#pragma once

#include "Debug.h"
#include "stdafx.h"

class Entity : public CSprite {
  using CSprite::CSprite;

public:
  float health = 10;
  float Damage(float amount) { health = health - amount; }

  float speed = 256; // pixels per second
};

class Player : public Entity {
  using Entity::Entity;

public:
  float health = 100;
  CVector input, vel;

  void UpdatePosition() {
    SetVelocity(input);
    SetSpeed(speed);
  }
};
