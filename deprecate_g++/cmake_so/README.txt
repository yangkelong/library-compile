cmake .. -G "MinGW Makefiles"
make

g++ .\main.cpp -o main -I./build -L./build -lmyMath
