//#include <windows.h>
//#include <iostream>
//
//#include <random>
//
//
//using namespace std;
//
//int terrain[10][18];
//std::random_device rd;
//std::mt19937 gen(rd());
//
//std::uniform_int_distribution<> row(0, 9);
//std::uniform_int_distribution<> col(0, 17);
//std::uniform_int_distribution<> terrainNum(2, 5);
//std::uniform_int_distribution<> direction(0, 10);
//std::uniform_int_distribution<> grow(0, 3);
//
//void generateTerrain(int type){
//    int numOfForests = terrainNum(gen);
//
//    for (int i = 0; i < numOfForests; i++){
//        int max = (90/type/numOfForests);
//        if(max<20){
//            max = 20;
//        }
//        std::uniform_int_distribution<> terrainSize(10, max);
//        int forestSize = terrainSize(gen);
//
//        int currentRow = row(gen);
//        int currentCol = col(gen);
//        while(terrain[currentRow][currentCol] != 0){
//            currentRow = row(gen);
//            currentCol = col(gen);
//        }
//
//        for(int j = 0; j<forestSize; j++){
//            switch (grow(gen)){
//            case 0:
//                currentRow--;
//                if(currentRow<0){
//                    currentRow++;
//                }
//                break;
//            case 1:
//                currentRow++;
//                if(currentRow>10){
//                    currentRow--;
//                }
//                break;
//            case 2:
//                currentCol--;
//                if(currentCol<0){
//                    currentCol++;
//                }
//                break;
//            case 3:
//                currentCol++;
//                if(currentCol<17){
//                    currentCol--;
//                }
//                break;
//            }
//            if(terrain[currentRow][currentCol] != 0){
//                j--;
//            }
//            if(terrain[currentRow][currentCol] != 0 && (terrain[currentRow-1][currentCol]!=0 || currentRow-1<0) && (terrain[currentRow+1][currentCol]!=0 || currentRow+1>9) && (terrain[currentRow][currentCol-1]!=0 || currentCol-1<0) && (terrain[currentRow][currentCol+1]!=0 || currentCol+1>17)){
//                j=forestSize;
//            }
//            terrain[currentRow][currentCol] = type;
//        }
//
//        for (int i = 0; i < (sizeof(terrain) / sizeof(terrain[0])); i++){
//            for (int j = 0; j < (sizeof(terrain[0]) / sizeof(terrain[0][0])); j++){
//                switch(terrain[i][j]){
//                    case 0:
//                        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10);
//                        break;
//                    case 1:
//                        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 14);
//                        break;
//                    case 2:
//                        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 3);
//                        break;
//                    case 3:
//                        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
//                        break;
//                }
//                cout << terrain[i][j];
//            }
//            cout << endl;
//        }
//        cout << endl;
//
//
//
//    }
//}
//
//void generatePath(){
//    int currentRow = row(gen);
//    int currentCol = 0;
//
//    terrain[currentRow][currentCol] = 1;
//
//    while(currentCol < 17){
//        switch(direction(gen)){
//            case 0:
//            case 1:
//            case 2:
//                currentRow--;
//                if(currentRow < 0){
//                    currentRow+=2;
//                }
//                break;
//            case 3:
//            case 4:
//            case 5:
//                currentRow++;
//                if(currentRow > 10){
//                    currentRow-=2;
//                }
//                break;
//            default:
//                currentCol++;
//                break;
//        }
//        
//        terrain[currentRow][currentCol] = 1;
//    }
//}
//
//int main()
//{
//    
//    generateTerrain(2);
//    generateTerrain(3);
//
//    generatePath();
//
//    for (int i = 0; i < (sizeof(terrain) / sizeof(terrain[0])); i++){
//        for (int j = 0; j < (sizeof(terrain[0]) / sizeof(terrain[0][0])); j++){
//            switch(terrain[i][j]){
//                case 0:
//                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10);
//                    break;
//                case 1:
//                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 14);
//                    break;
//                case 2:
//                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 3);
//                    break;
//                case 3:
//                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
//                    break;
//            }
//            cout << terrain[i][j];
//        }
//        cout << endl;
//    }
//}

