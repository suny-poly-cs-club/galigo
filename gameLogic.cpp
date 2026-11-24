#include "gameLogic.hpp"
#include <raylib.h>
#include "inputManager.hpp"
#include "config.hpp"
#include "assetLoader.hpp"
#include <assets.h>
#include "enemy.hpp"
#include "snake.hpp"
#include "player.h"

Texture2D bgTexture{};
Texture2D playerTexture{};
Player player;

static Texture2D exampleTexture;
void init() {
    exampleTexture = loadCompiledTexture(".png",example_png_data, example_png_size);
    playerTexture = loadCompiledTexture(".png",Single_X_Wing_png_data, Single_X_Wing_png_size);
    int area = BG_W * BG_H;
    Color* pixels = (Color*)MemAlloc(area * sizeof(Color));
    for (int i = 0; i < area; i++) {
        if (GetRandomValue(1, 400) == 1) {
            pixels[i] = WHITE;
        } else {
            pixels[i].a = 0;
        }
    }
    Image img = {
        .data = pixels,
        .width = BG_W,
        .height = BG_H,
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8,
    };
    bgTexture = LoadTextureFromImage(img);
    UnloadImage(img);
    //let the source rect run off the edge of the texture and wrap around
    SetTextureWrap(bgTexture, TEXTURE_WRAP_REPEAT);

    snakeTexture = loadCompiledTexture(".png",vinomoose_png_data,vinomoose_png_size);
    for (int i=0;i<8;i++) {
        for (int j=0;j<11;j++) {
            enemies.emplace_back(Snake((float)(400+100*i),(float)(80+50*j)));
        }
    }

}



//remember the screen resolution of the arcade cabinet is: 1280x1024
//the window will fill your screen, but we want to ensure that gameplay fits the target screen
float n = 0;
/**Draw the next frame
 * @param dt The number of seconds the last frame took to render
 */
void draw(float dt) {
    ClearBackground(BACKGROUND_COLOR);
    //scroll the starfield right to left, one full loop every BG_LOOP_SECONDS
    static float bgScroll = 0.0f;
    bgScroll += dt / BG_LOOP_SECONDS;
    bgScroll -= (int)bgScroll; //keep in [0,1) so precision never degrades
    float srcX = bgScroll * BG_W;
    DrawTexturePro(bgTexture, {srcX, 0, BG_W, BG_H}, {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()}, {0, 0}, 0.0, WHITE);
    DrawTexturePro(playerTexture, {0, 0, (float)playerTexture.width, (float)playerTexture.height}, {100, 100, 50, 50}, {0, 0}, 90.0, WHITE);


    //draw the enemies
    drawEnemies();
    //draw the player
    player.Draw();

    //update the enemies
    updateEnemies(dt);
    //update the player
    player.Update(dt);
}

void unload() {
    UnloadTexture(exampleTexture);
    UnloadTexture(bgTexture);
    UnloadTexture(playerTexture);
    UnloadTexture(snakeTexture);
}
