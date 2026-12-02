#include "MyGame.h"
#include "Entity.h"
#include "stdafx.h"

// READ THIS
// This application contains a Mario character player.that is updated and drawn
// as all other player. See OnInitialise function for an example of loading the
// player.with animation files See OnKeyDown for how various animation sequences
// are switched when arrow keys are pressed See OnKeyUp for how to switch off
// the animation and revert to a static image

// For an example of pixel-level hit test - check OnUpdate function

CMyGame::CMyGame(void)
    : player(400, 300, 0, 0, 0),
      obstacle(400, 300, "pixel_art/texture2x/Scene Overview.png",
               CColor::Blue(), 0) {
  // TODO: add initialisation here
  enemy = Enemy(500, 600, 0, 0, 0);
};

CMyGame::~CMyGame(void) {
  // TODO: add destruction code here
}

/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::UpdatePlayerInput() {
  player.input.Set(0, 0);
  if (IsKeyDown(SDLK_UP) || IsKeyDown(SDLK_w)) {
    player.input += CVector(0, 1);
  };
  if (IsKeyDown(SDLK_DOWN) || IsKeyDown(SDLK_s)) {
    player.input += CVector(0, -1);
  };
  if (IsKeyDown(SDLK_LEFT) || IsKeyDown(SDLK_a)) {
    player.input += CVector(-1, 0);
  };
  if (IsKeyDown(SDLK_RIGHT) || IsKeyDown(SDLK_d)) {
    player.input += CVector(1, 0);
  };
}

void CMyGame::OnUpdate() {
  Uint32 t = GetTime();
  UpdatePlayerInput();

  player.UpdatePosition();
  enemy.Think(player.GetPos(), t);

  tilemap->Update(t);
  obstacle.Update(t);
  player.Update(t);
  enemy.Update(t);
  blt_mgr->Update(t);

  /*
  if (player.HitTest(&obstacle)) {
    // additional test - probe 0.2 second in the future
    player.Update(t + 200);
    bool bHit = player.HitTest(&obstacle);
    player.Update(t); // back from the future

    if (bHit)
      player.SetPosition(pos); // if still an obstacle - don't move!
  }
  */
}

void CMyGame::OnDraw(CGraphics *g) {
  // scrolling position is set so that to revert mario's character to (400, 300)
  CVector scroll = CameraScroll();
  // scroll and draw
  g->SetScrollPos(scroll);
  // obstacle.Draw(g);
  {
    auto l = LOG_DEBUG();
    l << "calling draw";
  }
  tilemap->Draw(g);
  if (viz)
    viz->Draw(g);
  enemy.Draw(g);
  player.Draw(g);
  blt_mgr->Draw(g);

  // g->SetScrollPos();
  //*g << bottom << center << font(12) << "Mario character based on the original
  //  graphics by Nintendo"; *g << up << endl << scroll.m_x << ", " <<
  //  scroll.m_y;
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

  // Images can be stored as player.properties, which can be identified by a
  // text label, or by a text label and a numerical index

  // first, store the static "standing" image as a "stand" image property
  player.LoadImage("mario2.png", "stand", CSprite::Sheet(6, 4).Tile(4, 1),
                   CColor::Green(133));

  player.LoadAnimation("mario2.png", "walk_left",
                       CSprite::Sheet(6, 4).Row(0).From(2).To(5),
                       CColor::Green(133));
  player.LoadAnimation("mario2.png", "walk_down",
                       CSprite::Sheet(6, 4).Row(1).From(2).To(5),
                       CColor::Green(133));
  player.LoadAnimation("mario2.png", "walk_right",
                       CSprite::Sheet(6, 4).Row(2).From(2).To(5),
                       CColor::Green(133));
  player.LoadAnimation("mario2.png", "walk_up",
                       CSprite::Sheet(6, 4).Row(3).From(2).To(5),
                       CColor::Green(133));

  // set the static image as stored in "stand" property
  player.SetImage("stand");

  CFileMgr<TileMap> &tm_filemgr = TileHelper::GetTMFileMgr();
  tilemap = tm_filemgr.Load("maps/level01.tmx");

  viz = new TileMapVisualizer(tilemap);

  blt_mgr = new BulletManager(tilemap);

  int sx = 1, sy = 1;
  int ex = 29, ey = 1;

  auto l = LOG_DEBUG();

  std::vector<std::pair<int, int>> path;
  if (tilemap->FindPath(sx, sy, ex, ey, &path))
    viz->SetPath(path);
  for (std::pair<int, int> pair : path) {
    l << "x=" << std::get<0>(pair) << " y=" << std::get<1>(pair) << std::endl;
  }

  // load enemy

  enemy.LoadImage("mario2.png", "stand", CSprite::Sheet(6, 4).Tile(4, 1),
                  CColor::Green(133));
  enemy.SetImage("stand");
  enemy.SetMap(tilemap);
  enemy.speed = 120;

  l << "FINISH";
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
  /*
  if (sym == SDLK_UP) {
    player.SetVelocity(0, 150);
    player.SetAnimation("walk_up");
  }
  if (sym == SDLK_DOWN) {
    player.SetVelocity(0, -150);
    player.SetAnimation("walk_down");
  }
  if (sym == SDLK_RIGHT) {
    player.SetVelocity(150, 0);
    player.SetAnimation("walk_right");
  }
  if (sym == SDLK_LEFT) {
    player.SetVelocity(-150, 0);
    player.SetAnimation("walk_left");
  }
  */
}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode) {
  // immobilise the sprite
  player.SetVelocity(0, 0);
  // set the static image as stored in "stand" property
  player.SetImage("stand");
}

/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnMouseMove(Uint16 x, Uint16 y, Sint16 relx, Sint16 rely,
                          bool bLeft, bool bRight, bool bMiddle) {}

void CMyGame::OnLButtonDown(Uint16 x, Uint16 y) {
  {
    auto l = LOG_DEBUG();
    l << "pew";
  }
  CVector click = CVector(x, y);

  CVector playerp = PlayerScreenPos();
  CVector direction = click - playerp;
  blt_mgr->Shoot(player.GetPos(), direction.Normalize());
}

void CMyGame::OnLButtonUp(Uint16 x, Uint16 y) {}

void CMyGame::OnRButtonDown(Uint16 x, Uint16 y) {}

void CMyGame::OnRButtonUp(Uint16 x, Uint16 y) {}

void CMyGame::OnMButtonDown(Uint16 x, Uint16 y) {}

void CMyGame::OnMButtonUp(Uint16 x, Uint16 y) {}

CVector CMyGame::CameraScroll() {
  CVector scroll = CVector(1366 / 2, 768 / 2) - player.GetPos();

  if (scroll.m_x < -1280)
    scroll.m_x = -1280;
  if (scroll.m_y < -1280)
    scroll.m_y = -1280;
  if (scroll.m_x > 32)
    scroll.m_x = 32;
  if (scroll.m_y > 32)
    scroll.m_y = 32;

  return scroll;
}

CVector CMyGame::PlayerScreenPos() {
  CVector pos = player.GetPos();
  CVector scroll = CameraScroll();
  return CVector(pos.X() + scroll.X(), pos.Y() + scroll.Y());
}
