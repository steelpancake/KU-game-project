#include "MyGame.h"
#include "stdafx.h"

// READ THIS
// This application contains a Mario character sprite that is updated and drawn
// as all other sprites See OnInitialise function for an example of loading the
// sprite with animation files See OnKeyDown for how various animation sequences
// are switched when arrow keys are pressed See OnKeyUp for how to switch off
// the animation and revert to a static image

// For an example of pixel-level hit test - check OnUpdate function

CMyGame::CMyGame(void)
    : sprite(400, 300, 0, 0, 0),
      obstacle(400, 300, "obstacle.png", CColor::Blue(), 0) {
  // TODO: add initialisation here
}

CMyGame::~CMyGame(void) {
  // TODO: add destruction code here
}

/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate() {
  Uint32 t = GetTime();

  CVector pos = sprite.GetPos();

  obstacle.Update(t);
  sprite.Update(t);

  if (sprite.HitTest(&obstacle)) {
    // additional test - probe 0.2 second in the future
    sprite.Update(t + 200);
    bool bHit = sprite.HitTest(&obstacle);
    sprite.Update(t); // back from the future

    if (bHit)
      sprite.SetPosition(pos); // if still an obstacle - don't move!
  }
}

void CMyGame::OnDraw(CGraphics *g) {
  // scrolling position is set so that to revert mario's character to (400, 300)
  CVector scroll = CVector(400, 300) - sprite.GetPos();

  // minimum and maximum values for the scroll - at the edges of the playfield
  if (scroll.m_x < -624)
    scroll.m_x = -624;
  if (scroll.m_y < -724)
    scroll.m_y = -724;
  if (scroll.m_x > 624)
    scroll.m_x = 624;
  if (scroll.m_y > 724)
    scroll.m_y = 724;

  // scroll and draw
  g->SetScrollPos(scroll);
  obstacle.Draw(g);
  sprite.Draw(g);

  g->SetScrollPos();
  //*g << bottom << center << font(12) << "Mario character based on the original
  // graphics by Nintendo"; *g << up << endl << scroll.m_x << ", " <<
  // scroll.m_y;
}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize() {
  // The mario2.png file contains a grid of animation frames (small images)
  // There are four rows of 6 images in each
  // Each row represents a single animation sequence (go left, go down, go right
  // and go up) The image #4 in the row #1 represents Mario standing. Rows and
  // cols are counted from 0, left to right and bottom to top.

  // Images can be stored as sprite properties, which can be identified by a
  // text label, or by a text label and a numerical index

  // first, store the static "standing" image as a "stand" image property
  sprite.LoadImage("mario2.png", "stand", CSprite::Sheet(6, 4).Tile(4, 1),
                   CColor::Green(133));

  sprite.LoadAnimation("mario2.png", "walk_left",
                       CSprite::Sheet(6, 4).Row(0).From(2).To(5),
                       CColor::Green(133));
  sprite.LoadAnimation("mario2.png", "walk_down",
                       CSprite::Sheet(6, 4).Row(1).From(2).To(5),
                       CColor::Green(133));
  sprite.LoadAnimation("mario2.png", "walk_right",
                       CSprite::Sheet(6, 4).Row(2).From(2).To(5),
                       CColor::Green(133));
  sprite.LoadAnimation("mario2.png", "walk_up",
                       CSprite::Sheet(6, 4).Row(3).From(2).To(5),
                       CColor::Green(133));

  // set the static image as stored in "stand" property
  sprite.SetImage("stand");
}

// called at the start of a new game - display menu here
void CMyGame::OnDisplayMenu() {
  StartGame(); // this allows to start the game immediately
}

// called when Game Mode entered
void CMyGame::OnStartGame() {}

// called when Game is Over
void CMyGame::OnGameOver() {}

// one time termination code
void CMyGame::OnTerminate() {}

/////////////////////////////////////////////////////
// Keyboard Event Handlers

void CMyGame::OnKeyDown(SDLKey sym, SDLMod mod, Uint16 unicode) {
  if (sym == SDLK_F4 && (mod & (KMOD_LALT | KMOD_RALT)))
    StopGame();
  if (sym == SDLK_SPACE)
    PauseGame();
  if (sym == SDLK_F2)
    NewGame();

  // for each arrow key, set the proper motion
  // and set the animation sequence stored as an indexed image property
  // Each animated sequence starts at frame 2 (frames 0 and 1 are not used) and
  // is 4 frames long Each image to be displayed for 100 ms
  if (sym == SDLK_UP) {
    sprite.SetVelocity(0, 150);
    sprite.SetAnimation("walk_up");
  }
  if (sym == SDLK_DOWN) {
    sprite.SetVelocity(0, -150);
    sprite.SetAnimation("walk_down");
  }
  if (sym == SDLK_RIGHT) {
    sprite.SetVelocity(150, 0);
    sprite.SetAnimation("walk_right");
  }
  if (sym == SDLK_LEFT) {
    sprite.SetVelocity(-150, 0);
    sprite.SetAnimation("walk_left");
  }
}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode) {
  // immobilise the sprite
  sprite.SetVelocity(0, 0);
  // set the static image as stored in "stand" property
  sprite.SetImage("stand");
}

/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnMouseMove(Uint16 x, Uint16 y, Sint16 relx, Sint16 rely,
                          bool bLeft, bool bRight, bool bMiddle) {}

void CMyGame::OnLButtonDown(Uint16 x, Uint16 y) {}

void CMyGame::OnLButtonUp(Uint16 x, Uint16 y) {}

void CMyGame::OnRButtonDown(Uint16 x, Uint16 y) {}

void CMyGame::OnRButtonUp(Uint16 x, Uint16 y) {}

void CMyGame::OnMButtonDown(Uint16 x, Uint16 y) {}

void CMyGame::OnMButtonUp(Uint16 x, Uint16 y) {}
