/*
 * Maze.c
 *
 *  Created on: 29-APRIL-2025
 *      Author: jenis
 */
#include <stdlib.h>
#include <time.h>
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "DE1SoC_LT24/DE1SoC_LT24.h"


#define pixel_size 10
#define w1 19
#define h1 15
#define w2 21
#define h2 31



LT24Ctx_t* lt24;
int maze1[h1][w1];
int maze2[h2][w2];

const int dx[4]={1,-1,0,0};
const int dy[4]={0,0,1,-1};



 void rearrange(int *array, int size)
 {
	 for (int i=size-1;i>0;i--)
	 {
		 int j=rand()%(i+1);
		 int temp=array[i];
		 array[i]=array[j];
		 array[j]=temp;
	 }
 }

 void process(int i,int j)
 {
	 int dirn[4]={0,1,2,3};
     rearrange(dirn,4);
     for(int k=0;k<4;k++)
     {
    	int dirs=dirn[k];
    	int xi=i+dx[dirs]*2;
    	int yj=j+dy[dirs]*2;
    	if(xi>0&&yj>0&&xi<w2&&yj<h2&&maze2[yj][xi]==1)
    	{
           maze2[j+dy[dirs]][i+dx[dirs]]=0;
           maze2[yj][xi]=0;
           process(xi,yj);
    	}
     }
    }
 void processsmall(int i,int j)
 {
	 int dirn[4]={0,1,2,3};
     rearrange(dirn,4);
     for(int k=0;k<4;k++)
     {
    	int dirs=dirn[k];
    	int xi=i+dx[dirs]*2;
    	int yj=j+dy[dirs]*2;
    	if(xi>0&&yj>0&&xi<w1&&yj<h1&&maze1[yj][xi]==1)
    	{
           maze1[j+dy[dirs]][i+dx[dirs]]=0;
           maze1[yj][xi]=0;
           processsmall(xi,yj);
    	}
     }
    }

    void generatemaze()
    {
        for (int j = 0; j <h2; j++) {
            for (int i = 0; i < w2; i++) {
                maze2[j][i] = 1;
            }
        }

        // Start from (1,1)
        maze2[1][1] = 0;
        process(1, 1);

        // Entry and exit
        maze2[1][0]=0;
        maze2[h2-10][w2-1]=0;
   }

    void generatemaze_small()
        {
            for (int j = 0; j <h1; j++) {
                for (int i = 0; i < w1; i++) {
                    maze1[j][i] = 1;
                }
            }

            // Start from (1,1)
            maze1[1][1] = 0;
            processsmall(1, 1);

            // Entry and exit
            maze1[1][0]=0;
            maze1[h1-10][w1-1]=0;
       }


