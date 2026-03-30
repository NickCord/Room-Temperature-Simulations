#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

void tempToFile(int M, int N, double temp[M][N]) {
    FILE *file = fopen("mat-sequential.dat", "w");

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            fprintf(file, "%.2f", temp[i][j]);
            if (j < N - 1)
                fprintf(file, "\t");
        }
        fprintf(file, "\n");
    }

    fclose(file);
}

int main(int argc, char* argv[]){

  if (argc < 3) {
    printf("Provide two arguments:\n");
    printf("- Number of rows (example: 256)\n");
    printf("- Number of columns (example: 256)\n");
    exit(1);
  }
  int M = atoi(argv[1]);
  int N = atoi(argv[2]);
  double min = -20;
  double max = 100;
  double wall = 20;
  double epsilon = 0.01;

  //create the room at -20c
  double temp[M][N];
  double temp2[M][N];
  for (int i = 0; i < M; i++){
    for (int j = 0; j < N; j++){
      temp[i][j] = min;
    }
  }

  //set wall temperatures
  for (int j = 0; j < N; j++){
    temp[0][j] = wall;//top
    temp[M-1][j] = wall;//bottom
  }
  for (int i = 0; i < M; i++){
    temp[i][0] = wall;//left
    temp[i][N-1] = wall;//right
  }

  //set heater temperature
  for (int j = N/4; j < N*3/4; j++){
    temp[1][j] = max; //heater
  }

  int iteration = 0;
  bool converge = false;

  clock_t start_time = clock();

  while (!converge){
    iteration++;
    double maxDiff = 0;
    //calculates next iteration of array
    for (int i = 1; i < M-1; i++){
      for (int j = 1; j < N-1; j++){
        if (temp[i][j] == max){ //skips heater
          temp2[i][j] = max;
        }else{
          temp2[i][j] = (temp[i-1][j] + temp[i+1][j] + temp[i][j-1] + temp[i][j+1])/4.0;
          if ((temp2[i][j] - temp[i][j]) > maxDiff)
            maxDiff = temp2[i][j] - temp[i][j];
        }
      }
    }
    //updates main array
    for (int i = 1; i < M-1; i++){
            for (int j = 1; j < N-1; j++){
                    temp[i][j] = temp2[i][j];
            }
    }


    if (maxDiff < epsilon){
      converge = true;
    }
  }

  clock_t end_time = clock();
  double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC * 1000;

  printf("Total iterations: %d\n", iteration);
  printf("Elapsed time: %.2f ms\n", elapsed_time);

  tempToFile(M, N, temp);
  return 0;
}
