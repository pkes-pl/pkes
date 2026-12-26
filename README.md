## This is package that enable solving 3sat expressions.
### Steps to run program
#### 1. Install python
#### 2. Install numpy with: python -m pip install numpy
#### 3. Compile c on windows using mingw:
    gcc -shared -O3 -o ./exclude.dll exclude.c
#### To test all possible assignments use:
    python pkes.py -f filename_250.cnf -c 250 -i 0,1,2,3,40,50
#### To test only subset of possible solutions use:
    python pkes.py -f filename_250.cnf -c 250 -i 0,1,2,3,40,150 -v 0,0,0,0,0,1
### Now algorithm consumes a lot of memory. In future there will be parameter that reduces memory consumption. But algorithm will work slower.
