#include <iso646.h>
#include <iostream>
#include <math.h>
#include <stdlib.h>
#include <vector>

using namespace std;

#define white 0            // Empty
#define green 1            // Tree (can burn)
#define red 2              // Burning at this step
#define black 3            // Already burned

using namespace std;

//Gets the box already filled, returns ttotal, tmin is passed by reference, returns 0 if there is no aggregate
int queimar (vector<int>& box, int N, int& tmin)
{  //vector<int>& makes permanent changes by passing the memory address 

  int indice,icounter, jcounter; //counters, i = lines, j = columns

  int ttotal =0;
  bool stop=false, agreg=false;

  tmin=0;

//2.2

  //burn the first line
    for(int i=0; i<N; i++){
    if (box[i]==green) //if there is a tree
      box[i]=red; //burn it
    }

 // Algoritmo of while loop:
 //1. turn the red cells from the first line to black and go through each cell looking for neighbors of red cells
 // 2. Transform green cells neighboring red cells into red
 //2.1 add a time step
 //3. The transformed cells become black and it goes through the cells again to turn the neighbors of the black cells into red
 //4. Repeat this cycle until it reaches the top of the grid (or until there are no more red cells)

  while (!stop){ //while there are still red cells to burn

        //Turn red cells to black
         for (icounter=0; icounter<N; icounter++){
	        for (jcounter=0; jcounter<N; jcounter++){

		        if (box[icounter+jcounter*N]==red){
		          box[icounter+jcounter*N]=black;
            }

			    }
		    }
         // Verify if the square of a line has occupied neighbors ==1
         for (jcounter=0; jcounter<N; jcounter++) { //lines, goes through the y-axis
          for (icounter=0; icounter<N; icounter++){ //columns, goes through the x-axis

            //Row below/above: icounter + (jcounter -/+ 1) * N
            //Column left/right: (icounter -/+ 1) + jcounter * N

		        if (box[icounter + jcounter * N] == green and  //my cell is a tree
              ((jcounter != (N - 1) and box[icounter + (jcounter + 1) * N] == black) or
              (jcounter != 0 and box[icounter + (jcounter - 1) * N] == black) or
              (icounter != (N - 1) and box[(icounter + 1) + jcounter * N] == black) or
              (icounter != 0 and box[(icounter - 1) + jcounter * N] == black))) {
                box[icounter + jcounter * N] = red;
              }

          }
        }

    stop=true;
    for (icounter=0; icounter<N*N; icounter++) { //verify if there are still red cells burning
	 			if (box[icounter]==red) {
	 				stop=false;
 	 			}
     }

     ttotal++;
     // Check if the last line has a burning cell the first time it reaches the other side
      if (!agreg) {
        for (icounter = ((N * N) - N); icounter < N * N; icounter++) {
          if (box[icounter] == red) {
            tmin = ttotal;
            agreg = true;
          }
        }
      }
    }

 return ttotal;

}
