#include <string>
#include <random>
#include <unordered_map>
#include "map generation.h"

inline int charSpots[10][18];
inline int numOfUnits = 0;


inline std::random_device rd;
inline std::mt19937 gen(rd());

inline std::uniform_int_distribution<> randMvt(4, 6);
inline std::uniform_int_distribution<> placeLocation(1, 50);

inline std::uniform_int_distribution<> randProf(0, 6);
inline std::uniform_int_distribution<> accelStats(0, 3);


struct Character {
	std::string currentAction = "Idle";

	std::string name;

	int lvl = 1;

	int mvt;

	int weaponDmg;//implement these
	int magicDmg;//implement these

	std::unordered_map<std::string, int> stats = {
		{ "hp",0 },
		{ "str",0 },
		{ "def",0 },
		{ "mag",0 },
		{ "res",0 },
		{ "spd",0 },
		{ "dex",0 },
		{ "lck",0 }
	};

	int location[2];

	std::string profs[4];
	std::string notProfs[4];


	Character(std::string name, int lvl, int classNum, int row, int col, int hp, int mvt, int str, int def, int mag, int res, int spd, int dex, int lck) {
		this->name = name;

		this->lvl = lvl;
		this->mvt = mvt;

		this->location[0] = col;
		this->location[1] = row;
		charSpots[col][row] = 1;

		stats["hp"] = hp;
		stats["str"] = str;
		stats["def"] = def;
		stats["mag"] = mag;
		stats["res"] = res;
		stats["spd"] = spd;
		stats["dex"] = dex;
		stats["lck"] = lck;

		setProfs(classNum);
	}

	Character(std::string name, int lvl, int classNum, int hp, int mvt, int str, int def, int mag, int res, int spd, int dex, int lck) {
		for (int j = 0; j < 10; j++) {
			for (int i = 0; i < 10; i++) {
				if (terrain[i][j] == 1 && charSpots[i][j] == 0) {
					Character(name, lvl, classNum, i, j, hp, mvt, str, def, mag, res, spd, dex, lck);
					numOfUnits++;

				}
			}
		}
	}

	Character(std::string name, int Lvl) {
		this->name = name;
		mvt = randMvt(gen);

		bool placeNext = false;
		bool placed = false;
		while (!placed) {
			for (int j = 17; j > 9; j--) {
				for (int i = 0; i < 10; i++) {
					if (placeLocation(gen) == 50 || placeNext) {
						if (terrain[i][j] != 3 && charSpots[i][j] == 0) {
							location[0] = j;
							location[1] = i;
							charSpots[i][j] = 1;
							placeNext = false;
							placed = true;
						}
						else {
							placeNext = true;
						}
					}
				}
			}
		}

		setProfs(randProf(gen));

		while (lvl < Lvl) {
			levelUp();
		}
	}
	Character() {
		name = "Shadow";
		lvl = 0;
	}

	std::string getName() {
		return name;
	}
	std::string getCurrentAction() {
		return currentAction;
	}

	void updateLocation(int row, int col) {
		charSpots[location[0]][location[1]] = 0;
		location[0] = col;
		location[1] = row;
		charSpots[col][row] = 1;
	}

	void takePhysDmg(int dmg) {
		stats["hp"] -= dmg / 1 + (stats["def"] / 100);
	}
	void takeMagDmg(int dmg) {
		stats["hp"] -= dmg / 1 + (stats["res"] / 100);
	}

	int physAttack() {
		return weaponDmg * 1 + (stats["str"] / 100);
	}
	int magAttack() {
		return magicDmg * 1 + (stats["mag"] / 100);
	}

	int avoidChance() { //the hit chance will be attacker dex/defender spd * 50
		return stats["spd"];
	}

	int hitChance() { //the hit chance will be attacker dex/defender spd * 50
		return stats["dex"];
	}

	int critChance() {
		return stats["lck"] / 10;
	}

	void levelUp() {
		lvl++;

		int firstStat = accelStats(gen);
		stats[profs[firstStat]] += lvl / 2;

		int secondStat = accelStats(gen);
		while (secondStat == firstStat) {
			secondStat = accelStats(gen);
		}
		stats[profs[secondStat]] += lvl / 2;

		for (int i = 0; i < 4; i++) {
			if (i != firstStat && i != secondStat) {
				stats[profs[i]] += lvl / 3;
			}
		}

		firstStat = accelStats(gen);
		stats[notProfs[firstStat]] += lvl / 3;

		secondStat = accelStats(gen);
		while (secondStat == firstStat) {
			secondStat = accelStats(gen);
		}
		stats[notProfs[secondStat]] += lvl / 3;

		for (int i = 0; i < 4; i++) {
			if (i != firstStat && i != secondStat) {
				stats[notProfs[i]] += lvl / 4;
			}
		}

	}

	void setProfs(int classNum) {
		switch (classNum) {
		case 0: //Warrior
			profs[0] = "str";
			profs[1] = "def";
			profs[2] = "spd";
			profs[3] = "lck";
			notProfs[0] = "hp";
			notProfs[0] = "mag";
			notProfs[0] = "res";
			notProfs[0] = "dex";
			break;
		case 1: //Wizard
			profs[0] = "mag";
			profs[1] = "res";
			profs[2] = "spd";
			profs[3] = "dex";
			notProfs[0] = "hp";
			notProfs[0] = "str";
			notProfs[0] = "def";
			notProfs[0] = "lck";
			break;
		case 2: //Armored Knight
			profs[0] = "str";
			profs[1] = "def";
			profs[2] = "spd";
			profs[3] = "lck";
			notProfs[0] = "hp";
			notProfs[0] = "mag";
			notProfs[0] = "res";
			notProfs[0] = "dex";
			break;
		case 3: //Bishop
			profs[0] = "str";
			profs[1] = "def";
			profs[2] = "spd";
			profs[3] = "lck";
			notProfs[0] = "hp";
			notProfs[0] = "mag";
			notProfs[0] = "res";
			notProfs[0] = "dex";
			break;
		case 4: //Monk
			profs[0] = "str";
			profs[1] = "def";
			profs[2] = "spd";
			profs[3] = "lck";
			notProfs[0] = "hp";
			notProfs[0] = "mag";
			notProfs[0] = "res";
			notProfs[0] = "dex";
			break;
		case 5: //Rogue
			profs[0] = "str";
			profs[1] = "def";
			profs[2] = "spd";
			profs[3] = "lck";
			notProfs[0] = "hp";
			notProfs[0] = "mag";
			notProfs[0] = "res";
			notProfs[0] = "dex";
			break;
		case 7: //Druid
			profs[0] = "str";
			profs[1] = "def";
			profs[2] = "spd";
			profs[3] = "lck";
			notProfs[0] = "hp";
			notProfs[0] = "mag";
			notProfs[0] = "res";
			notProfs[0] = "dex";
			break;


		}
	}
};