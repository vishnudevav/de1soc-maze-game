/*
 * Maze.h
 *
 *  Created on: 2 May 2025
 *      Author: jenis
 */

#ifndef MAZE_H_
#define MAZE_H_

#define pixel_size 5
#define w1 19
#define h1 15
#define w2 21
#define h2 31

extern int maze1[h1][w1];
extern int maze2[h2][w2];
void generatemaze(void);
void generatemaze_small(void);

#endif /* MAZE_H_ */
