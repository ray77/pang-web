#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include "ball.h"
#include "bonus.h"
#include "gfx.h"
#include "ladder.h"
#include "levels.h"
#include "main.h"
#include "objects.h"
#include "platform.h"
#include "player.h"
#include "shoot.h"
#include "sound.h"
#include "structures.h"

bool g_quit = false;
int fond_loaded = 0;

void
showScore(char* string, unsigned int x, unsigned int y)
{
  int positionxduzero = 148;
  int positionyduzero = 226;

  size_t temp = strlen(string);
  for (size_t i = 0; i < temp; i++)
  {
    if (((*string - 48) * 13) == 0)
    {
      blitBMPImageToScreen(1, ((*string - 48) * 14) + positionxduzero, positionyduzero, 13, 13, x + (i * 6), y, 13, 13);
    }
    else
    {
      blitBMPImageToScreen(1, ((*string - 48) * 14) + positionxduzero + 1, positionyduzero, 13, 13, x + (i * 6), y, 13, 13);
    }

    string++;
  }
}

void
showFond(int level)
{
  if ((level == 1) && (fond_loaded != 1))
  {
    loadBmp("romdisk/fond1.png", 0);
    fond_loaded = 1;
  }
  else if ((level == 4) && (fond_loaded != 4))
  {
    loadBmp("romdisk/fond2.png", 0);
    fond_loaded = 4;
  }
  else if ((level == 7) && (fond_loaded != 7))
  {
    loadBmp("romdisk/fond3.png", 0);
    fond_loaded = 7;
  }
  else if ((level == 10) && (fond_loaded != 10))
  {
    loadBmp("romdisk/fond4.png", 0);
    fond_loaded = 10;
  }
  else if ((level == 13) && (fond_loaded != 13))
  {
    loadBmp("romdisk/fond5.png", 0);
    fond_loaded = 13;
  }
  else if ((level == 16) && (fond_loaded != 16))
  {
    loadBmp("romdisk/fond6.png", 0);
    fond_loaded = 16;
  }
  else if ((level == 19) && (fond_loaded != 19))
  {
    loadBmp("romdisk/fond7.png", 0);
    fond_loaded = 19;
  }
  else if ((level == 22) && (fond_loaded != 22))
  {
    loadBmp("romdisk/fond8.png", 0);
    fond_loaded = 22;
  }
  else if ((level == 25) && (fond_loaded != 25))
  {
    loadBmp("romdisk/fond9.png", 0);
    fond_loaded = 25;
  }
  else if ((level == 28) && (fond_loaded != 28))
  {
    loadBmp("romdisk/fond10.png", 0);
    fond_loaded = 28;
  }
  else if ((level == 31) && (fond_loaded != 31))
  {
    loadBmp("romdisk/fond11.png", 0);
    fond_loaded = 31;
  }
  else if ((level == 34) && (fond_loaded != 34))
  {
    loadBmp("romdisk/fond12.png", 0);
    fond_loaded = 34;
  }
  else if ((level == 37) && (fond_loaded != 37))
  {
    loadBmp("romdisk/fond13.png", 0);
    fond_loaded = 37;
  }

  blitBMPImageToScreen(0, 0, 0, 320, 240, 0, 0, 320, 240);
}

void
showfps(void)
{
  static float lasttime = 0.0f;
  static uint16_t framespersecond = 0;
  static char strframespersecond[16] = {0};

  float currenttime = SDL_GetTicks64() * 0.001f;
  ++framespersecond;

  if (currenttime - lasttime > 1.0f)
  {
    lasttime = currenttime;
    sprintf(strframespersecond, "FPS %d", framespersecond);
    framespersecond = 0;
  }
  showScore(strframespersecond, 10, 10);
}

/* ============================================================
 * Emscripten port: the original nested blocking game loop was split
 * into game_init() (run once) + game_frame() (run once per browser
 * animation frame via emscripten_set_main_loop). The blocking spin
 * waits (title/pause/next-level/game-over/lose-life) became explicit
 * sub-states driven one step per frame. Native builds run the same
 * game_frame() in a plain while(!g_quit) loop, so behaviour matches.
 * ============================================================ */

static int nbBall = 0;
static int pause = 0;

static void
game_init(void)
{
  gbl_evt = EVT_TITLE;

  srand(36547); /* seed random numbers */

  initGfxEngine();
  initSpriteEngine();
  sound_init();

  sound_load(kSound_InGame);
  sound_load(kSound_NextLevel);
  sound_load(kSound_GameOver);
  sound_load(kSound_Shoot);
  sound_load(kSound_BallPop);
  sound_load(kSound_Ough);

  loadBmp("romdisk/sprites.png", 1);

  getImage(ANIM_RIGHT1, 70, 117, 31, 32, 1);
  getImage(ANIM_RIGHT2, 118, 117, 31, 32, 1);
  getImage(ANIM_RIGHT3, 164, 117, 31, 32, 1);
  getImage(ANIM_LEFT1, 70, 153, 31, 32, 1);
  getImage(ANIM_LEFT2, 118, 153, 31, 32, 1);
  getImage(ANIM_LEFT3, 164, 153, 31, 32, 1);
  getImage(ANIM_SHOOT, 67, 70, 31, 32, 1);
  getImage(ANIM_STOP, 67, 70, 31, 32, 1);
  getImage(ANIM_DEAD, 168, 54, 48, 40, 1);
  getImage(BIG, 10, 7, 48, 40, 1);
  getImage(NORMAL, 70, 6, 32, 26, 1);
  getImage(SMALL, 109, 20, 16, 14, 1);
  getImage(MICRO, 131, 28, 8, 7, 1);
  getImage(PF_CASSABLE, 20, 78, 32, 8, 1);
  getImage(PF_INCASSABLE, 20, 88, 32, 8, 1);
  getImage(PF_CASSABLEV, 11, 102, 8, 32, 1);
  getImage(PF_INCASSABLEV, 21, 102, 8, 32, 1);
  getImage(PF_MOYEN_INCASSABLE, 38, 102, 16, 8, 1);
  getImage(PF_MOYEN_CASSABLE, 38, 112, 16, 8, 1);
  getImage(PF_MICRO_INCASSABLE, 45, 122, 8, 8, 1);
  getImage(PF_MICRO_CASSABLE, 45, 132, 8, 8, 1);
  getImage(ANIM_LADDER1, 200, 191, 26, 32, 1);
  getImage(ANIM_LADDER2, 230, 191, 26, 32, 1);

  initBalls();
  initPlatforms();
  initPlayer();
  initLadders();
  initShoot();
}

static void
game_frame(void)
{
  static int prev_evt = -999;
  static int wait_phase = 0;   /* 0 = waiting for keyAction1 press, 1 = release */
  static int anim_cpt = 0;
  static int pause_key_prev = 0;

  int entering = (gbl_evt != prev_evt);
  prev_evt = gbl_evt;

  /* ---- TITLE ---------------------------------------------------- */
  if (gbl_evt == EVT_TITLE)
  {
    if (entering)
    {
      releaseAllSprite();
      loadBmp("romdisk/title.png", 2);
      wait_phase = 0;
    }
    blitBMPImageToScreen(2, 0, 0, 320, 240, 0, 0, 320, 240);
    present_frame();
    checkController();
    if (wait_phase == 0)
    {
      if (keyAction1 == 1)
        wait_phase = 1;
    }
    else if (keyAction1 == 0)
    {
      gbl_evt = EVT_NULL;
      initPlayer();
      initLevel(currentLevel);
    }
    if (keyQuit == 1)
      g_quit = true;
    return;
  }

  /* ---- LOSE LIFE animation ------------------------------------- */
  if (gbl_evt == EVT_LOOSE_LIFE)
  {
    if (entering)
    {
      anim_cpt = 0;
      sound_play(kSound_Ough, 0);   /* player got touched */
    }
    if (anim_cpt != 70)
    {
      showFond(currentLevel);
      for (size_t i = 0; i < MAX_LADDER; i++)
        showLadder(i);
      for (size_t i = 0; i < MAX_BALL; i++)
        showBall(i);
      for (size_t i = 0; i < MAX_PLATFORMS; i++)
        showPlatform(i);
      showPlayer();
      if (anim_cpt > 20)
        player.anim_courante = ANIM_DEAD;
      if ((anim_cpt > 20) && (anim_cpt < 40))
        player.posy--;
      if (anim_cpt > 40)
      {
        player.posy++;
        player.posx++;
      }
      anim_cpt++;
      present_frame();
      return;
    }
    sound_clear(kSound_InGame, kSoundClear_Force);
    releaseAllSprite();
    reInitPlayer();
    initLevel(currentLevel);
    gbl_evt = EVT_NULL;
    if (player.nblive <= 0)
      gbl_evt = EVT_GAME_OVER;
    return;
  }

  /* ---- NEXT LEVEL screen --------------------------------------- */
  if (gbl_evt == EVT_NEXT_LEVEL)
  {
    if (entering)
    {
      sound_clear(kSound_InGame, kSoundClear_Force);
      releaseAllSprite();
      sound_play(kSound_NextLevel, 0);
      if ((currentLevel % 2) == 0)
        loadBmp("romdisk/nextlevel1.png", 2);
      else
        loadBmp("romdisk/nextlevel2.png", 2);
      wait_phase = 0;
    }
    blitBMPImageToScreen(2, 0, 0, 320, 240, 0, 0, 320, 240);
    {
      char chaine[10];
      sprintf(chaine, "%d", player.score);
      blitBMPImageToScreen(1, 242, 65, 38, 11, 110, 217, 38, 11);
      showScore(chaine, 183, 217);
    }
    present_frame();
    checkController();
    if (wait_phase == 0)
    {
      if (keyAction1 == 1)
        wait_phase = 1;
    }
    else if (keyAction1 == 0)
    {
      currentLevel++;
      if (currentLevel > MAX_LEVEL)
        currentLevel = 1;
      reInitPlayer();
      initLevel(currentLevel);
      gbl_evt = EVT_NULL;
      sound_clear(kSound_NextLevel, kSoundClear_Force);
    }
    if (keyQuit == 1)
      g_quit = true;
    return;
  }

  /* ---- GAME OVER ----------------------------------------------- */
  if (gbl_evt == EVT_GAME_OVER)
  {
    if (entering)
    {
      sound_clear(kSound_InGame, kSoundClear_Force);
      sound_play(kSound_GameOver, 0);
      releaseAllSprite();
      anim_cpt = 0;
      wait_phase = 0;
#ifdef __EMSCRIPTEN__
      /* arcade4ever score hook: the host page registers
         window.onPangGameOver(score) to submit the final score. */
      EM_ASM({
        if (window.onPangGameOver) window.onPangGameOver($0);
      }, player.score);
#endif
    }
    if (anim_cpt < 230)
    {
      showFond(currentLevel);
      blitBMPImageToScreen(1, 8, 218, 130, 15, (320 - anim_cpt), 100, 130, 15);
      anim_cpt += 3;
      char chaine[10];
      sprintf(chaine, "%d", player.score);
      blitBMPImageToScreen(1, 242, 65, 38, 11, (110 + 20), 210, 38, 11);
      showScore(chaine, (80 + 70 + 20), 209);
      sprintf(chaine, "%d", currentLevel);
      blitBMPImageToScreen(1, 99, 44, 36, 14, (110 + 20), 224, 36, 14);
      showScore(chaine, (80 + 70 + 20), 224);
      present_frame();
      return;
    }
    /* keep the final frame on screen while waiting for input */
    present_frame();
    checkController();
    if (wait_phase == 0)
    {
      if (keyAction1 == 1)
        wait_phase = 1;
    }
    else if (keyAction1 == 0)
    {
      sound_clear(kSound_GameOver, kSoundClear_Force);
      initPlayer();
      initLevel(1);
      gbl_evt = EVT_TITLE;
      currentLevel = 1;
    }
    if (keyQuit == 1)
      g_quit = true;
    return;
  }

  /* ---- EVT_NULL: one frame of gameplay ------------------------- */
  /* Pause toggle on the rising edge of keyAction4 (n / p). */
  if ((keyAction4 == 1) && (pause_key_prev == 0))
    pause = !pause;
  pause_key_prev = keyAction4;
  if (pause == 1)
  {
    present_frame();
    checkController();
    if (keyQuit == 1)
      g_quit = true;
    return;
  }

  sound_play(kSound_InGame, -1);

  int old_score = player.score;
  showFond(currentLevel);
  if (player.bonus_protection == 1)
  {
    if (player.bonus_protection_timer == -1)
    {
      blitBMPImageToScreen(1, 231, 123, 43, 43, player.posx - (5), player.posy - (5), 43, 43);
    }
    else
    {
      if (gbl_timer % 2 == 0)
      {
        blitBMPImageToScreen(1, 231, 123, 43, 43, player.posx - (5), player.posy - (5), 43, 43);
      }
    }
  }

  for (size_t i = 0; i < MAX_PLATFORMS; i++)
    showPlatform(i);
  for (size_t i = 0; i < MAX_LADDER; i++)
    showLadder(i);
  updatePlayer();
  for (size_t i = 0; i < MAX_SHOOT; i++)
  {
    updateShoot(i);
    showShoot(i);
  }
  nbBall = 0;
  for (size_t i = 0; i < MAX_BALL; i++)
  {
    nbBall += ball[i].active;
    if ((onetwo == 0) || (onetwo == 2) || (onetwo == 4))
      updateBalls(i);
    if ((player.bonus_freeze > 0) && (player.bonus_freeze < 81))
    {
      if (gbl_timer % 2 == 0)
        showBall(i);
    }
    else
    {
      showBall(i);
    }
  }
  for (size_t i = 0; i < MAX_BONUS; i++)
  {
    updateBonus(i);
    showBonus(i);
  }
  if (nbBall == 0)
    gbl_evt = EVT_NEXT_LEVEL;
  showPlayer();
  for (size_t i = 0; i < MAX_OBJECTS; i++)
    showObject(i);
  for (size_t i = 0; i < player.nblive; i++)
  {
    if (i < 3)
      blitBMPImageToScreen(1, 179, 191, 18, 18, (10 + i * 20), 214, 18, 18);
  }
  /* remaining micro-ball tolerance: one yellow dot per stingable hit */
  for (int k = 0; k < 5 - player.micro_hits; k++)
  {
    SDL_Rect mdot = { 12 + k * 8, 234, 5, 4 };
    SDL_FillRect(screen, &mdot, SDL_MapRGB(screen->format, 0xfb, 0xfb, 0x8b));
  }
  char chaine[10];
  sprintf(chaine, "%d", player.score);
  blitBMPImageToScreen(1, 242, 65, 38, 11, (110 + 20), 210, 38, 11);
  showScore(chaine, 170, 209);
  sprintf(chaine, "%d", currentLevel);
  blitBMPImageToScreen(1, 99, 44, 36, 14, 130, 224, 36, 14);
  showScore(chaine, 170, 224);
  sprintf(chaine, "%d", chrono);

  sprintf(debug, "%s", "");
  if ((old_score < 600) && (player.score >= 600))
  {
    createObject(OBJ_1UP, player.posx, player.posy, 0);
    player.nblive++;
  }
  if ((old_score < 1500) && (player.score >= 1500))
  {
    createObject(OBJ_1UP, player.posx, player.posy, 0);
    player.nblive++;
  }
  if ((old_score < 5000) && (player.score >= 5000))
  {
    createObject(OBJ_1UP, player.posx, player.posy, 0);
    player.nblive++;
  }
  if (gbl_timer == 1)
    chrono--;
  if (chrono < 0)
    chrono = 0;

  /* common per-frame tail */
  if (fpsshow == 1)
    showfps();
  present_frame();
  sound_clear(kSound_Shoot, kSoundClear_DontForce);
  sound_clear(kSound_BallPop, kSoundClear_DontForce);
  sound_clear(kSound_Ough, kSoundClear_DontForce);   /* release channel so the next hit plays again */
  onetwo++;
  if (onetwo > 5)
    onetwo = 0;
  gbl_timer++;
  if (gbl_timer == 51)
    gbl_timer = 1;
  checkController();
  if (keyQuit == 1)
    g_quit = true;
}

#ifdef __EMSCRIPTEN__
static void
emscripten_frame(void)
{
  if (g_quit)
  {
    emscripten_cancel_main_loop();
    sound_deinit();
    return;
  }
  game_frame();
}
#endif

int
main(void)
{
  game_init();

#ifdef __EMSCRIPTEN__
  /* Fixed 60 fps via the setTimeout path: the game's speed is tied to its
   * frame rate (no delta timing), so requestAnimationFrame would run it at
   * display refresh (120 Hz displays → double speed). simulate_infinite_loop=0:
   * main() returns cleanly and the loop keeps running (EXIT_RUNTIME=0);
   * atexit(SDL_Quit) is guarded out under __EMSCRIPTEN__ so the return does
   * not tear down the renderer. */
  emscripten_set_main_loop(emscripten_frame, 60, 0);
#else
  while (!g_quit)
    game_frame();
  sound_deinit();
#endif

  return 0;
}
