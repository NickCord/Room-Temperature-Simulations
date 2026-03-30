%%writefile simulation.cpp 
#include <opencv2/core.hpp> 
#include <opencv2/imgcodecs.hpp> 
#include <opencv2/highgui.hpp> 
#include <stdio.h> 
 
using namespace cv; 
 
void temp_colour(double min, double max, double temp, uchar* pixel) { 
  double mid = (max + min) / 2.0; 
  if (temp <= mid){//less than or equal to middle temp  
    double alpha = (temp - min) / (mid - min); 
      pixel[0] = uchar(255 * alpha);//b 
      pixel[1] = 255;//g 
      pixel[2] = uchar(255 * alpha); //r 
  }else{ 
    double alpha = (temp - mid) / (max - mid); 
      pixel[0] = uchar(255 * (1-alpha));//b 
      pixel[1] = uchar(255 * (1-alpha));//g 
      pixel[2] = 255; //r 
  } 
} 
 
int main(int argc, char* argv[]){ 
  int M, N; 
  Mat img; 
 
  if (argc < 3) { 
    printf("Provide two arguments:\n"); 
    printf("- Number of rows (example: 256)\n"); 
    printf("- Number of columns (example: 256)\n"); 
    exit(1); 
  } 
  M = atoi(argv[1]); 
  N = atoi(argv[2]); 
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
 
  img = Mat(M, N, CV_8UC3, Scalar(255, 255, 255)); 
  //creates starting image 
  for (int i = 0; i < M; i++){ 
    for (int j = 0; j < N; j++){ 
      uchar* pixel = &img.data[i * img.step[0] + j * img.step[1]]; 
      temp_colour(min, max, temp[i][j], pixel); 
    } 
  } 
  imwrite("starting_display.png", img);
  String name = "colour display";
  imshow(name, img); 
 
  bool converge = false; 
  while (!converge){ 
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
 
    //updates image 
    for (int i = 0; i < M; i++){ 
      for (int j = 0; j < N; j++){ 
        uchar* pixel = &img.data[i * img.step[0] + j * img.step[1]]; 
        temp_colour(min, max, temp[i][j], pixel); 
      } 
    } 
    imshow(name, img); 
 
 
    if (maxDiff < epsilon){ 
      converge = true; 
    } 
  } 
   
  imwrite("final_display.png", img);  
  return 0; 
} 
 
