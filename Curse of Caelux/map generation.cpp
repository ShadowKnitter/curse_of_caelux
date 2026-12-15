#include <windows.h>
#include <iostream>

#include <random>


using namespace std;

int terrain[10][18]; //{ { 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 } };

std::random_device rnd;
std::mt19937 genr(rnd());

std::uniform_int_distribution<> row(0, 8);
std::uniform_int_distribution<> col(0, 16);
std::uniform_int_distribution<> terrainNum(3, 6);
std::uniform_int_distribution<> direction(0, 10);
std::uniform_int_distribution<> grow(0, 3);

void generateTerrain(int type){
    int numOfTerrain = terrainNum(genr);

    for (int i = 0; i < numOfTerrain; i++){
        int max = (90/numOfTerrain);
        if(max<20){
            max = 20;
        }
        std::uniform_int_distribution<> terrainSize(10, max);
        int currentSize = terrainSize(genr);

        int currentRow = row(genr);
        int currentCol = col(genr);
        while(terrain[currentRow][currentCol] != 0){
            currentRow = row(genr);
            currentCol = col(genr);
        }

        for(int j = 0; j<currentSize; j++){
            switch (grow(genr)){
            case 0:
                currentRow--;
                if(currentRow<0){
                    currentRow++;
                }
                break;
            case 1:
                currentRow++;
                if(currentRow>8){
                    currentRow--;
                }
                break;
            case 2:
                currentCol--;
                if(currentCol<0){
                    currentCol++;
                }
                break;
            case 3:
                currentCol++;
                if(currentCol>16){
                    currentCol--;
                }
                break;
            }
            if(terrain[currentRow][currentCol] != 0){
                j--;
            }
            if(terrain[currentRow][currentCol] != 0 && (terrain[currentRow-1][currentCol]!=0 || currentRow-1<0) && (terrain[currentRow+1][currentCol]!=0 || currentRow+1>9) && (terrain[currentRow][currentCol-1]!=0 || currentCol-1<0) && (terrain[currentRow][currentCol+1]!=0 || currentCol+1>17)){
                j=currentSize;
            }
            terrain[currentRow][currentCol] = type;
            terrain[currentRow+1][currentCol] = type;
            terrain[currentRow][currentCol+1] = type;
            terrain[currentRow+1][currentCol+1] = type;
        }
    }
}

void generatePath(){
    int currentRow = row(genr);
    int currentCol = 0;

    terrain[currentRow][currentCol] = 1;
    terrain[currentRow + 1][currentCol] = 1;
    terrain[currentRow][currentCol + 1] = 1;
    terrain[currentRow + 1][currentCol + 1] = 1;

    while(currentCol < 16){
        switch(direction(genr)){
            case 0:
            case 1:
            case 2:
                currentRow--;
                if(currentRow < 0){
                    currentRow+=2;
                }
                break;
            case 3:
            case 4:
            case 5:
                currentRow++;
                if(currentRow > 8){
                    currentRow-=2;
                }
                break;
            default:
                currentCol++;
                break;
        }
        
        terrain[currentRow][currentCol] = 1;
        terrain[currentRow+1][currentCol] = 1;
        terrain[currentRow][currentCol+1] = 1;
        terrain[currentRow+1][currentCol+1] = 1;
    }
}

void generateMap()
{
    generateTerrain(2);
    generateTerrain(3);
    generatePath();
}