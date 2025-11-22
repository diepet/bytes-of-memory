# include <stdio.h>

# define LIM_INF 0
# define LIM_SUP 100
# define STEP 5 

double Celsius_To_Fahrenheit(double);

main()
{
   int c;

   printf("Lista di valori in gradi Celsius a Fahrenheit\n");
   printf("Celsius  Fahrenheit\n");
   for(c=LIM_INF; c<=LIM_SUP; c++)
      printf("%-7d  %g\n", c, Celsius_To_Fahrenheit(c));
}

double Celsius_To_Fahrenheit(double c)
{
   return(9.0 / 5.0 * c + 32);
}