#include <iostream.h>

void main(void)
{
   int i, j;
   int mat1[4][4] = { {1}, {0, 1}, {0, 0, 1}, {0, 0, 0, 1} };
   int mat2[4][4] = { {1}, {2, 3}, {4, 5, 6}, {7, 8, 9, 10} };

   cout << "\n";
   for(i=0; i<4; i++) {
      for(j=0; j<4; j++) {
	  cout << mat1[i][j] << " ";
      }
      cout << "\n";
   }

   cout << "\n";
   for(i=0; i<4; i++) {
      for(j=0; j<4; j++) {
	  cout << mat2[i][j] << " ";
      }
      cout << "\n";
   }
}