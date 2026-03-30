#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>

#define WALL_TEMP 20.0
#define HEATER_TEMP 100.0
#define MIN_TEMP -20.0

//kernal to calculate next iteration of array
__global__ void iterate(double *temp_in, double *temp_out, int M, int N){
    int i = blockIdx.y * blockDim.y + threadIdx.y; // row
    int j = blockIdx.x * blockDim.x + threadIdx.x; // col

    //check if thread is within the bounds of the array
    if (i >= M || j >= N)
        return;

    //skip walls
    if (i == 0 || i == M - 1 || j == 0 || j == N - 1) {
        temp_out[i * N + j] = temp_in[i * N + j]; // keep walls unchanged
        return;
    }

    int idx = i * N + j;

    if (temp_in[idx] == HEATER_TEMP) {
        temp_out[idx] = HEATER_TEMP; //do not change heater temps
    } else {
        temp_out[idx] = (temp_in[(i - 1) * N + j] + temp_in[(i + 1) * N + j] + temp_in[i * N + (j - 1)] + temp_in[i * N + (j + 1)]) / 4.0;
    }
}


void tempToFile(int M, int N, double* temp) {
    FILE *file = fopen("mat-parallel.dat", "w");

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            fprintf(file, "%.2f", temp[i*N + j]);
            if (j < N - 1)
                fprintf(file, "\t");
        }
        fprintf(file, "\n");
    }

    fclose(file);
}

int main(int argc, char* argv[]){

  if (argc < 8) {
    printf("Provide seven arguments:\n");
    printf("- Number of rows (example: 256)\n");
    printf("- Number of columns (example: 256)\n");
    printf("- Number of iterations\n");
    printf("- Block size X (example: 32)\n");
    printf("- Block size Y (example: 32)\n");
    printf("- Grid size X (example: 32)\n");
    printf("- Grid size Y (example: 32)\n");
    exit(1);
  }
  int M = atoi(argv[1]);
  int N = atoi(argv[2]);
  int iterations = atoi(argv[3]);
  int blockDimX = atoi(argv[4]);
  int blockDimY = atoi(argv[5]);
  int gridDimX = atoi(argv[6]);
  int gridDimY = atoi(argv[7]);

  //calculates grid size if not provided
  if (gridDimX == 0) {
      gridDimX = (N + blockDimX - 1) / blockDimX;
  }
  if (gridDimY == 0) {
    gridDimY = (M + blockDimY - 1) / blockDimY;
  }
  size_t size = M * N * sizeof(double);

  //allocate temp memory
  double *temp1 = (double*)malloc(size);
  double *temp2 = (double*)malloc(size);

  //create the room at -20c
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
        temp1[i*N + j] = MIN_TEMP;
    }
  }

  //set wall temps(top and bottom rows)
  for (int j = 0; j < N; j++) {
    temp1[0*N + j] = WALL_TEMP;//top
    temp1[(M-1)*N + j] = WALL_TEMP;//bottom
  }
  //set wall temps(left and right columns)
  for (int i = 0; i < M; i++) {
    temp1[i*N + 0] = WALL_TEMP; //left
    temp1[i*N + (N-1)] = WALL_TEMP;//right
  }

  //set heater temperature
  for (int j = N/4; j < 3*N/4; j++) {
    temp1[1*N + j] = HEATER_TEMP;
  }
  //copy temp1 to temp2
  memcpy(temp2, temp1, size);

  //allocate device memory
  double* d_temp1;
  double* d_temp2;
  cudaMalloc(&d_temp1, size);
  cudaMalloc(&d_temp2, size);

  //copy initialized temps to device
  cudaMemcpy(d_temp1, temp1, size, cudaMemcpyHostToDevice);
  cudaMemcpy(d_temp2, temp2, size, cudaMemcpyHostToDevice);

  dim3 block(blockDimX, blockDimY);
  dim3 grid(gridDimX, gridDimY);

  //times the process
  cudaEvent_t startEvent, stopEvent;
  cudaEventCreate(&startEvent);
  cudaEventCreate(&stopEvent);
  cudaEventRecord(startEvent, 0);

  for (int iter = 0; iter < iterations; iter++) {
    iterate<<<grid, block>>>(d_temp1, d_temp2, M, N);
    //wait for all threads to finish
    cudaDeviceSynchronize();

    //swap pointers
    double* tmp = d_temp1;
    d_temp1 = d_temp2;
    d_temp2 = tmp;
  }

  cudaEventRecord(stopEvent, 0);
  cudaEventSynchronize(stopEvent);
  float elapsedTimeMs = 0.0f;
  cudaEventElapsedTime(&elapsedTimeMs, startEvent, stopEvent);

  //copy result back to host
  cudaMemcpy(temp1, d_temp1, size, cudaMemcpyDeviceToHost);

  printf("Total computation time: %.2f ms\n", elapsedTimeMs);
  tempToFile(M, N, temp1);


  //free memory
  free(temp1);
  free(temp2);
  cudaFree(d_temp1);
  cudaFree(d_temp2);
  cudaEventDestroy(startEvent);
  cudaEventDestroy(stopEvent);

  return 0;
}
