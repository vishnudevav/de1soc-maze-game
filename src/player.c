/*
 * player.c
 *
 *  Created on: 04-May-2025
 *      Author: Ganashree
 */

#include "DE1SoC_LT24/DE1SoC_LT24.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "Util/delay.h"
#include "Util/watchdog.h"
#include "Util/macros.h"
#include "Maze.h"
#define PLAYER_SIZE     10
#define SCREEN_WIDTH    320
#define SCREEN_HEIGHT   240
#define jump_size 10

// Key masks for each direction
#define KEY0_MASK 0x1  // Right
#define KEY1_MASK 0x2  // Left
#define KEY2_MASK 0x4  // Down
#define KEY3_MASK 0x8  // Up

// Key input pointer
volatile unsigned int *key_ptr = (unsigned int *) LSC_BASE_KEYS;
unsigned int key_last_state = 0;

// Player position
extern int player_x;
extern int player_y;
extern int player_y2;
int check_if_win2() {
    int row = (player_y2 - 5) / 10;
    int col = player_x / 10;
    return (row == 21 && col == 20);
}
int check_if_win1() {
    int row = (player_y - 85) / 10;
    int col = player_x / 10;
    return (row == 5 && col == 18);
}
// Detect rising edge key presses
unsigned int getPressedKeys() {
    unsigned int key_current_state = *key_ptr;
    unsigned int keys_pressed = (~key_current_state) & key_last_state;
    key_last_state = key_current_state;
    return keys_pressed;
}

// Check if the player can move to a given coordinate
int canMoveToL1(int x, int y) {
    int row = (y - 85) / 10;  // adjust for maze Y start at 85
    int col = x / 10;

    if (row < 0 || row >= 15 || col < 0 || col >= 19) return 0;
    return maze1[row][col] == 0;
}

int canMoveToL2(int x, int y) {
    int row = (y - 5) / 10;  // adjust for maze Y start at 85
    int col = x / 10;

    if (row < 0 || row >= 31 || col < 0 || col >= 21) return 0;
    return maze2[row][col] == 0;
}
// Draw a square representing the player
void drawPlayer(LT24Ctx_t *ctx, int x, int y, int size, unsigned short color) {
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            LT24_drawPixel(ctx, color, x + col, y + row);
        }
    }
}

// Update the player's position based on key input
void updatePlayer2(LT24Ctx_t *ctx) {
    unsigned int keys = getPressedKeys();

    // Erase current player
    drawPlayer(ctx, player_x, player_y2, 10, 0xFFFF); // white background

    if ((keys & KEY3_MASK) && player_y2 > 5 && canMoveToL2(player_x, player_y2 - 10))
    	player_y2 -= 10;
    if ((keys & KEY2_MASK) && canMoveToL2(player_x, player_y2 + 10))
    	player_y2 += 10;
    if ((keys & KEY1_MASK) && player_x > 0 && canMoveToL2(player_x - 10, player_y2))
        player_x -= 10;
    if ((keys & KEY0_MASK) && player_x < 310 && canMoveToL2(player_x + 10, player_y2))
        player_x += 10;

    // Draw updated player
    drawPlayer(ctx, player_x, player_y2, 10, LT24_GREEN);

    usleep(100000);
    ResetWDT();
}
void updatePlayer(LT24Ctx_t *ctx) {
    unsigned int keys = getPressedKeys();

    // Erase current player
    drawPlayer(ctx, player_x, player_y, 10, 0xFFFF); // white background

    if ((keys & KEY3_MASK) && player_y > 95 && canMoveToL1(player_x, player_y - 10))
        player_y -= 10;
    if ((keys & KEY2_MASK) && canMoveToL1(player_x, player_y + 10))
        player_y += 10;
    if ((keys & KEY1_MASK) && player_x > 0 && canMoveToL1(player_x - 10, player_y))
        player_x -= 10;
    if ((keys & KEY0_MASK) && player_x < 310 && canMoveToL1(player_x + 10, player_y))
        player_x += 10;

    // Draw updated player
    drawPlayer(ctx, player_x, player_y, 10, LT24_GREEN);

    usleep(100000);
    ResetWDT();

}


