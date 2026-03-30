NOTE: All programs were created and tested in google colab

To compile simulation.cpp we need to run the following commands in the shell:
nvcc simulation.cpp -o simulation `pkg-config --cflags --libs opencv4`
./simulation r c
where r is the number of rows
and c is the number of columns
After running the program, it will create a starting_display.png and final_display.png.

To compile and execute sequential.c we need to run the following commands in the shell:
gcc sequential.c -o sequential
./sequential r c
where r is the number of rows you want
and c is the number of columns you want
The program will return the total number of iterations and the elapsed time, and create mat-sequential.dat (the values of each square in the room)

To compile and execute parallel.cu we need to run the following commands in the shell:
nvcc -arch=compute_75 -code=sm_75 parallel.cu -o parallel
./parallel r c i blockx blocky dimx dimy
where r is the number of rows
c is the number of columns
i is the number of iterations
blockx is the size of the 2d block x axis
blocky is the size of the 2d block y axis
gridx is the size of the 2d grid x axis
gridy is the size of the 2d grid y axis
The program will return the total computation time and create mat-parallel.dat (the values of each square in the room)

To compare the two final temperatures we write the following command:
diff mat-sequential.dat mat-parallel.dat

table of comparison
M x N Size  Iterations  Grid (X×Y)  Block (X×Y)  Sequential Time (ms)  Parallel Time (ms)
128×128     3197        4×4         32×32        666.76                54.03               
256×256     2767        8×8         32×32        2348.32               65.32              
256×256     2767        0×0         32×32        2348.32               60.03              
512×512     2903        16×16       32×32        10310.78              152.78              
512x512     2903        8x8         32×32        10310.78              63.19             
