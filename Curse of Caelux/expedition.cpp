#include "map generation.h"
#include "characters.h"
#include <string>
#include <random>


std::random_device ran;
std::mt19937 gener(ran());

std::uniform_int_distribution<> lvlDiff(-1, 1);

int currentRound = 0;//code these 2 vars later
int avgLvl = 1;

int numOfEnemies = 0;
Character enemies[50];

void newExpedition() {
	generateMap();

	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 18; j++) {
			charSpots[i][j] = 0;
		}
	}

	numOfEnemies = numOfUnits - 2 + currentRound;
	if (numOfEnemies > 49) {
		numOfEnemies = 49;
	}
	else if (numOfEnemies < 1) {
		numOfEnemies = 1;
	}

	for (int i = 0; i < numOfEnemies; i++) {
		enemies[i] = Character("Shadow", (avgLvl + lvlDiff(gener)));
	}
}