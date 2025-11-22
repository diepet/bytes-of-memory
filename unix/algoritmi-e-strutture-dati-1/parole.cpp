#include <iostream.h>
#include <string.h>

int partition(char **list, int p, int r);
void quicksort(char **list, int p, int r);
void swap(char *a, char *b);

void main(void)
{
    int i;



//    quicksort(array, 0, 3);

    cout << "\n";
//    for(i=0; i<4; i++)  cout << array[i] << "\n";
    cout << "\n";
}

int partition(char **list, int p, int r)
{
    char *x = new char[strlen(list[p]) + 1];
    int i = p - 1, j = r + 1;

    strcpy(x, list[p]);
    for(;;) {
	       do {
		    j--;
	       } while(strcmp(list[j], x) > 0);

	       do {
		    i++;
	       } while(strcmp(list[i], x) < 0);

	       if(i < j)
		   swap(list[i], list[j]);
	       else {
		   delete [] x;
		   return j;
	       }
    }
}

void quicksort(char **list, int p, int r)
{
    if(p < r) {
	int q = partition(list, p, r);
	quicksort(list, p, q);
	quicksort(list, q + 1, r);
    }
}

void swap(char *a, char *b)
{
    char temp[256];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}