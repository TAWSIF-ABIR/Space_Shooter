#include "iGraphics.h"
#include <iostream>
#include <vector>
using namespace std;
int l, m, n, o, p, q, r1, s, l1, m1, n1, a, a1, a2, b, c, d, e, f, g, g1, g2, h, i, j, k, pauseImage, pauseMenuImage, levelcompleteImage,r2;
int homepage = 1, startpage = 0, aboutpage = 0, instructpage = 0, scorepage = 0;
int level = 1, enemiesSpawned = 0, maxEnemies = 10000, health = 3, score = 0, sound = 1, ghost = 1,levelCompleteTime = 0;
double pX = 0, playerPosX = 500;
float backgroundY1 = 0, backgroundY2 = 800;
bool musicon = true, gameover = false, paused = false, levelComplete = false;
static bool transition= false;
struct enemy {
	double posX, posY;
	int type;
	enemy() { ; };
	enemy(int _x, int _y, int _type) {
		posX = _x;
		posY = _y;
		type = _type;
	};
	void draw() {
		if (type == 0)
			iShowImage(posX, posY, 80, 65, g);
		else if (type == 1)
			iShowImage(posX, posY, 80, 65, g1);
		else if (type == 2)
			iShowImage(posX, posY, 80, 65, g2);
		posY -= 3.05;
	}
};
vector<enemy> allEnemies;
struct playerBullet {
	double posX, posY;
	playerBullet() { ; };
	playerBullet(int _x, int _y) {
		posX = _x;
		posY = _y;
	};
	void draw() {
		iShowImage(posX - 15, posY, 60, 40, k);
		posY += 5.25;
	}
	bool checkCollisionplayer() {
		double cx = posX + 40, cy = posY + 20;
		for (int i = 0; i < allEnemies.size(); i++) {
			if ((cx >= allEnemies[i].posX && cx <= allEnemies[i].posX + 100) &&
				(cy >= allEnemies[i].posY && cy <= allEnemies[i].posY + 50)) {
				allEnemies.erase(allEnemies.begin() + i);
				score += 5;
				PlaySound("music/aircrafthit.wav", NULL, SND_ASYNC);
				return true;
			}
		}
		return false;
	}
};
struct enemyFireball {
	double posX, posY;
	enemyFireball() { ; };
	enemyFireball(int _x, int _y) {
		posX = _x;
		posY = _y;
	};
	void draw() {
		iShowImage(posX - 40, posY, 120, 60, r2);
		posY -= 4.0;
	}
	bool checkCollisionenemy() {
		double aircraftMinX = playerPosX + pX;
		double aircraftMaxX = playerPosX + pX + 150;
		double aircraftMinY = 20;
		double aircraftMaxY = 100;
		double fireballMinX = posX;
		double fireballMaxX = posX + 100;
		double fireballMinY = posY;
		double fireballMaxY = posY + 70;
		if (aircraftMaxX >= fireballMinX && aircraftMinX <= fireballMaxX &&
			aircraftMaxY >= fireballMinY && aircraftMinY <= fireballMaxY) {
			health -= 1;
			PlaySound("music/enemyhit.wav", NULL, SND_ASYNC);
			return true;
		}
		return false;
	}
};
vector<playerBullet> allBullets;
vector<enemyFireball> allFireballs;
void drawhomepage() {
	iSetColor(128, 128, 128);
	iFilledRectangle(0, 0, 1200, 800);
	iShowImage(0, 0, 1200, 800, l);
	iShowImage(500, 500, 200, 100, m);
	iShowImage(500, 400, 200, 100, n);
	iShowImage(500, 300, 200, 100, o);
	iShowImage(500, 200, 200, 100, p);
	iSetColor(255, 255, 255);
	iText(575, 540, "Start", GLUT_BITMAP_TIMES_ROMAN_24);
	iText(575, 440, "Scores", GLUT_BITMAP_TIMES_ROMAN_24);
	iText(550, 340, "Instruction", GLUT_BITMAP_TIMES_ROMAN_24);
	iText(575, 240, "About", GLUT_BITMAP_TIMES_ROMAN_24);
}
void drawstartpage() {
	iFilledRectangle(0, 0, 1200, 800);
}
void drawscore() {
	iFilledRectangle(0, 0, 1200, 800);
	iShowImage(0, 0, 1200, 800, m1);
	iShowImage(10, 740, 50, 50, q);
}
void drawinstruct() {
	iFilledRectangle(0, 0, 1200, 800);
	iShowImage(0, 0, 1200, 800, l1);
	iShowImage(10, 740, 50, 50, q);
}
void drawabout() {
	iFilledRectangle(0, 0, 1200, 800);
	iShowImage(0, 0, 1200, 800, s);
	iShowImage(10, 740, 50, 50, q);
}
void drawgameover() {
	iShowImage(0, 0, 1200, 800, r1);
}
void drawpausemenu() {
	iShowImage(0, 0, 1200, 800, pauseMenuImage);
}
void click() {
	PlaySound("music/buttonclick.wav", NULL, SND_ASYNC);
	homepage = 0, startpage = 1;
}
void scoreclick() {
	PlaySound("music/buttonclick.wav", NULL, SND_ASYNC);
	PlaySound("music/highscore.wav", NULL, SND_ASYNC);
	homepage = 0, startpage = 0, scorepage = 1;
}
void instructclick() {
	PlaySound("music/buttonclick.wav", NULL, SND_ASYNC);
	homepage = 0, startpage = 0, scorepage = 0, instructpage = 1;
}
void aboutclick() {
	PlaySound("music/buttonclick.wav", NULL, SND_ASYNC);
	homepage = 0, startpage = 0, scorepage = 0, instructpage = 0, aboutpage = 1;
}
void backclick() {
	PlaySound("music/buttonclick.wav", NULL, SND_ASYNC);
	homepage = 1, startpage = 0, scorepage = 0, instructpage = 0, aboutpage = 0;
}
void shoot() {
	if (!paused) {
		allBullets.push_back(playerBullet(565 + pX, 100));
		PlaySound("music/firesound.wav", NULL, SND_ASYNC);
	}
}
void spawnEnemy() {
	if (!paused && allEnemies.size() < maxEnemies) {
		int x = rand() % 1100;
		int y = 800;
		int type = rand() % 3;
		allEnemies.push_back(enemy(x, y, type));
		enemiesSpawned++;
	}
}
void spawnEnemyFireball() {
	if (!paused) {
		for (int i = 0; i < allEnemies.size(); i++) {
			if (rand() % 10 == 0) {
				allFireballs.push_back(enemyFireball(allEnemies[i].posX + 25, allEnemies[i].posY));
			}
		}
	}
}
void startNewLevel(int newLevel) {
	allEnemies.clear();
	allBullets.clear();
	allFireballs.clear();
	enemiesSpawned = 0;
	levelCompleteTime = 0;
	level = newLevel; 

	if (level == 2) {
		health = 4;
		score = 100;
		a = a1;
		iShowImage(500 + pX, 20, 150, 100, a1);
	}
	else if (level == 3) {
		health = 5;
		score = 225;
		a = a2;  
		iShowImage(500 + pX, 20, 150, 100, a2);
	}
	levelComplete = false;
	paused = false;
}

void incrementLevelCompleteTime() {
    if (levelComplete) {
        levelCompleteTime += 100;  
    }
}
void iDraw() {
	
	if (gameover) {
		drawgameover();
		return;
	}

	if (paused) {
			drawpausemenu();
			return;
	}
	if (levelComplete) {
		iShowImage(0, 0, 1200, 800, levelcompleteImage);
		if (levelCompleteTime >= 2000) {
			if (level == 1 && score >= 100) {
				startNewLevel(2);
			}
			else if (level == 2 && score >= 225) {
				startNewLevel(3);
			}
		}
		return;
	}
	if (homepage == 1) {
		drawhomepage(); 
	}
	else if (startpage == 1) {
		drawstartpage();
		iShowImage(0, backgroundY1, 1200, 800, d);
		iShowImage(0, backgroundY2, 1200, 800, d);
		backgroundY1 += 0.5;
		backgroundY2 -=0.5;
		if (backgroundY1 <= -800) {
			backgroundY1 = backgroundY2 + 800;
		}
		if (backgroundY2 <= -800) {
			backgroundY2 = backgroundY1 + 800;
		}
		iShowImage(500 + pX, 20, 150, 100,a);
		iSetColor(255, 255, 255);
		char levelStr[20];
		sprintf_s(levelStr, "Level %d", level);
		iText(20, 20, levelStr, GLUT_BITMAP_TIMES_ROMAN_24);
		iText(20, 50, "Health=", GLUT_BITMAP_TIMES_ROMAN_24);
		char healthStr[10];
		sprintf_s(healthStr, "%d", health);
		iText(100, 50, healthStr, GLUT_BITMAP_TIMES_ROMAN_24);
		char scoreStr[10];
		sprintf_s(scoreStr, "%d", score);
		iText(20, 80, "Score=", GLUT_BITMAP_TIMES_ROMAN_24);
		iText(90, 80, scoreStr, GLUT_BITMAP_TIMES_ROMAN_24);
		iShowImage(10, 740, 60, 60, pauseImage);
		for (int i = 0; i < allEnemies.size(); i++) {
			allEnemies[i].draw();
		}
		for (int i = allBullets.size() - 1; i >= 0; i--) {
			allBullets[i].draw();
			if (allBullets[i].checkCollisionplayer()) {
				allBullets.erase(allBullets.begin() + i);
			}
		}
		for (int i = allFireballs.size() - 1; i >= 0; i--) {
			allFireballs[i].draw();
			if (allFireballs[i].checkCollisionenemy()) {
				allFireballs.erase(allFireballs.begin() + i);
			}
		}
		{
			if (score >= 100 && !levelComplete && !transition) {
			levelComplete = true;
			transition = true;
			levelCompleteTime = 0;
			PlaySound("music/levelcomplete.wav", NULL, SND_ASYNC);
		}

		else if (score >= 225 && !levelComplete && !transition) {
			levelComplete = true;
			transition = true;
			levelCompleteTime = 0;
			PlaySound("music/levelcomplete.wav", NULL, SND_ASYNC);
		}
		}
		if (health == 0) {
			gameover = true;
			PlaySound("music/gameover.wav", NULL, SND_ASYNC);
		}
	}
	else if (aboutpage == 1) {
		drawabout(); 
	}
	else if (instructpage == 1) {
		drawinstruct(); 
	}
	else if (scorepage == 1) {
		drawscore();
	}
}
void iMouseMove(int mx, int my) {}
void iPassiveMouseMove(int mx, int my) {}
void iMouse(int button, int state, int mx, int my) {
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
		if (gameover) {
			health = 3;
			score = 0;
			allEnemies.clear();
			allBullets.clear();
			allFireballs.clear();
			gameover = false;
			homepage = 1;
			startpage = 0;
			scorepage = 0;
			instructpage = 0;
			aboutpage = 0;
			if (musicon) {
				PlaySound("music/hbg.wav", NULL, SND_LOOP | SND_ASYNC);
			}
			return;
		}
		if (paused) {
			paused = false;
			PlaySound("music/buttonclick.wav", NULL, SND_ASYNC);
			return;
		}
		if (homepage == 1 && (mx >= 520 && mx <= 677) && (my >= 532 && my <= 587)) {
			click();
		}
		else if (homepage == 1 && (mx >= 836 && mx <= 1075) && (my >= 450 && my <= 522)) {
			scoreclick();
		}
		else if (homepage == 1 && (mx >= 523 && mx <= 676) && (my >= 420 && my <= 481)) {
			scoreclick();
		}
		else if (homepage == 1 && (mx >= 523 && mx <= 675) && (my >= 320 && my <= 380)) {
			instructclick();
		}
		else if (homepage == 1 && (mx >= 836 && mx <= 1082) && (my >= 196 && my <= 271)) {
			instructclick();
		}
		else if (homepage == 1 && (mx >= 520 && mx <= 677) && (my >= 223 && my <= 281)) {
			aboutclick();
		}
		else if (homepage == 1 && (mx >= 836 && mx <= 1081) && (my >= 70 && my <= 145)) {
			aboutclick();
		}
		else if ((aboutpage == 1 || instructpage == 1 || scorepage == 1) && (mx >= 12 && mx <= 57) && (my >= 743 && my <= 790)) {
			backclick();
		}
		else if ((aboutpage == 1 || instructpage == 1 || scorepage == 1) && (mx >= 18 && mx <= 93) && (my >= 728 && my <= 788)) {
			backclick();
		}
		else if (startpage == 1 && (mx >= 20 && mx <= 100) && (my >= 740 && my <= 800)) {
			paused = !paused;
			if (paused) {
				PlaySound("music/buttonclick.wav", NULL, SND_ASYNC);
			}
		}
		else if (startpage == 1 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
			shoot();
		}
	}
}
void iKeyboard(unsigned char key) {}
void iSpecialKeyboard(unsigned char key) {
	if (key == GLUT_KEY_RIGHT) {
		pX += 50;
		if (pX > 500) {
			pX = 500;
		}
	}
	if (key == GLUT_KEY_LEFT) {
		pX -= 50;
		if (pX < -500) {
			pX = -500;
		}
	}
	if (key == GLUT_KEY_F1) {
		if (musicon) {
			musicon = false;
			PlaySound(0, 0, 0);
		}
		else {
			musicon = true;
			PlaySound("music/hbg.wav", NULL, SND_LOOP | SND_ASYNC);
		}
	}
}

int main() {
	srand((unsigned)time(NULL));
	if (musicon) {
		PlaySound("music/hbg.wav", NULL, SND_LOOP | SND_ASYNC);
	}
	iSetTimer(2000, spawnEnemy);
	iSetTimer(350, spawnEnemyFireball);
	iSetTimer(100, incrementLevelCompleteTime);
	iInitialize(1200, 800, "Space Shooter");
	l = iLoadImage("./Image/main.jpg");
	m = iLoadImage("./Image/Button.png");
	n = iLoadImage("./Image/Button1.png");
	o = iLoadImage("./Image/Button2.png");
	p = iLoadImage("./Image/Button3.png");
	r1 = iLoadImage("./Image/gameover.jpg");
	s = iLoadImage("./Image/about.jpg");
	l1 = iLoadImage("./Image/instruction.png");
	m1 = iLoadImage("./Image/score.jpg");
	q = iLoadImage("./Image/back.png");
	a = iLoadImage("./Image/Aircraft1.png");
	a1 = iLoadImage("./Image/Aircraft2.png");
	a2 = iLoadImage("./Image/Aircraft3.png");
	d = iLoadImage("./Image/Background1.jpg");
	g = iLoadImage("./Image/enemy.png");
	g1 = iLoadImage("./Image/enemy1.png");
	g2 = iLoadImage("./Image/enemy2.png");
	k = iLoadImage("./Image/Arrowhead.png");
	r2 = iLoadImage("./Image/fireball.png");
	pauseImage = iLoadImage("./Image/pause.png");
	pauseMenuImage = iLoadImage("./Image/pausemenu.png");
	levelcompleteImage = iLoadImage("./Image/levelcomplete.jpeg");
	iStart();
	return 0;
}