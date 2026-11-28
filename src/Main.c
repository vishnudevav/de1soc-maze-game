#include "Util/watchdog.h"
#include "Util/macros.h"
#include "Util/delay.h"
#include "BasicFont/BasicFont.h"
#include "Util/error.h"
#include "stdio.h"
#include "stdlib.h"
#include <time.h>

#include "FPGA_PIO/FPGA_PIO.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "DE1SoC_SevenSeg/DE1SoC_SevenSeg.h"
#include "DE1SoC_WM8731/DE1SoC_WM8731.h"
#include "DE1SoC_LT24/DE1SoC_LT24.h"
#include "HPS_GPIO/HPS_GPIO.h"
#include "HPS_I2C/HPS_I2C.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "Maze.h"
#include "player.h"
#include <stdlib.h>
#include "audio.h"
#include <math.h>

//maze and player variables
#define jump_size 10
#define hi 14
#define wi 49
int player_x = 0;
int player_y = 95;
int player_y2 =15;

//Maze name array
int name[hi][wi] = {
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,1,1,0,0,0,0,0,0,0,0,1,1,0,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,0},
    {0,1,1,0,0,0,0,0,0,0,0,1,1,0,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,0},
	{0,1,1,1,1,0,0,0,0,1,1,1,1,0,1,1,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,0},
	{0,1,1,1,1,0,0,0,0,1,1,1,1,0,1,1,0,1,0,0,1,0,1,1,0,0,0,0,0,0,0,0,1,1,1,1,1,0,1,1,1,1,0,0,0,0,0,0,0},
	{0,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,0,0,0,1,1,0,1,1,0,0,0,0,0,1,1,1,1,1,1,1,0,0,1,1,1,1,0,0,0,0,0,0,0},
	{0,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,0,1,1,0,1,0,1,1,0,0,0,0,0,1,1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,1,1,0},
	{0,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,0,0,0,0,0,0,1,1,0,0,1,1,1,1,1,1,1,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,0},
	{0,1,1,1,0,0,1,1,0,0,1,1,1,0,1,1,1,1,1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0},
	{0,1,1,1,0,0,1,1,0,0,1,1,1,0,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0},
	{0,1,1,1,0,0,1,1,0,0,1,1,1,0,1,1,1,1,0,0,1,1,1,1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,0},
	{0,1,1,1,0,0,0,0,0,0,1,1,1,0,1,1,1,1,0,0,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,0},
	{0,1,1,1,0,0,0,0,0,0,1,1,1,0,1,1,1,1,0,0,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},

};

void exitOnFail(HpsErr_t status){
if (ERR_IS_ERROR(status)) {
exit((int)status); //Add breakpoint here to catch failure
}
}

// This function is particularly used to write the name "MAZE" on the display on start screen
void drawname(LT24Ctx_t *ctx, int letter_size, int dx, int dy)
{
    unsigned short grey = LT24_makeColour(130, 129, 120);
    for (int i = 0; i < wi; i++) {
        for (int j = 0; j < hi; j++) {
        	int clr = (name[hi - 1 - j][i] == 1) ? grey : 0x0000;

            for (int y_offset = 0; y_offset < letter_size; y_offset++) {
                for (int x_offset = 0; x_offset < letter_size; x_offset++) {
                    int x = dx + j * letter_size + x_offset;
                    int y = dy + i * letter_size + y_offset;
                    LT24_drawPixel(ctx, clr, x, y);
                }
            }
        }
    }
}
//This function is used to print a ASCII character on display of required size
void LT24_drawChar(LT24Ctx_t *ctx, char c, unsigned x, unsigned y, unsigned short textColor, unsigned short bgColor, unsigned scale) {
    if (c < 32 || c > 127) return;  // checking for printable values

    const unsigned char *ptr_to_ascii = BF_fontMap[c - 32];

    for (unsigned row = 0; row < 5; row++) {
        unsigned char rowBits = ptr_to_ascii[row];
        for (unsigned col = 0; col <8; col++) {
            unsigned short color = (rowBits & (1 << (7 - col))) ? textColor : bgColor;
            for (unsigned dy = 0; dy < scale; dy++) {
                for (unsigned dx = 0; dx < scale; dx++) {
                    LT24_drawPixel(ctx, color, x + col * scale + dx, y + row * scale + dy);
                }
            }
        }
    }
}
//This function is used to print out a string on display
void LT24_drawString(LT24Ctx_t *ctx, const char *str, unsigned x, unsigned y, unsigned short textColor, unsigned short bgColor, unsigned scale) {
    while (*str) {
        LT24_drawChar(ctx, *str, x, y, textColor, bgColor,scale);
        y += 6*scale;  // Move to next character position
        str++;
    }
}
// This function is used to print the smaller maze
void drawMaze1(LT24Ctx_t *ctx){
for (int j = 0; j < h1; j++) {
            for (int i = 0; i < w1; i++) {
                int color;
                if (maze1[j][i] == 1)
                	{
                	color= 0x0000;
                	}
                else
                {
                	 color=0xFFFF;
                }

                for (int dy = 0; dy < 10; dy++) {
                    for (int dx = 0; dx < 10; dx++) {
                        int x = i * 10 + dx;
                        int y = 85+j * 10 + dy;

                            LT24_drawPixel(ctx , color,x, y);

                    }
                }
            }
        }
}
// This function is used to print the bigger maze
void drawMaze2(LT24Ctx_t *ctx){
for (int j = 0; j < h2; j++) {
            for (int i = 0; i < w2; i++) {
                int color;
                if (maze2[j][i] == 1)
                	{
                	color= 0x0000;
                	}
                else
                {
                	 color=0xFFFF;
                }

                for (int dy = 0; dy < 10; dy++) {
                    for (int dx = 0; dx < 10; dx++) {
                        int x = i * 10 + dx;
                        int y = 5+j * 10 + dy;

                            LT24_drawPixel(ctx , color,x, y);

                    }
                }
            }
        }
}
// maze arrays and functions
extern int maze1[h1][w1];
extern int maze2[h2][w2];
void generatemaze_small(void);
void generatemaze(void);

// Timer registers (ARM Private Timer)
#define TIMER_BASE       0xFFFEC600
#define TIMER_LOAD       (*(volatile int *)(TIMER_BASE + 0x00))
#define TIMER_CONTROL    (*(volatile int *)(TIMER_BASE + 0x08))
#define TIMER_STATUS     (*(volatile int *)(TIMER_BASE + 0x0C))
//Timer variables
volatile unsigned int level_timer_seconds = 0;
volatile int timer_running = 0;
//variables to record time used to complete the levels
volatile unsigned int scoreL1=0;
volatile unsigned int scoreL2=0;
//hex decimal values for numbers from 0-9
const uint8_t SEGMENT_MAP[10] = {
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F  // 9
};
//this function is used to display timeer on the seven segment display
void display_time(unsigned int seconds) {
    unsigned int min = seconds / 60;
    unsigned int sec = seconds % 60;
    uint32_t value = 0;
    value |= SEGMENT_MAP[sec % 10] << 0;    // HEX0
    value |= SEGMENT_MAP[sec / 10] << 8;    // HEX1
    value |= SEGMENT_MAP[min % 10] << 16;   // HEX2
    value |= SEGMENT_MAP[min / 10] << 24;   // HEX3
    *(volatile uint32_t *)0xFF200020 = value;
}
//This function initializes and enables the timer also setting the seconds variable to 0
void start_level_timer() {
    level_timer_seconds = 0;
    TIMER_LOAD = 225000000; // 1s at your measured frequency (adjust if needed)
    TIMER_CONTROL = (0 << 8) | (0 << 2) | (1 << 1) | (1 << 0); // Enable, auto-reload
    timer_running = 1;
    display_time(0);
}
//This function disables the timer
void stop_level_timer() {
    TIMER_CONTROL = 0; // Disable timer
    timer_running = 0;

}
// Timer is updated after everytime the status flag goes high calls display_time function
void update_level_timer() {
    if (timer_running && (TIMER_STATUS & 0x1)) {
        TIMER_STATUS = 0x1; // Clear interrupt
        level_timer_seconds++;
        display_time(level_timer_seconds);
    }
}
//this function calculates time in minutes and seconds and prints it on display after converting it into a string
void calctime(int score, LT24Ctx_t *ctx, unsigned x, unsigned y, unsigned short textColor, unsigned short bgColor, unsigned scale) {
    int minutes = score / 60;
    int seconds = score % 60;

    char timeString[16];
    sprintf(timeString, "%02d:%02d", minutes, seconds);

    LT24_drawString(ctx, timeString, x, y, textColor, bgColor, scale);
}
//main loop function
int main(void) {
//Variables
	FPGAPIOCtx_t* gpio1;
	LT24Ctx_t* lt24;
	HPSGPIOCtx_t* gpio;
	WM8731Ctx_t* audio;
	HPSI2CCtx_t* hpsi2c;

unsigned int bt3 = 0;
//Initialise the GPIO1 port
exitOnFail(FPGA_PIO_initialise(LSC_BASE_GPIO_JP1 , LSC_CONFIG_GPIO , &gpio1));
//Initialise the LCD Display.
exitOnFail(LT24_initialise(&gpio1->gpio,NULL,&lt24));

//Initializations for audio output and I2C
exitOnFail(HPS_GPIO_initialise(LSC_BASE_ARM_GPIO, ARM_GPIO_DIR, ARM_GPIO_I2C_GENERAL_MUX, 0, &gpio));
exitOnFail(HPS_I2C_initialise(LSC_BASE_I2C_GENERAL, I2C_SPEED_STANDARD, &hpsi2c));
exitOnFail(WM8731_initialise(LSC_BASE_AUDIOCODEC, &hpsi2c->i2c, &audio));

usleep(500000);
ResetWDT();
//start screen display
LT24_clearDisplay(lt24, LT24_CYAN);                                            //
LT24_drawString(lt24, "Welcome", 200, 125, 0x0000, LT24_CYAN,2);               //
LT24_drawString(lt24, "to", 175, 150, 0x0000, LT24_CYAN,2);                    // Start screen
drawname(lt24, 5, 95, 40);   // title array printing                                                  //
LT24_drawString(lt24, "Press (3) to Start", 60, 55, 0x0000, LT24_CYAN,2);      //

//Check if key3 is pressed
while (1){
	bt3 = getPressedKeys();
	if (bt3 & 0x8) {
		LT24_clearDisplay(lt24, LT24_CYAN);
break;

    }
ResetWDT();
}
//------------------------LEVEL 1-------------------------------//
srand(time(NULL));
generatemaze_small();//Maze level 1 generation
usleep(500000);
ResetWDT();
LT24_drawString(lt24, "LEVEL 1", 100, 60, 0x0000,LT24_CYAN,5);
usleep(500000);
LT24_clearDisplay(lt24, LT24_CYAN);
drawMaze1(lt24);//Maze level 1 printing
LT24_drawString(lt24, "MAZE GAME", 215, 110, LT24_RED, LT24_CYAN,2);
drawPlayer(lt24, 0, 95, jump_size,LT24_GREEN);

// ---- TIMER START ----
start_level_timer();
// ---- TIMER START ----

while (1) {
    updatePlayer(lt24);//Updating player for level1
    update_level_timer(); // <-- Add this line!
    if (check_if_win1()) {
        stop_level_timer();// <-- Stop timer on win
        scoreL1=level_timer_seconds;//update level 1 time
        playwin(audio);//Wining audio
        LT24_drawString(lt24, "YOU WIN!", 100, 40,  LT24_BLUE, 0x0000, 5);
        break;
    }
}

   LT24_drawString(lt24, "Press (3) for Next", 45, 45, 0xFFFF, 0x0000,2);// to continue

   while (1){
   	bt3 = getPressedKeys();
   	if (bt3 & 0x8) {
   		LT24_clearDisplay(lt24, LT24_CYAN);
   break;

       }
   ResetWDT();
   }
   //------------------------LEVEL 2-------------------------------//
srand(time(NULL));
generatemaze();//Maze level 2 generation
usleep(500000);
ResetWDT();
LT24_drawString(lt24, "LEVEL 2", 100, 60, 0x0000,LT24_CYAN,5);
usleep(500000);
LT24_clearDisplay(lt24, LT24_CYAN);
drawMaze2(lt24);//Maze level 2 printing
LT24_drawString(lt24, "MAZE GAME", 215, 110, LT24_RED, LT24_CYAN,2);
player_x=0;
drawPlayer(lt24, 0, 15, jump_size,LT24_GREEN);

// ---- TIMER START ----
start_level_timer();
// ---- TIMER START ----

while (1) {
    updatePlayer2(lt24);//Updating player for level2
    update_level_timer(); // <-- Add this line!
    if (check_if_win2()) {
        stop_level_timer(); // <-- Stop timer on win
        scoreL2=level_timer_seconds;//update level 2 time
        playwin(audio);//Wining audio
        LT24_drawString(lt24, "YOU WIN!", 100, 40,  LT24_BLUE, 0x0000, 5);
        break;
    }
}
usleep(500000); //delay
LT24_clearDisplay(lt24, LT24_CYAN);                                          //
LT24_drawString(lt24, "GAME OVER", 200, 60, LT24_RED, LT24_CYAN,4);          //
LT24_drawString(lt24, "TIME", 150, 140, 0x0000, LT24_CYAN,3);                //
LT24_drawString(lt24, "Level 1", 120, 40, 0x0000, LT24_CYAN,2);              //  End screen
LT24_drawString(lt24, "Level 2", 120, 200, 0x0000, LT24_CYAN,2);             //
calctime(scoreL1, lt24, 80, 50, 0x0000, LT24_CYAN, 2);  //Print time level 1 //
calctime(scoreL2, lt24, 80, 210, 0x0000, LT24_CYAN, 2); //print time level 2 //
return 0;

}
