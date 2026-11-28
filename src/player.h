/*
 * player.h
 *
 *  Created on: 07-May-2025
 *      Author: LENOVO
 */

#ifndef PLAYER_H_
#define PLAYER_H_
#define PLAYER_SIZE     10
#define SCREEN_WIDTH    320
#define SCREEN_HEIGHT   240

// Key masks for each direction
#define KEY0_MASK 0x1  // Right
#define KEY1_MASK 0x2  // Left
#define KEY2_MASK 0x4  // Down
#define KEY3_MASK 0x8  // Up
int check_if_win1();
int check_if_win2();

unsigned int getPressedKeys();
void drawPlayer(LT24Ctx_t *ctx, int x, int y, int size, unsigned short color);
void updatePlayer2(LT24Ctx_t *ctx);
void updatePlayer(LT24Ctx_t *ctx);

#endif /* PLAYER_H_ */
