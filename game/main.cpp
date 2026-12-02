#include "MyGame.h"
#include "stdafx.h"

CMyGame game;
CGameApp app;

int main(int argc, char *argv[]) {
  app.OpenWindow(1366, 768, "My Game!");
  // app.OpenFullScreen(800, 600, 24);
  app.SetFPS(25);
  app.SetClearColor(CColor::White(128));
  app.Run(&game);
  return (0);
}
