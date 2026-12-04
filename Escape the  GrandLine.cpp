
#include <iostream>
#include <conio.h>
#include <time.h>
#include <cstdlib>
#include <Windows.h>
#include "mygraphics.h"
#include "myconsole.h"

using namespace std;


//========================================================== Global Variables ======================================================================


// The global variables that can be used in all functions in the program


const int startX = 30;			// start value of x to start the maze
const int startY = 45;			// start value of y to start the maz4e
const int cellSize = 70;		// the size of each cell in the maze
const int rows = 12;			// rows of maze
const int cols = 26;			// columns of maze

// Maximum number of player positions that can be stored

const int maxTrail = 10000;

// Separate movement history for each enemy

int pathAX[maxTrail], pathAY[maxTrail], pathCountA = 0;
int pathBX[maxTrail], pathBY[maxTrail], pathCountB = 0;
int pathCX[maxTrail], pathCY[maxTrail], pathCountC = 0;
int pathDX[maxTrail], pathDY[maxTrail], pathCountD = 0;


// active enemy  0 = no enemy, 1 = A, 2 = B, 3 = C, 4 = D

int activeEnemy = 0;
int endScreenChoice = -1; // 0 = play again, 1 = back to menu , 2 = boss level
int trailIndex = 1;
int playerWaiting = 0;
bool enemyConnecting = false;

bool enemyAStarted = false;
bool enemyBStarted = false;
bool enemyCStarted = false;
bool enemyDStarted = false;

// Temporary route used when an enemy first connects to the player


int routeX[rows * cols + 2], routeY[rows * cols + 2];
int routeCount = 0, routeIndex = 1;


// Stop repeated life deductions during one continuous collision

bool touchingA = false;
bool touchingB = false;
bool touchingC = false;
bool touchingD = false;


//==================================================================================================================================================

//                                                         Function Declarations

//==================================================================================================================================================




void game(ULONGLONG& record);
void drawBlock(int x, int y);
void drawBackground();
void drawMaze(int arr[][cols]);
void freeze(int maze[][cols]);
void removeFreeze();
bool freezeStatus(int& playerLeft, int& playerRight, int& playerTop, int& playerBottom, int maze[][cols], ULONGLONG& freezeStartTime, ULONGLONG& freezeUntil);
void drawHeart(int maze[][cols], int& lives);
void removeHeart(int maze[][cols], int lives);
void drawAddedHeart(int maze[][cols], int& lives);
void addHeart(int maze[][cols], int ranX, int ranY);
void removeAddedHeart(int maze[][cols], int ranX, int ranY);
bool heartStatus(int& playerLeft, int& playerRight, int& playerTop, int& playerBottom, int maze[][cols], int& ranX, int& ranY, int& lives);
void drawGate(int x, int y);
bool checkCollision(int x1, int y1, int x2, int y2, int maze[][cols]);
void player(int& x1, int& x2, int& y1, int& y2);
void enemyA(int ax1, int ay1, int ax2, int ay2);
void enemyB(int bx1, int by1, int bx2, int by2);
void enemyC(int cx1, int cy1, int cx2, int cy2);
void enemyD(int dx1, int dy1, int dx2, int dy2);
void removePlayer(int x1, int  x2, int y1, int y2);
void movePlayer(int& x1, int& x2, int& y1, int& y2, int& playerLeft, int& playerRight, int& playerTop, int& playerBottom, int maze[][cols], int speed);
void moveEnemyA(int& ax1, int& ax2, int& ay1, int& ay2, int maze[][cols]);
void moveEnemyB(int& bx1, int& bx2, int& by1, int& by2, int maze[][cols]);
void moveEnemyC(int& cx1, int& cx2, int& cy1, int& cy2, int maze[][cols]);
void moveEnemyD(int& dx1, int& dx2, int& dy1, int& dy2, int maze[][cols]);
bool isNearEnemy(int playerX, int playerY, int enemyX, int enemyY);
bool initialRoute(int enemyX, int enemyY, int playerX, int playerY, int maze[][cols], bool blockGate);
bool enemyChase(int number, int enemyX, int enemyY, int playerX, int playerY, int maze[][cols]);
void recordPlayerPosition(int playerX, int playerY);
int getTrailCount();
int getTrailX(int index);
int getTrailY(int index);
bool canEnemyMove(int x1, int y1, int x2, int y2, int maze[][cols], bool blockGate);
bool moveEnemy(int& x1, int& x2, int& y1, int& y2, int targetX, int targetY, int maze[][cols], bool blockGate, int enemyNumber);
void moveChasingEnemy(int& x1, int& x2, int& y1, int& y2, int maze[][cols], bool blockGate, int enemyNumber);
void key(int maze[][cols], int randomX, int randomY);
void removeKey(int randomX, int randomY);
void removeGate(int maze[][cols]);
bool keyStatus(int& playerLeft, int& playerRight, int& playerTop, int& playerBottom, int maze[][cols], int randomX, int randomY);
bool finish(int maze[][cols], int left, int right, int top, int bottom, ULONGLONG& startTime, ULONGLONG& finishTime);
bool enemyCollision(int maze[][cols], int playerLeft, int playerRight, int playerTop, int playerBottom, int& enemyLeft, int& enemyRight, int& enemyTop, int& enemyBottom, int& lives, bool& keyStatusFlag, bool& wasTouching, int& randomX, int& randomY);
void enemyKeyHeartCollision(int& x1, int& y1, int& x2, int& y2, int maze[][cols], int& randomX, int& randomY, int& ranX, int& ranY);
void victoryScreen(ULONGLONG& finishTime);
void completionTime(ULONGLONG& finishTime);
void boss(ULONGLONG& record);
ULONGLONG pauseGame(int clearBottom, bool& goToMenu);


//================================================================================================================================



//                                                         Menu   Functions



//=================================================================================================================================

//---------------------------SIZES-------------------------------
const int SCREEN_W = 1900;
const int SCREEN_H = 1000;
const int MENU_W = 1700;
const int MENU_H = 900;
const int BOX_H = 760;
const int BOX_W = 1300;


//---------------------------COLORS-----------------------------
COLORREF BG = RGB(43, 21, 25);
COLORREF OUTSIDE = RGB(18, 10, 12);
COLORREF GOLD = RGB(240, 184, 60);
COLORREF DARK_GOLD = RGB(201, 146, 47);
COLORREF CREAM = RGB(246, 232, 200);
COLORREF BONE = RGB(246, 239, 224);
COLORREF black = RGB(0, 0, 0);
COLORREF white = RGB(255, 255, 255);
COLORREF RED = RGB(200, 52, 44);
COLORREF WOOD = RGB(90, 52, 32);
COLORREF STRAW = RGB(234, 185, 90);

//---------------------------SKULL----------------------------
//a and b are the starting coordinates of the skull 
void drawskull(int a, int b)
{
	myEllipse(a, b, a + 300, b + 300, black, white);
	myRect(a + 50, b + 250, a + 250, b + 350, black, white);
	myLine(a + 50, b + 250, a + 250, b + 250, white);
	myLine(a + 50, b + 300, a + 250, b + 300, black);

	for (int i = 0;i < 9;i++)
		myLine(a + 70 + 20 * i, b + 250, a + 70 + 20 * i, b + 350, black);

	myEllipse(a + 70, b + 90, a + 135, b + 155, black, black);
	myEllipse(a + 170, b + 90, a + 235, b + 155, black, black);

	int arr[5][9] = {
		{ 0,0,0,0,1,0,0,0,0 },
		{ 0,0,0,1,1,1,0,0,0 },
		{ 0,0,1,1,1,1,1,0,0 },
		{ 0,1,1,1,1,1,1,1,0 },
		{ 1,1,1,1,1,1,1,1,1 },
	};
	for (int i = 0;i < 5;i++)
	{
		for (int j = 0;j < 9;j++)
		{
			if (arr[i][j] == 1)
			{
				int x = a + 130 + j * 5, y = b + 170 + 5 * i;
				for (int k = 0;k < 5;k++)
					for (int l = 0;l < 5;l++)
						mySetPixel(x + l, y + k, black);
			}
		}
	}

	myLine(a + 250, b + 250, a + 350, b + 200, black);
	for (int i = 1;i < 30;i++)
		myLine(a + 250, b + 250 + i, a + 350, b + 200 + i, white);
	myEllipse(a + 330, b + 180, a + 385, b + 235, black, white);

	myLine(a + 250, b + 320, a + 350, b + 370, black);
	for (int i = 1;i < 30;i++)
		myLine(a + 250, b + 320 + i, a + 350, b + 370 + i, white);
	myEllipse(a + 330, b + 350, a + 385, b + 405, black, white);

	myLine(a + 50, b + 250, a - 50, b + 200, black);
	for (int i = 1;i < 30;i++)
		myLine(a + 50, b + 250 + i, a - 50, b + 200 + i, white);
	myEllipse(a - 70, b + 180, a - 15, b + 235, black, white);

	myLine(a + 50, b + 320, a - 50, b + 370, black);
	for (int i = 1;i < 30;i++)
		myLine(a + 50, b + 320 + i, a - 50, b + 370 + i, white);
	myEllipse(a - 70, b + 350, a - 15, b + 405, black, white);

	myLine(a + 50, b + 250, a + 50, b + 350, black);

}

//---------------------------TEXT IN THE MIDDLE-----------------
void drawcenteredtext(int cx, int cy, int size, char text[], COLORREF textcolor, COLORREF backcolor)
{
	int letters = 0;
	for (int i = 0;text[i] != '\0';i++)
		letters++;

	int textwidth = letters * size * 0.37;
	int x = cx - textwidth / 2;
	myDrawTextWithFont(x, cy, size, text, textcolor, backcolor);


}

//--------------------------STRAWHAT----------------------
void drawStrawHat(int startx, int starty, int s)
{
	myEllipse(startx + 34 * s, starty, startx + 90 * s, starty + 64 * s, black, STRAW);
	myEllipse(startx, starty + 37 * s, startx + 124 * s, starty + 70 * s, black, STRAW);
	myRect(startx + 35 * s, starty + 29 * s, startx + 89 * s, starty + 39 * s, black, RED);
}

//-------------------------BUTTONS----------------------------
void drawButton(int x, int y, int w, int h, char text[], bool selected)
{
	//x,y =top left corner w,h=size
	int textsize = h / 2;
	int textY = y + (h - textsize) / 2 - 2;//puts the text in the mid
	int shadow = h / 10;// shadow size

	myRect(x + shadow, y + shadow, x + w + shadow, y + h + shadow, black, black);//shadow

	if (selected)
	{
		myRect(x, y, x + w, y + h, CREAM, GOLD);
		drawcenteredtext(x + w / 2, textY, textsize, text, BG, GOLD);//gold button

	}
	else
	{
		myRect(x, y, x + w, y + h, DARK_GOLD, WOOD);
		drawcenteredtext(x + w / 2, textY, textsize, text, CREAM, WOOD);//brown button

	}

}

//--------------------------SOUND EFFECTS------------------------
void soundMenuMove()
{
	Beep(440, 25);
}

void soundMenuSelect()
{
	Beep(523, 60);
	Beep(659, 90);
}

void soundKey()
{
	Beep(1047, 50);
	Beep(1568, 150);

}

void soundHeart()
{
	Beep(392, 100);
	Beep(523, 100);
	Beep(659, 150);

}

void soundFreeze()
{
	Beep(1000, 70);
	Beep(400, 200);
}

void soundHit()
{
	Beep(150, 250);
}

void soundLose()
{
	Beep(392, 250);
	Beep(294, 250);
	Beep(196, 500);
}

void soundWin()
{
	Beep(523, 150);
	Beep(784, 150);
	Beep(1047, 400);
}
void soundFinalWin()
{
	Beep(659, 150);
	Beep(988, 150);
	Beep(1319, 500);

}



//----------------------Whole Menu------------------------

void drawMenu(int selected)
{
	int menuX = (SCREEN_W - MENU_W) / 2;
	int menuY = (SCREEN_H - MENU_H) / 2;
	int centerX = menuX + MENU_W / 2;           //middle of the menu box

	//positions of everything
	int skullX = menuX + 170, skullY = menuY + 370;
	int hatX = menuX + 1125, hatY = menuY + 435, hatsize = 4;

	//screen around the menu + menu box with a gold border
	myRect(0, 0, SCREEN_W, SCREEN_H, OUTSIDE, OUTSIDE);
	myRect(menuX, menuY, menuX + MENU_W, menuY + MENU_H, DARK_GOLD, BG);
	myRect(menuX + 16, menuY + 16, menuX + MENU_W - 16, menuY + MENU_H - 16, DARK_GOLD, BG);

	//title
	char title1[] = "ESCAPE THE";
	char title2[] = "GRAND LINE";
	drawcenteredtext(centerX, menuY + 60, 70, title1, CREAM, BG);
	drawcenteredtext(centerX, menuY + 140, 130, title2, GOLD, BG);
	myRect(centerX - 300, menuY + 295, centerX + 300, menuY + 301, GOLD, GOLD);

	//pictures
	drawskull(skullX, skullY);
	drawStrawHat(hatX, hatY, hatsize);


}

//------------------------PRINT BUTTONS----------------------------

void drawButtons(int selected)
{
	int menuX = (SCREEN_W - MENU_W) / 2;
	int menuY = (SCREEN_H - MENU_H) / 2;
	int centerX = menuX + MENU_W / 2;           //middle of the menu box

	int buttonW = 420, buttonH = 100, buttonGap = 30;
	int buttonX = centerX - buttonW / 2;
	int firstButtonY = menuY + 330;

	//buttons 
	char names[4][20] = { "PLAY","HOW TO PLAY", "BOSS LEVEL","QUIT" };
	for (int i = 0;i < 4;i++)
	{
		int buttonY = firstButtonY + i * (buttonH + buttonGap);
		drawButton(buttonX, buttonY, buttonW, buttonH, names[i], selected == i);
	}

}

//displays user's time on the screen
void drawTime(int centerX, int y, int size, ULONGLONG seconds, ULONGLONG& record, COLORREF color)
{
	//calculate the time in minutes and seconds

	int minutes = seconds / 60;
	int secs = seconds % 60;

	if (minutes > 99)
		minutes = 99;

	//store time in string
	char text[] = "TIME : 00:00";
	text[7] = '0' + minutes / 10;
	text[8] = '0' + minutes % 10;
	text[10] = '0' + secs / 10;
	text[11] = '0' + secs % 10;

	if (seconds < record) {
		text[0] = '"';
		text[1] = 'N';
		text[2] = 'e';
		text[3] = 'w';
		text[4] = ' ';
		text[5] = 'R';
		text[6] = 'e';
		text[7] = 'c';
		text[8] = 'o';
		text[9] = 'r';
		text[10] = 'd';
		text[11] = '"';
		record = seconds;
	}

	int min = record / 60;
	int sec = record % 60;

	if (min > 99)
		min = 99;


	char txt[] = "RECORD : 00:00";
	txt[9] = '0' + min / 10;
	txt[10] = '0' + min % 10;
	txt[12] = '0' + sec / 10;
	txt[13] = '0' + sec % 10;

	//print time
	drawcenteredtext(centerX - 15, y - 30, size, text, color, BG);
	drawcenteredtext(centerX, y + 20, size, txt, color, BG);

}
//draws a dark screen and a smaller gold box in the middle
void drawScreenframe()
{
	int boxX = (SCREEN_W - BOX_W) / 2;
	int boxY = (SCREEN_H - BOX_H) / 2;

	myRect(0, 0, SCREEN_W, SCREEN_H, OUTSIDE, OUTSIDE);
	myRect(boxX, boxY, boxX + BOX_W, boxY + BOX_H, DARK_GOLD, BG);
	myRect(boxX + 16, boxY + 16, boxX + BOX_W - 16, boxY + BOX_H - 16, DARK_GOLD, BG);

}

/*
name
parame
return 
bsaic 


*/

//draws frame + title + subtitle + gold line (used by the end screens)
//y1, y2, lineY are distances down from the top of the box. lineY = 0 means no line

void drawEndHeader(char line1[], char line2[], COLORREF color1, int size1, int size2, int y1, int y2, int lineY)
{
	int boxY = (SCREEN_H - BOX_H) / 2;
	int centerX = SCREEN_W / 2;
	drawScreenframe();
	drawcenteredtext(centerX, boxY + y1, size1, line1, color1, BG);
	drawcenteredtext(centerX, boxY + y2, size2, line2, CREAM, BG);
	if (lineY > 0)
		myRect(centerX - 280, boxY + lineY, centerX + 280, boxY + lineY + 5, GOLD, GOLD);
}

int chooseButton(int count, char names[][20])
{
	int boxX = (SCREEN_W - BOX_W) / 2;
	int boxY = (SCREEN_H - BOX_H) / 2;
	int centerX = boxX + BOX_W / 2;

	int buttonW = 340, buttonH = 64, buttonGap = 40;
	int totalW = count * buttonW + (count - 1) * buttonGap;
	int firstX = centerX - totalW / 2;
	int buttonY = boxY + 650;

	int selected = 0;
	while (_kbhit())
		(void)_getch();


	while (true)
	{
		//draw the buttons 
		for (int i = 0;i < count;i++)
			drawButton(firstX + i * (buttonW + buttonGap), buttonY, buttonW, buttonH, names[i], selected == i);

		int key = _getch();

		if (key == 224)
		{
			key = _getch();
			if (key == 77)
				selected++;
			if (key == 75)
				selected--;

			if (selected >= count)
				selected = 0;
			if (selected < 0)
				selected = count - 1;

		}
		if (key == 13)
			return selected;
	}
}

int levelClearScreen(ULONGLONG time, ULONGLONG& record)
{
	int boxY = (SCREEN_H - BOX_H) / 2;
	int centerX = SCREEN_W / 2;

	char line1[] = "LEVEL1 CLEARED!";
	char line2[] = "THE BOSS AWAITS ...";

	drawEndHeader(line1, line2, GOLD, 80, 48, 50, 160, 235);

	//progress picture: gold circle 1
	int circleY = boxY + 380;
	int r = 70;
	int leftX = centerX - 170;
	int rightX = centerX + 170;

	myEllipse(leftX - r, circleY - r, leftX + r, circleY + r, CREAM, GOLD);
	myEllipse(rightX - r, circleY - r, rightX + r, circleY + r, RED, BG);

	for (int i = 0;i < 4;i++)
	{
		int x = centerX - 72 + i * 40;
		myRect(x, circleY - 4, x + 24, circleY + 4, GOLD, GOLD);
	}

	char one[] = "1";
	char boss[] = "BOSS";
	char cleared[] = "CLEARED";
	char upNext[] = "UP NEXT";

	drawcenteredtext(leftX, circleY - 45, 90, one, BG, GOLD);
	drawcenteredtext(rightX, circleY - 23, 46, boss, RED, BG);
	drawcenteredtext(leftX, circleY + 105, 30, cleared, CREAM, BG);
	drawcenteredtext(rightX, circleY + 105, 30, upNext, CREAM, BG);

	drawTime(centerX, boxY + 550, 46, time, record, GOLD);

	soundWin();

	char names[3][20] = { "PLAY AGAIN","BOSS LEVEL", "BACK TO MENU" };
	int choice = chooseButton(3, names);

	if (choice == 1)       //boss level
		return 2;
	else if (choice == 2)    //back to menu
		return 1;

	return 0;                //play again
}

int loseScreen()
{
	int boxY = (SCREEN_H - BOX_H) / 2;
	int centerX = SCREEN_W / 2;


	char line1[] = "GAME OVER";
	char line2[] = "YOU LOST ALL YOUR LIVES";

	drawEndHeader(line1, line2, RED, 85, 38, 40, 145, 195);

	drawskull(centerX - 157, boxY + 215);

	soundLose();

	char names[2][20] = { "PLAY AGAIN","BACK TO MENU" };
	return chooseButton(2, names);

}

int finalWinScreen(ULONGLONG seconds, ULONGLONG& record)
{
	int boxY = (SCREEN_H - BOX_H) / 2;
	int centerX = SCREEN_W / 2;

	char line1[] = "CONGRATULATIONS! YOU'VE FOUND THE ONE PIECE";
	char line2[] = "YOU HAVE BECOME KING OF THE PIRATES";

	drawEndHeader(line1, line2, GOLD, 70, 32, 45, 140, 0);

	//sun behind the strawhat
	int sunY = boxY + 400;
	myEllipse(centerX - 170, sunY - 170, centerX + 170, sunY + 170, RGB(110, 46, 36), RGB(110, 46, 36));
	myEllipse(centerX - 140, sunY - 140, centerX + 140, sunY + 140, RGB(138, 60, 42), RGB(138, 60, 42));
	myEllipse(centerX - 110, sunY - 110, centerX + 110, sunY + 110, RGB(176, 90, 44), RGB(176, 90, 44));

	drawStrawHat(centerX - 186, boxY + 295, 3);

	drawTime(centerX, boxY + 585, 40, seconds, record, GOLD);

	soundFinalWin();

	char names[2][20] = { "PLAY BOSS AGAIN","BACK TO MENU" };
	return	chooseButton(2, names);


}

//how to play screen
void instructions()
{
	int boxX = (SCREEN_W - BOX_W) / 2;
	int boxY = (SCREEN_H - BOX_H) / 2;
	int centerX = boxX + BOX_W / 2;

	drawScreenframe();

	char title[] = "HOW TO PLAY";
	drawcenteredtext(centerX, boxY + 40, 85, title, GOLD, BG);
	myRect(centerX - 280, boxY + 135, centerX + 280, boxY + 140, GOLD, GOLD);

	char lines[8][80] =
	{
		"W A S D - MOVE YOUR SHIP ",
		"FIND THE KEY TO OPEN THE GOLDEN GATE",
		"REACH THE OPEN GATE TO FINISH THE LEVEL",
		"ENEMY SHIPS CHASE YOU, EACH HIT COSTS A LIFE",
		"IF YOU ARE HIT WHILE HOLDING THE KEY,YOU LOSE IT",
		"HEARTS GIVE YOU BACK A LIFE",
		"THE FREEZE ICON STOPS ALL ENEMIES FOR 5 SECONDS",
		"PRESS P TO PAUSE: P CONTINUES, M GOES TO THE MENU"
	};

	for (int i = 0; i < 8;i++)
	{
		int y = boxY + 175 + i * 55;
		myDrawTextWithFont(boxX + 190, y, 34, lines[i], CREAM, BG);

	}
	char names[1][20] = { "BACK TO MENU" };
	chooseButton(1, names);

}

//=====================================================================================================================================================


//                                                        Main Function


//======================================================================================================================================================


int main()
{

	ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);
	Sleep(500);
	// hides terminal cursor
	cout << "\033[?25l";

	srand(time(0));

	int selected = 0;
	drawMenu(selected);        //draw the menu once
	drawButtons(selected);      //draw the buttons for the first time
	ULONGLONG record1 = INT_MAX;
	ULONGLONG recordBoss = INT_MAX;

	while (true)
	{
		int key = _getch();

		if (key == 224)
		{
			key = _getch();
			if (key == 80)
				selected++;
			if (key == 72)
				selected--;
			if (selected > 3)
				selected = 0;
			if (selected < 0)
				selected = 3;

			drawButtons(selected);
			soundMenuMove();
		}
		if (key == 13)
		{
			soundMenuSelect();
			if (selected == 0 || selected == 2)
			{
				int level = 1;
				if (selected == 2)
					level = 2;
				do
				{
					if (level == 1)
						game(record1);
					else
					{
						boss(recordBoss);
					}
					if (endScreenChoice == 2)     // win screen chose the boss
					{
						level = 2;
						endScreenChoice = 0;      // so the loop runs again
					}
				} while (endScreenChoice == 0);
				drawMenu(selected);
				drawButtons(selected);
			}
			if (selected == 1)
			{
				instructions();
				drawMenu(selected);
				drawButtons(selected);
			}

			if (selected == 3)
			{
				break;//Quit
			}
		}
	}
	system("cls");             // clear the prompt text

	CheckKeyPressed1();
	return 0;
}






//=========================================================================================================================================================================
//=========================================================================================================================================================================




// ============================================================================================================================


//												The Game Function


// ============================================================================================================================

void game(ULONGLONG& record)
{
	// Reset all global chase and collision state for a fresh game or replay.

	activeEnemy = 0;
	endScreenChoice = -1;
	trailIndex = 1;
	playerWaiting = 0;
	enemyConnecting = false;
	routeCount = 0;
	routeIndex = 1;

	pathCountA = pathCountB = pathCountC = pathCountD = 0;
	enemyAStarted = enemyBStarted = enemyCStarted = enemyDStarted = false;
	touchingA = touchingB = touchingC = touchingD = false;

	ULONGLONG startTime = GetTickCount64();
	ULONGLONG finishTime = 0;


	//--------------------------------------- Draw the background colour ------------------------------------------

	drawBackground();

	//----------------------------------- Write the title on the top of page ----------------------------------------

	char gameName[] = "The One Piece is Real";
	myDrawTextWithFont(600, 20, 80, gameName, RGB(172, 125, 12), RGB(92, 179, 255));

	//---------------------------------------------Array to draw the map -------------------------------------------


	int maze[rows][cols] = {
		{ 0,12,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,8 },        // First row is used to display the hearts of life
		{ 1,10,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 },		//  1 = Blocks
		{ 1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,7,0,0,0,1,0,0,0,1 },		//  2 = Door
		{ 1,0,1,1,0,1,1,0,1,1,0,1,1,1,0,1,0,1,1,1,0,1,0,1,0,1 },		//  3 = Key
		{ 1,0,1,0,0,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,1,0,1,0,1 },		//	4 = Enemy A (red)
		{ 1,0,1,0,1,1,1,1,1,0,1,0,1,0,1,1,0,1,0,1,1,1,0,1,0,1 },		//	5 = Enemy B (pink)
		{ 1,0,1,0,0,4,0,0,1,0,1,0,5,0,0,0,0,1,0,0,0,0,0,1,0,1 },		//	6 = Enemy C (blue)     7 = Enemey D(black)
		{ 1,0,1,1,1,1,1,0,1,0,1,1,0,1,1,1,0,1,0,1,1,1,1,1,6,1 },		//	8 = Hearts (health)
		{ 1,0,0,0,1,0,0,0,0,0,1,0,0,0,0,1,0,0,0,1,0,0,0,0,0,1 },		//	9 = Extra live
		{ 1,1,1,0,0,0,1,1,1,0,1,0,1,1,0,1,1,1,0,1,0,1,1,1,0,1 },		//	10 = Player
		{ 1,0,0,0,1,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,0,1,0,0,0,1 },		//  11 = Freeze powerUp
		{ 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1 }			//  12 = Just lock the way up
	};


	//--------------------------------------------- Function call to draw the maze -----------------------------------------

	drawMaze(maze);

	//---------------------------------------------- Starting Coordinates of Player ----------------------------------------


	int x1 = 0, y1 = 0, x2 = 0, y2 = 0;

	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			if (maze[r][c] == 10) {
				x1 = startX + c * cellSize + 20;
				x2 = x1 + 30;
				y1 = startY + r * cellSize + 40;
				y2 = y1 + 12;
			}
		}
	}

	//------------------------------------------------ Starting Coordinates of Enemy A -------------------------------------------

	int ax1 = 0, ay1 = 0, ax2 = 0, ay2 = 0; // for enemy A

	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			if (maze[r][c] == 4) {
				ax1 = startX + c * cellSize + 20;
				ax2 = ax1 + 30;
				ay1 = startY + r * cellSize + 40;
				ay2 = ay1 + 12;
			}
		}
	}

	//------------------------------------------------ Starting Coordinates of Enemy B -------------------------------------------

	int bx1 = 0, by1 = 0, bx2 = 0, by2 = 0;

	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			if (maze[r][c] == 5) {
				bx1 = startX + c * cellSize + 20;
				bx2 = bx1 + 30;
				by1 = startY + r * cellSize + 40;
				by2 = by1 + 12;
			}
		}
	}

	//------------------------------------------------ Starting Coordinates of Enemy C -------------------------------------------

	int cx1 = 0, cy1 = 0, cx2 = 0, cy2 = 0;

	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			if (maze[r][c] == 6) {
				cx1 = startX + c * cellSize + 20;
				cx2 = cx1 + 30;
				cy1 = startY + r * cellSize + 40;
				cy2 = cy1 + 12;
			}
		}
	}

	//------------------------------------------------ Starting Coordinates of Enemy D -------------------------------------------

	int dx1 = 0, dy1 = 0, dx2 = 0, dy2 = 0;

	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			if (maze[r][c] == 7) {
				dx1 = startX + c * cellSize + 20;
				dx2 = dx1 + 30;
				dy1 = startY + r * cellSize + 40;
				dy2 = dy1 + 12;
			}
		}
	}

	//------------------------------------------------- Random Placement of the Key and Heart ----------------------------------------


	int randomX, randomY;
	do
	{
		randomX = rand() % cols;
		randomY = rand() % (rows - 1) + 1;
	} while (maze[randomY][randomX] != 0);

	maze[randomY][randomX] = 3; // Mark the key position in the maze


	int ranX, ranY; // for heart
	do {
		ranX = rand() % cols;
		ranY = rand() % (rows - 1) + 1;
	} while (maze[ranY][ranX] != 0);



	// ----------------------------------------- Some more variables ---------------------------------------------

	char keyMessage[] = "You have collected the key!";

	int playerLeft = x1 - (x2 - x1) / 3.0, playerRight = x2 + (x2 - x1) / 3.0, playerTop = y1 - (y2 - y1) * 2.25, playerBottom = y2;

	int lives = 3; // Initialize lives to 3

	bool keyStatusFlag = false; // Flag to track if the key has been collected

	int playerSpeed = 4;

	// for freeze
	ULONGLONG freezeStartTime = 0;
	ULONGLONG freezeUntil = 0;

	// ------------------------------------------ Set the Character on their places ----------------------------------------

	player(x1, x2, y1, y2);

	enemyA(ax1, ay1, ax2, ay2);

	enemyB(bx1, by1, bx2, by2);

	enemyC(cx1, cy1, cx2, cy2);

	enemyD(dx1, dy1, dx2, dy2);

	key(maze, randomX, randomY);

	drawHeart(maze, lives);

	addHeart(maze, ranX, ranY);

	freeze(maze);

	// ----------------------------------------- Loop to continuously check conditions and input for movement ---------------------------------------------


	while (lives > 0 && !finish(maze, playerLeft, playerRight, playerTop, playerBottom, startTime, finishTime))
	{
		if (GetAsyncKeyState('P') & 0x8000)
		{
			bool goToMenu = false;
			ULONGLONG pausedTime = pauseGame(110, goToMenu);

			if (goToMenu)
			{
				endScreenChoice = 1;		// 1 = back to menu
				return;						// leave the level
			}

			startTime += pausedTime;
			freezeStartTime += pausedTime;
			freezeUntil += pausedTime;

			myDrawTextWithFont(600, 20, 80, gameName, RGB(172, 125, 12), RGB(92, 179, 255));
		}

		int oldPlayerX = x1;
		int oldPlayerY = y1;

		enemyKeyHeartCollision(ax1, ay1, ax2, ay2, maze, randomX, randomY, ranX, ranY);
		enemyKeyHeartCollision(bx1, by1, bx2, by2, maze, randomX, randomY, ranX, ranY);
		enemyKeyHeartCollision(cx1, cy1, cx2, cy2, maze, randomX, randomY, ranX, ranY);
		enemyKeyHeartCollision(dx1, dy1, dx2, dy2, maze, randomX, randomY, ranX, ranY);

		movePlayer(x1, x2, y1, y2,
			playerLeft, playerRight, playerTop, playerBottom, maze, playerSpeed);

		// Check whether the player actually moved

		bool playerMoved = (x1 != oldPlayerX || y1 != oldPlayerY);

		if (playerMoved)
		{
			playerWaiting = 0;

			// Record movement only after an enemy activates

			if (activeEnemy != 0)
				recordPlayerPosition(x1, y1);
		}
		else if (playerWaiting < 1000)
		{
			playerWaiting++;
		}

		// Select the closest eligible enemy.
		// An enemy becomes eligible the first time the player comes within range.
		// Once activated, it stays eligible so it can chase again when it becomes
		// the closest enemy later. Only one enemy is active at a time.

		int selectedEnemy = 0;
		long long nearestDistance = 9223372036854775807LL;
		long long distanceX, distanceY, distanceSquared;
		const int detectionRange = 210;

		distanceX = x1 - ax1;
		distanceY = y1 - ay1;
		distanceSquared = distanceX * distanceX + distanceY * distanceY;
		if ((enemyAStarted || distanceSquared <= detectionRange * detectionRange) &&
			distanceSquared < nearestDistance)
		{
			selectedEnemy = 1;
			nearestDistance = distanceSquared;
		}

		distanceX = x1 - bx1;
		distanceY = y1 - by1;
		distanceSquared = distanceX * distanceX + distanceY * distanceY;
		if ((enemyBStarted || distanceSquared <= detectionRange * detectionRange) &&
			distanceSquared < nearestDistance)
		{
			selectedEnemy = 2;
			nearestDistance = distanceSquared;
		}

		distanceX = x1 - cx1;
		distanceY = y1 - cy1;
		distanceSquared = distanceX * distanceX + distanceY * distanceY;
		if ((enemyCStarted || distanceSquared <= detectionRange * detectionRange) &&
			distanceSquared < nearestDistance)
		{
			selectedEnemy = 3;
			nearestDistance = distanceSquared;
		}

		distanceX = x1 - dx1;
		distanceY = y1 - dy1;
		distanceSquared = distanceX * distanceX + distanceY * distanceY;
		if ((enemyDStarted || distanceSquared <= detectionRange * detectionRange) &&
			distanceSquared < nearestDistance)
		{
			selectedEnemy = 4;
			nearestDistance = distanceSquared;
		}

		// Change the active chaser only when the nearest eligible enemy changes.
		// enemyChase builds a fresh connection route from that enemy's current
		// position and starts following the player's latest movement coordinates.

		if (selectedEnemy != 0 && selectedEnemy != activeEnemy)
		{
			if (selectedEnemy == 1 && enemyChase(1, ax1, ay1, x1, y1, maze))
				enemyAStarted = true;
			else if (selectedEnemy == 2 && enemyChase(2, bx1, by1, x1, y1, maze))
				enemyBStarted = true;
			else if (selectedEnemy == 3 && enemyChase(3, cx1, cy1, x1, y1, maze))
				enemyCStarted = true;
			else if (selectedEnemy == 4 && enemyChase(4, dx1, dy1, x1, y1, maze))
				enemyDStarted = true;
		}

		playerLeft = x1 - (x2 - x1) / 3.0;
		playerRight = x2 + (x2 - x1) / 3.0;
		playerTop = y1 - (y2 - y1) * 2.25;
		playerBottom = y2;

		if (keyStatus(playerLeft, playerRight, playerTop, playerBottom, maze, randomX, randomY))
		{
			keyStatusFlag = true;
			removeGate(maze);
		}

		heartStatus(playerLeft, playerRight, playerTop, playerBottom, maze, ranX, ranY, lives);

		int previousLives = lives;

		// Check collision with all four enemies

		enemyCollision(maze, playerLeft, playerRight, playerTop, playerBottom, ax1, ax2, ay1, ay2, lives, keyStatusFlag, touchingA, randomX, randomY);

		enemyCollision(maze, playerLeft, playerRight, playerTop, playerBottom, bx1, bx2, by1, by2, lives, keyStatusFlag, touchingB, randomX, randomY);

		enemyCollision(maze, playerLeft, playerRight, playerTop, playerBottom, cx1, cx2, cy1, cy2, lives, keyStatusFlag, touchingC, randomX, randomY);

		enemyCollision(maze, playerLeft, playerRight, playerTop, playerBottom, dx1, dx2, dy1, dy2, lives, keyStatusFlag, touchingD, randomX, randomY);


		if (lives < previousLives)
		{
			for (int i = previousLives; i > lives; i--)
			{
				removeHeart(maze, i - 1);
			}
		}

		// Only the active enemy moves

		if (!freezeStatus(playerLeft, playerRight, playerTop, playerBottom, maze, freezeStartTime, freezeUntil)) {
			if (freezeUntil <= GetTickCount64()) {

				if (activeEnemy == 1)
					moveEnemyA(ax1, ax2, ay1, ay2, maze);

				else if (activeEnemy == 2)
					moveEnemyB(bx1, bx2, by1, by2, maze);

				else if (activeEnemy == 3)
					moveEnemyC(cx1, cx2, cy1, cy2, maze);

				else if (activeEnemy == 4)
					moveEnemyD(dx1, dx2, dy1, dy2, maze);
				// Redraw previously activated enemies that are now stationary

				if (enemyAStarted && activeEnemy != 1)
					enemyA(ax1, ay1, ax2, ay2);

				if (enemyBStarted && activeEnemy != 2)
					enemyB(bx1, by1, bx2, by2);

				if (enemyCStarted && activeEnemy != 3)
					enemyC(cx1, cy1, cx2, cy2);

				if (enemyDStarted && activeEnemy != 4)
					enemyD(dx1, dy1, dx2, dy2);
			}
		}
		Sleep(1);
	}

	// The win screen is already handled by finish() in the loop condition.
	// Only show the lose screen when the player runs out of lives.

	if (lives <= 0)
		endScreenChoice = loseScreen();
	else
		endScreenChoice = levelClearScreen(finishTime, record);

}
//=============================================================================================================================




//												Function definitions in the Game Functions



//=============================================================================================================================







//-------------------------------------------------- Backgroung Colour --------------------------------------------------------


void drawBackground()
{
	// Draw a large light-blue background
	myRect(0, 0, 1900, 1000, RGB(92, 179, 255), RGB(92, 179, 255));
}



//-------------------------------------------------- Draw the Blocks of Maze ---------------------------------------------------


void drawBlock(int x, int y)
{
	// Dark ocean background

	myRect(x, y, x + 70, y + 70, RGB(0, 25, 75), RGB(0, 35, 90));

	// Outer border

	myRect(x + 2, y + 2, x + 68, y + 68, RGB(0, 75, 125), RGB(0, 35, 90));

	// Upper water waves

	myLine(x + 6, y + 15, x + 18, y + 12, RGB(0, 115, 165));
	myLine(x + 18, y + 12, x + 29, y + 15, RGB(0, 115, 165));
	myLine(x + 29, y + 15, x + 41, y + 12, RGB(0, 115, 165));
	myLine(x + 41, y + 12, x + 60, y + 15, RGB(0, 115, 165));

	// Second wave

	myLine(x + 9, y + 26, x + 21, y + 22, RGB(0, 90, 150));
	myLine(x + 21, y + 22, x + 33, y + 26, RGB(0, 90, 150));
	myLine(x + 33, y + 26, x + 45, y + 22, RGB(0, 90, 150));
	myLine(x + 45, y + 22, x + 61, y + 26, RGB(0, 90, 150));

	// Large bubble

	myEllipse(x + 46, y + 30, x + 59, y + 43, RGB(90, 205, 220), RGB(15, 105, 155));

	// Small bubbles

	myEllipse(x + 29, y + 34, x + 35, y + 40, RGB(115, 220, 225), RGB(10, 95, 145));

	myEllipse(x + 61, y + 29, x + 66, y + 34, RGB(115, 220, 225), RGB(10, 95, 145));

	myEllipse(x + 39, y + 46, x + 44, y + 51, RGB(115, 220, 225), RGB(10, 95, 145));

	// Sea grass - left side

	myLine(x + 6, y + 67, x + 12, y + 52, RGB(0, 135, 80));
	myLine(x + 12, y + 67, x + 10, y + 47, RGB(0, 160, 90));
	myLine(x + 17, y + 67, x + 22, y + 51, RGB(0, 125, 75));
	myLine(x + 22, y + 67, x + 27, y + 55, RGB(0, 150, 85));

	// Sea grass - right side

	myLine(x + 47, y + 67, x + 43, y + 52, RGB(0, 140, 80));
	myLine(x + 53, y + 67, x + 59, y + 47, RGB(0, 160, 90));
	myLine(x + 59, y + 67, x + 63, y + 54, RGB(0, 125, 75));
	myLine(x + 65, y + 67, x + 67, y + 51, RGB(0, 150, 85));

	// Small grass in the middle

	myLine(x + 32, y + 67, x + 29, y + 60, RGB(0, 135, 75));
	myLine(x + 37, y + 67, x + 41, y + 58, RGB(0, 155, 85));
}


//--------------------------------------------------------- Draw the Maze ---------------------------------------------------------


void drawMaze(int arr[][cols])
{
	for (int r = 0;r < rows;r++)
	{

		for (int c = 0;c < cols;c++)
		{
			int x = startX + c * cellSize;
			int y = startY + r * cellSize;

			if (arr[r][c] == 1)
			{
				drawBlock(x, y);  // Draw the block at required position
			}
			if (arr[r][c] == 2)
			{
				drawGate(x, y);	  //  Draw the gate
			}


		}
	}
}



void freeze(int maze[][cols]) {
	// Draw a freeze block at the specified position
	int x1 = startX + 16 * cellSize + 15;
	int y1 = startY + 10 * cellSize + 15;
	int x2 = x1 + 40;
	int y2 = y1 + 40;
	// Draw the freeze block
	myEllipse(x1, y1, x2, y2, RGB(0, 255, 255), RGB(17, 17, 132));
	myLine(x1 + 7, (y1 + y2) / 2, x2 - 7, (y1 + y2) / 2, RGB(0, 255, 255));
	myLine((x1 + x2) / 2, y1 + 7, (x1 + x2) / 2, y2 - 7, RGB(0, 255, 255));
	myLine(x1 + 12, y1 + 12, x2 - 12, y2 - 12, RGB(0, 255, 255));
	myLine(x2 - 12, y1 + 12, x1 + 12, y2 - 12, RGB(0, 255, 255));
	// Mark the freeze block in the maze
	maze[10][16] = 11; // Assuming 11 represents a freeze block in the maze
}

void removeFreeze() {
	COLORREF background = RGB(92, 179, 255);

	// Remove the freeze block at the specified position
	int x1 = startX + 16 * cellSize + 15;
	int y1 = startY + 10 * cellSize + 15;
	int x2 = x1 + 40;
	int y2 = y1 + 40;
	// Draw the freeze block
	myEllipse(x1, y1, x2, y2, background, background);
}



bool freezeStatus(int& playerLeft, int& playerRight, int& playerTop, int& playerBottom, int maze[][cols], ULONGLONG& freezeStartTime, ULONGLONG& freezeUntil) {

	int blockX1 = startX + 16 * cellSize;
	int blockY1 = startY + 10 * cellSize;
	int blockX2 = blockX1 + cellSize;
	int blockY2 = blockY1 + cellSize;
	if (maze[10][16] == 11 && playerLeft < blockX2 && playerRight > blockX1 && playerTop < blockY2 && playerBottom > blockY1) {
		removeFreeze(); // Remove the freeze block from the screen
		soundFreeze(); //Play the freeze sound
		maze[10][16] = 0; // Remove the freeze block from the maze
		freezeStartTime = GetTickCount64(); // Record the time when the freeze effect starts
		freezeUntil = GetTickCount64() + 5000; // Set the freeze effect duration to 5 seconds

		return true; // Collision detected with freeze block
	}
	return false;    // No collision with freeze block
}

//------------------------------------------------- Draw the heart shape --------------------------------------------------------

const int heart[7][9] =
{
	{ 0, 1, 1, 0, 0, 0, 1, 1, 0 },
	{ 1, 1, 1, 1, 0, 1, 1, 1, 1 },
	{ 1, 1, 1, 1, 1, 1, 1, 1, 1 },
	{ 0, 1, 1, 1, 1, 1, 1, 1, 0 },
	{ 0, 0, 1, 1, 1, 1, 1, 0, 0 },
	{ 0, 0, 0, 1, 1, 1, 0, 0, 0 },
	{ 0, 0, 0, 0, 1, 0, 0, 0, 0 }
};

void paintHeart(int x, int y, COLORREF color) {

	for (int r = 0; r < 7; r++)
		for (int c = 0; c < 9; c++)
			if (heart[r][c] == 1)
				myRect(x + c * 5, y + r * 5, x + c * 5 + 5, y + r * 5 + 5, color, color);
}

void drawHeart(int maze[][cols], int& lives)
{
	int x = 0, y = 0;

	for (int r = 0; r < rows; r++)
		for (int c = 0; c < cols; c++)
			if (maze[r][c] == 8)
			{
				x = startX + c * cellSize + 15;
				y = startY + r * cellSize + 20;
				paintHeart(x, y, RGB(255, 35, 65));
			}
}

//------------------------------------------- Remove Heart for Health-----------------------------------------------------


void removeHeart(int maze[][cols], int lives)
{
	COLORREF background = RGB(92, 179, 255);

	int c = 23 + lives;

	int x = startX + c * cellSize + 15;
	int y = startY + 20;
	maze[0][c] = 0;
	paintHeart(x, y, background);
}

void drawAddedHeart(int maze[][cols], int& lives)
{
	int addX = 0, addY = 0;

	for (int c = 0; c < cols; c++) {
		int r = 0;
		if (maze[r][c] == 8) {
			addX = c + 1;
		}
	}
	maze[addY][addX] = 8;

	int x = startX + addX * cellSize + 15;
	int y = startY + 20;
	paintHeart(x, y, RGB(255, 35, 65));
}

//------------------------------------------------ Add Heart for Health -----------------------------------------------------

void addHeart(int maze[][cols], int ranX, int ranY) {

	maze[ranY][ranX] = 9; // Mark the heart position in the maze

	int x = startX + ranX * cellSize + 15;
	int y = startY + ranY * cellSize + 20;
	paintHeart(x, y, RGB(255, 35, 65));
}

void removeAddedHeart(int maze[][cols], int ranX, int ranY) {

	COLORREF background = RGB(92, 179, 255);

	int x = startX + ranX * cellSize + 15;
	int y = startY + ranY * cellSize + 20;
	paintHeart(x, y, background);
}

bool heartStatus(int& playerLeft, int& playerRight, int& playerTop, int& playerBottom, int maze[][cols], int& ranX, int& ranY, int& lives) {

	int blockX1 = startX + ranX * cellSize;
	int blockY1 = startY + ranY * cellSize;
	int blockX2 = blockX1 + cellSize;
	int blockY2 = blockY1 + cellSize;
	if (maze[ranY][ranX] == 9 && playerLeft < blockX2 && playerRight > blockX1 && playerTop < blockY2 && playerBottom > blockY1) {
		removeAddedHeart(maze, ranX, ranY); // Remove the heart from the screen
		soundHeart();    //Play the heart sound
		maze[ranY][ranX] = 0; // Remove the heart from the maze
		if (lives < 3) {
			bool isHeart = true;
			for (int r = 0; r < rows && isHeart; r++) {
				for (int c = 0; c < cols && isHeart; c++) {
					if (maze[r][c] == 8) {
						maze[r][c] = 8;
						isHeart = false;
					}
				}
			}
			drawAddedHeart(maze, lives); // Draw a new heart on the screen
			lives++;
		}
		else {
			do {
				ranX = rand() % cols;
				ranY = rand() % (rows - 1) + 1;
			} while (maze[ranY][ranX] != 0);
			addHeart(maze, ranX, ranY); // Add a new heart if lives are already 3
		}
		return true; // Collision detected with heart
	}
	return false; // No collision with key
}

//-------------------------------------------------------- Draw the Gate --------------------------------------------------------


void drawGate(int x, int y)
{
	// Outer frame

	myRect(x + 3, y + 3, x + 67, y + 67, RGB(100, 75, 10), RGB(35, 30, 15));

	// Left and right golden doors

	myRect(x + 10, y + 10, x + 34, y + 64, RGB(220, 175, 30), RGB(172, 125, 12));

	myRect(x + 36, y + 10, x + 60, y + 64, RGB(220, 175, 30), RGB(172, 125, 12));

	// Vertical bars

	myLine(x + 16, y + 14, x + 16, y + 60, RGB(90, 65, 10));

	myLine(x + 28, y + 14, x + 28, y + 60, RGB(90, 65, 10));

	myLine(x + 42, y + 14, x + 42, y + 60, RGB(90, 65, 10));

	myLine(x + 54, y + 14, x + 54, y + 60, RGB(90, 65, 10));

	// Horizontal bars

	myLine(x + 10, y + 28, x + 60, y + 28, RGB(90, 65, 10));

	myLine(x + 10, y + 48, x + 60, y + 48, RGB(90, 65, 10));

	// Golden lock

	myEllipse(x + 29, y + 32, x + 41, y + 44, RGB(255, 220, 50), RGB(172, 125, 12));

	myRect(x + 33, y + 41, x + 37, y + 48, RGB(255, 220, 50), RGB(172, 125, 12));
}

//----------------------------------------------------- Remove the Gate ------------------------------------------------

void removeGate(int maze[][cols])
{
	maze[11][24] = 100;
	myRect(startX + 24 * cellSize, startY + 11 * cellSize, startX + 25 * cellSize, startY + 12 * cellSize, RGB(92, 179, 255), RGB(92, 179, 255));
}

//-------------------------------------------------------- Draw the key ---------------------------------------------------

void key(int maze[][cols], int randomX, int randomY) {
	int key[6][10] = {
		{ 0,0,0,0,0,0,1,1,1,1 },
		{ 0,1,1,0,0,0,1,1,1,1 },
		{ 1,1,1,1,1,1,1,0,0,1 },
		{ 1,1,1,1,1,1,1,0,0,1 },
		{ 0,1,1,0,0,0,1,1,1,1 },
		{ 0,0,0,0,0,0,1,1,1,1 }
	};


	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 10; j++) {
			if (key[i][j] == 1) {
				myRect(startX + randomX * cellSize + 15 + j * 4, startY + randomY * cellSize + 23 + i * 4, startX + randomX * cellSize + 15 + j * 4 + 4, startY + randomY * cellSize + 23 + i * 4 + 4, RGB(255, 215, 0), RGB(255, 215, 0));
			}
		}
	}
}


//----------------------------------------------------- Key Status to open the Gate ------------------------------------------------------


bool keyStatus(int& playerLeft, int& playerRight, int& playerTop, int& playerBottom, int maze[][cols], int randomX, int randomY) {

	char txt[] = "You have collected the key!";

	int blockX1 = startX + randomX * cellSize;
	int blockY1 = startY + randomY * cellSize;
	int blockX2 = blockX1 + cellSize;
	int blockY2 = blockY1 + cellSize;
	if (maze[randomY][randomX] == 3 && playerLeft < blockX2 && playerRight > blockX1 && playerTop < blockY2 && playerBottom > blockY1) {
		removeKey(randomX, randomY); // Remove the key from the screen
		soundKey(); //play the key sound
		myDrawTextWithFont(600, 900, 40, txt, RGB(0, 0, 0), RGB(92, 179, 255));
		maze[randomY][randomX] = 0; // Remove the key from the maze
		maze[11][24] = 100;
		return true; // Collision detected with key
	}
	return false;
}

//--------------------------------------------------------- Remove the key --------------------------------------------------------------

void removeKey(int randomX, int randomY) {

	COLORREF background = RGB(92, 179, 255);

	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 10; j++) {
			myRect(startX + randomX * cellSize + 15 + j * 4, startY + randomY * cellSize + 23 + i * 4, startX + randomX * cellSize + 15 + j * 4 + 4, startY + randomY * cellSize + 23 + i * 4 + 4, background, background);
		}
	}
}

// ----------------------------------------------------- Draw the Player of the Game -----------------------------------------------------


void player(int& x1, int& x2, int& y1, int& y2)
{
	COLORREF ship = RGB(101, 67, 33);
	COLORREF black = RGB(0, 0, 0);
	COLORREF poll = RGB(92, 64, 51);
	COLORREF white = RGB(255, 255, 255);
	COLORREF  red = RGB(255, 0, 0);


	myRect(x1, y1, x2, y2, ship, ship);
	myRect(x1, y1 - 5, x1 - (x2 - x1) / 6.0, y1 - 5 + (y2 - y1) / 1.12, ship, ship);
	myRect(x1, y1 - 5, x1 - (x2 - x1) / 3.0, y1 - 5 + (y2 - y1) / 3.125, ship, ship);
	myRect(x2, y1 - 5, x2 + (x2 - x1) / 6.0, y1 - 5 + (y2 - y1) / 1.12, ship, ship);
	myRect(x2, y1 - 5, x2 + (x2 - x1) / 3.0, y1 - 5 + (y2 - y1) / 3.125, ship, ship);
	myRect(x1 + (x2 - x1) / 5.56, y1 + (y2 - y1) / 3.0, x1 + (x2 - x1) / 3.03, y1 + (y2 - y1) / 1.5, black, black);
	myRect(x2 - (x2 - x1) / 3.03, y1 + (y2 - y1) / 3.0, x2 - (x2 - x1) / 5.56, y1 + (y2 - y1) / 1.5, black, black);
	myRect(x1 + (x2 - x1) / 2.5, y1, x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) * 2.25, poll, poll);
	myRect(x1 + (x2 - x1) / 10.0, y1 - (y2 - y1) / 1.8, x2 - (x2 - x1) / 10.0, y1 - (y2 - y1) / 1.8 - (y2 - y1) / 1.125, white, white);
	myRect(x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) / 0.549, x2 - (x2 - x1) / 2.5 + (x2 - x1) / 4.0, y1 - (y2 - y1) / 0.549 - (y2 - y1) / 2.25, red, red);
	myRect(x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) / 0.549, x2 - (x2 - x1) / 2.5 + (x2 - x1) / 2.86, y1 - (y2 - y1) / 0.549 - (y2 - y1) / 4.5, red, red);

}

//--------------------------------------------------- Draw the Enemy A ---------------------------------------------------

void enemyA(int ax1, int ay1, int ax2, int ay2) {
	COLORREF  red = RGB(255, 0, 0);
	COLORREF ship = red;
	COLORREF black = RGB(0, 0, 0);
	COLORREF poll = red;
	COLORREF white = RGB(255, 255, 255);

	myRect(ax1, ay1, ax2, ay2, ship, ship);
	myRect(ax1, ay1 - 5, ax1 - (ax2 - ax1) / 6.0, ay1 - 5 + (ay2 - ay1) / 1.12, ship, ship);
	myRect(ax2, ay1 - 5, ax2 + (ax2 - ax1) / 6.0, ay1 - 5 + (ay2 - ay1) / 1.12, ship, ship);
	myRect(ax1 + (ax2 - ax1) / 5.56, ay1 + (ay2 - ay1) / 3.0, ax1 + (ax2 - ax1) / 3.03, ay1 + (ay2 - ay1) / 1.5, black, black);
	myRect(ax2 - (ax2 - ax1) / 3.03, ay1 + (ay2 - ay1) / 3.0, ax2 - (ax2 - ax1) / 5.56, ay1 + (ay2 - ay1) / 1.5, black, black);
	myRect(ax1 + (ax2 - ax1) / 2.5, ay1, ax2 - (ax2 - ax1) / 2.5, ay1 - (ay2 - ay1) * 2.25, poll, poll);
	myRect(ax1 + (ax2 - ax1) / 10.0, ay1 - (ay2 - ay1) / 1.8, ax2 - (ax2 - ax1) / 10.0, ay1 - (ay2 - ay1) / 1.8 - (ay2 - ay1) / 1.125, white, white);

}

//--------------------------------------------------- Draw the Enemy B -------------------------------------------------------

void enemyB(int bx1, int by1, int bx2, int by2)
{
	COLORREF  pink = RGB(255, 141, 161);
	COLORREF ship = pink;
	COLORREF black = RGB(0, 0, 0);
	COLORREF poll = pink;
	COLORREF white = RGB(255, 255, 255);

	myRect(bx1, by1, bx2, by2, ship, ship);
	myRect(bx1, by1 - 5, bx1 - (bx2 - bx1) / 6.0, by1 - 5 + (by2 - by1) / 1.12, ship, ship);
	myRect(bx2, by1 - 5, bx2 + (bx2 - bx1) / 6.0, by1 - 5 + (by2 - by1) / 1.12, ship, ship);
	myRect(bx1 + (bx2 - bx1) / 5.56, by1 + (by2 - by1) / 3.0, bx1 + (bx2 - bx1) / 3.03, by1 + (by2 - by1) / 1.5, black, black);
	myRect(bx2 - (bx2 - bx1) / 3.03, by1 + (by2 - by1) / 3.0, bx2 - (bx2 - bx1) / 5.56, by1 + (by2 - by1) / 1.5, black, black);
	myRect(bx1 + (bx2 - bx1) / 2.5, by1, bx2 - (bx2 - bx1) / 2.5, by1 - (by2 - by1) * 2.25, poll, poll);
	myRect(bx1 + (bx2 - bx1) / 10.0, by1 - (by2 - by1) / 1.8, bx2 - (bx2 - bx1) / 10.0, by1 - (by2 - by1) / 1.8 - (by2 - by1) / 1.125, white, white);

}

//--------------------------------------------------- Draw the Enemy C -------------------------------------------------------

void enemyC(int cx1, int cy1, int cx2, int cy2)
{
	COLORREF  blue = RGB(0, 0, 255);
	COLORREF ship = blue;
	COLORREF black = RGB(0, 0, 0);
	COLORREF poll = blue;
	COLORREF white = RGB(255, 255, 255);

	myRect(cx1, cy1, cx2, cy2, ship, ship);
	myRect(cx1, cy1 - 5, cx1 - (cx2 - cx1) / 6.0, cy1 - 5 + (cy2 - cy1) / 1.12, ship, ship);
	myRect(cx2, cy1 - 5, cx2 + (cx2 - cx1) / 6.0, cy1 - 5 + (cy2 - cy1) / 1.12, ship, ship);
	myRect(cx1 + (cx2 - cx1) / 5.56, cy1 + (cy2 - cy1) / 3.0, cx1 + (cx2 - cx1) / 3.03, cy1 + (cy2 - cy1) / 1.5, black, black);
	myRect(cx2 - (cx2 - cx1) / 3.03, cy1 + (cy2 - cy1) / 3.0, cx2 - (cx2 - cx1) / 5.56, cy1 + (cy2 - cy1) / 1.5, black, black);
	myRect(cx1 + (cx2 - cx1) / 2.5, cy1, cx2 - (cx2 - cx1) / 2.5, cy1 - (cy2 - cy1) * 2.25, poll, poll);
	myRect(cx1 + (cx2 - cx1) / 10.0, cy1 - (cy2 - cy1) / 1.8, cx2 - (cx2 - cx1) / 10.0, cy1 - (cy2 - cy1) / 1.8 - (cy2 - cy1) / 1.125, white, white);

}

//--------------------------------------------------- Draw the Enemy D -------------------------------------------------------

void enemyD(int dx1, int dy1, int dx2, int dy2)
{
	COLORREF  orange = RGB(255, 165, 0);
	COLORREF ship = orange;
	COLORREF black = RGB(0, 0, 0);
	COLORREF poll = orange;
	COLORREF white = RGB(255, 255, 255);

	myRect(dx1, dy1, dx2, dy2, ship, ship);
	myRect(dx1, dy1 - 5, dx1 - (dx2 - dx1) / 6.0, dy1 - 5 + (dy2 - dy1) / 1.12, ship, ship);
	myRect(dx2, dy1 - 5, dx2 + (dx2 - dx1) / 6.0, dy1 - 5 + (dy2 - dy1) / 1.12, ship, ship);
	myRect(dx1 + (dx2 - dx1) / 5.56, dy1 + (dy2 - dy1) / 3.0, dx1 + (dx2 - dx1) / 3.03, dy1 + (dy2 - dy1) / 1.5, black, black);
	myRect(dx2 - (dx2 - dx1) / 3.03, dy1 + (dy2 - dy1) / 3.0, dx2 - (dx2 - dx1) / 5.56, dy1 + (dy2 - dy1) / 1.5, black, black);
	myRect(dx1 + (dx2 - dx1) / 2.5, dy1, dx2 - (dx2 - dx1) / 2.5, dy1 - (dy2 - dy1) * 2.25, poll, poll);
	myRect(dx1 + (dx2 - dx1) / 10.0, dy1 - (dy2 - dy1) / 1.8, dx2 - (dx2 - dx1) / 10.0, dy1 - (dy2 - dy1) / 1.8 - (dy2 - dy1) / 1.125, white, white);

}


//----------------------------------------------------- Control the Movement of the Player ---------------------------------------------------


void movePlayer(int& x1, int& x2, int& y1, int& y2, int& playerLeft, int& playerRight, int& playerTop, int& playerBottom, int maze[][cols], int speed) {

	int dx = 0, dy = 0;
	if (GetAsyncKeyState('D') & 0x8000)					// Press D to mmove right
		dx = speed;
	else if (GetAsyncKeyState('A') & 0x8000)			// Press A to move left
		dx = -speed;
	else if (GetAsyncKeyState('W') & 0x8000)			// Press W to move Upward
		dy = -speed;
	else if (GetAsyncKeyState('S') & 0x8000)			// Press S ro mmove Down
		dy = speed;


	if ((dx != 0 || dy != 0) && checkCollision(x1 + dx, y1 + dy, x2 + dx, y2 + dy, maze)) {
		removePlayer(x1, x2, y1, y2);
		x1 += dx, x2 += dx, y1 += dy, y2 += dy;
		player(x1, x2, y1, y2);
	}
}

//------------------------------------------------- Check the Collison with wall -----------------------------------------------


bool checkCollision(int x1, int y1, int x2, int y2, int maze[][cols])
{
	int left = x1 - (x2 - x1) / 2.7;
	int right = x2 + (x2 - x1) / 2.7;
	int top = y1 - (y2 - y1) * 2.3;
	int bottom = y2;

	for (int r = 0; r < rows; r++)
		for (int c = 0; c < cols; c++)
			if (maze[r][c] == 1 || maze[r][c] == 2 || maze[r][c] == 12)
			{
				int cellLeft = startX + c * cellSize, cellTop = startY + r * cellSize;
				int cellRight = cellLeft + cellSize, cellBottom = cellTop + cellSize;
				if (left < cellRight && right > cellLeft && top < cellBottom && bottom > cellTop)
					return false;   // overlaps a wall
			}
	return true;                    // free to be here
}

//--------------------------------------------- Remove the previous Character as player moves ----------------------------------------------


void removePlayer(int x1, int  x2, int y1, int y2)
{

	COLORREF background = RGB(92, 179, 255);

	myRect(x1, y1, x2, y2, background, background);
	myRect(x1, y1 - 5, x1 - (x2 - x1) / 6.0, y1 - 5 + (y2 - y1) / 1.12, background, background);
	myRect(x1, y1 - 5, x1 - (x2 - x1) / 3.0, y1 - 5 + (y2 - y1) / 3.125, background, background);
	myRect(x2, y1 - 5, x2 + (x2 - x1) / 6.0, y1 - 5 + (y2 - y1) / 1.12, background, background);
	myRect(x2, y1 - 5, x2 + (x2 - x1) / 3.0, y1 - 5 + (y2 - y1) / 3.125, background, background);
	myRect(x1 + (x2 - x1) / 5.56, y1 + (y2 - y1) / 3.0, x1 + (x2 - x1) / 3.03, y1 + (y2 - y1) / 1.5, background, background);
	myRect(x2 - (x2 - x1) / 3.03, y1 + (y2 - y1) / 3.0, x2 - (x2 - x1) / 5.56, y1 + (y2 - y1) / 1.5, background, background);
	myRect(x1 + (x2 - x1) / 2.5, y1, x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) * 2.25, background, background);
	myRect(x1 + (x2 - x1) / 10.0, y1 - (y2 - y1) / 1.8, x2 - (x2 - x1) / 10.0, y1 - (y2 - y1) / 1.8 - (y2 - y1) / 1.125, background, background);
	myRect(x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) / 0.549, x2 - (x2 - x1) / 2.5 + (x2 - x1) / 4.0, y1 - (y2 - y1) / 0.549 - (y2 - y1) / 2.25, background, background);
	myRect(x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) / 0.549, x2 - (x2 - x1) / 2.5 + (x2 - x1) / 2.86, y1 - (y2 - y1) / 0.549 - (y2 - y1) / 4.5, background, background);
}

//------------------------------------------------------------------- Enemy Chase System -------------------------------------------------------------------------------

 // Check enemy is closer

bool isNearEnemy(int playerX, int playerY, int enemyX, int enemyY)
{
	int dx = playerX - enemyX;
	int dy = playerY - enemyY;
	int detectionRange = 210; // About three maze cells
	return (dx * dx + dy * dy <= detectionRange * detectionRange);
}
// Initial rouite to reach the player

bool initialRoute(int enemyX, int enemyY, int playerX, int playerY, int maze[][cols], bool blockGate)
{
	int startC = (enemyX - startX - 20) / cellSize;
	int startR = (enemyY - startY - 40) / cellSize;
	int targetC = (playerX - startX) / cellSize;
	int targetR = (playerY - startY) / cellSize;

	if (startR < 0 || startR >= rows || startC < 0 || startC >= cols ||
		targetR < 0 || targetR >= rows || targetC < 0 || targetC >= cols)
		return false;

	// to know the reachable cells and previous cells

	int parentR[rows][cols], parentC[rows][cols];
	int queueR[rows * cols], queueC[rows * cols];
	bool visited[rows][cols] = {};
	int front = 0, rear = 0;

	for (int r = 0; r < rows; r++)
		for (int c = 0; c < cols; c++)
			parentR[r][c] = parentC[r][c] = -1;

	queueR[rear] = startR;
	queueC[rear] = startC;
	rear++;
	visited[startR][startC] = true;

	int rowMove[4] = { -1, 1, 0, 0 };
	int colMove[4] = { 0, 0, -1, 1 };

	while (front < rear && !visited[targetR][targetC])
	{
		int r = queueR[front];
		int c = queueC[front];
		front++;

		for (int d = 0; d < 4; d++)
		{
			int nr = r + rowMove[d];
			int nc = c + colMove[d];

			if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || visited[nr][nc])
				continue;
			if (maze[nr][nc] == 1 || maze[nr][nc] == 2 || maze[nr][nc] == 12)
				continue;
			if (blockGate && nr == 11 && nc == 24)
				continue;

			visited[nr][nc] = true;
			parentR[nr][nc] = r;
			parentC[nr][nc] = c;
			queueR[rear] = nr;
			queueC[rear] = nc;
			rear++;
		}
	}

	if (!visited[targetR][targetC])
		return false;

	int reverseR[rows * cols], reverseC[rows * cols];
	int count = 0;
	int r = targetR, c = targetC;
	while (r != startR || c != startC)
	{
		reverseR[count] = r;
		reverseC[count] = c;
		count++;
		int previousR = parentR[r][c];
		int previousC = parentC[r][c];
		r = previousR;
		c = previousC;
	}
	reverseR[count] = startR;
	reverseC[count] = startC;
	count++;

	routeCount = 0;
	for (int i = count - 1; i >= 0; i--)
	{
		routeX[routeCount] = startX + reverseC[i] * cellSize + 20;
		routeY[routeCount] = startY + reverseR[i] * cellSize + 40;
		routeCount++;
	}

	// The player may be away from the centre of the cell. Add the exact activation position. 

	if (routeX[routeCount - 1] != playerX || routeY[routeCount - 1] != playerY)
	{
		routeX[routeCount] = playerX;
		routeY[routeCount] = playerY;
		routeCount++;
	}

	routeIndex = 1;
	return true;
}
bool enemyChase(int number, int enemyX, int enemyY, int playerX, int playerY, int maze[][cols])
{
	if (!initialRoute(enemyX, enemyY, playerX, playerY, maze, number >= 3))// first check is initial route reachable
		return false;

	activeEnemy = number;
	trailIndex = 1;
	playerWaiting = 0;
	enemyConnecting = (routeCount > 1);

	if (number == 1)
	{
		pathCountA = 1;
		pathAX[0] = playerX;
		pathAY[0] = playerY;
	}
	else if (number == 2)
	{
		pathCountB = 1;
		pathBX[0] = playerX;
		pathBY[0] = playerY;
	}
	else if (number == 3)
	{
		pathCountC = 1;
		pathCX[0] = playerX;
		pathCY[0] = playerY;
	}
	else if (number == 4)
	{
		pathCountD = 1;
		pathDX[0] = playerX;
		pathDY[0] = playerY;
	}
	return true;
}

void recordPlayerPosition(int playerX, int playerY)
{
	if (activeEnemy == 1 && pathCountA < maxTrail)
	{
		if (pathAX[pathCountA - 1] != playerX || pathAY[pathCountA - 1] != playerY)
		{
			pathAX[pathCountA] = playerX; pathAY[pathCountA] = playerY; pathCountA++;
		}
	}
	else if (activeEnemy == 2 && pathCountB < maxTrail)
	{
		if (pathBX[pathCountB - 1] != playerX || pathBY[pathCountB - 1] != playerY)
		{
			pathBX[pathCountB] = playerX; pathBY[pathCountB] = playerY; pathCountB++;
		}
	}
	else if (activeEnemy == 3 && pathCountC < maxTrail)
	{
		if (pathCX[pathCountC - 1] != playerX || pathCY[pathCountC - 1] != playerY)
		{
			pathCX[pathCountC] = playerX; pathCY[pathCountC] = playerY; pathCountC++;
		}
	}
	else if (activeEnemy == 4 && pathCountD < maxTrail)
	{
		if (pathDX[pathCountD - 1] != playerX || pathDY[pathCountD - 1] != playerY)
		{
			pathDX[pathCountD] = playerX; pathDY[pathCountD] = playerY; pathCountD++;
		}
	}
}

int getTrailCount()
{
	if (activeEnemy == 1) return pathCountA;
	if (activeEnemy == 2) return pathCountB;
	if (activeEnemy == 3) return pathCountC;
	if (activeEnemy == 4) return pathCountD;
	return 0;
}

int getTrailX(int index)
{
	if (activeEnemy == 1) return pathAX[index];
	if (activeEnemy == 2) return pathBX[index];
	if (activeEnemy == 3) return pathCX[index];
	return pathDX[index];
}

int getTrailY(int index)
{
	if (activeEnemy == 1) return pathAY[index];
	if (activeEnemy == 2) return pathBY[index];
	if (activeEnemy == 3) return pathCY[index];
	return pathDY[index];
}

bool canEnemyMove(int x1, int y1, int x2, int y2, int maze[][cols], bool blockGate)
{
	if (!checkCollision(x1, y1, x2, y2, maze)) // check the collision with walls
		return false;

	if (blockGate)
	{
		int left = x1 - (x2 - x1) / 3.0;
		int right = x2 + (x2 - x1) / 3.0;
		int top = y1 - (y2 - y1) * 2.4;
		int bottom = y2;
		int gateLeft = startX + 24 * cellSize;
		int gateTop = startY + 11 * cellSize;
		int gateRight = gateLeft + cellSize;
		int gateBottom = gateTop + cellSize;
		if (left < gateRight && right > gateLeft && top < gateBottom && bottom > gateTop)
			return false;
	}
	return true;
}

bool moveEnemy(int& x1, int& x2, int& y1, int& y2, int targetX, int targetY, int maze[][cols], bool blockGate, int enemyNumber) // move the enemy with checking multiple conditions
{
	const int speed = 3; // Slightly faster chase movement while preserving the original animation
	int dx = 0, dy = 0;

	// Trail points are recorded one direction at a time. For the initial connection,
	// move horizontally first and then vertically inside the target cell.
	if (x1 < targetX) dx = (targetX - x1 < speed) ? targetX - x1 : speed;
	else if (x1 > targetX) dx = (x1 - targetX < speed) ? targetX - x1 : -speed;
	else if (y1 < targetY) dy = (targetY - y1 < speed) ? targetY - y1 : speed;
	else if (y1 > targetY) dy = (y1 - targetY < speed) ? targetY - y1 : -speed;

	if (dx != 0 || dy != 0)
	{
		if (canEnemyMove(x1 + dx, y1 + dy, x2 + dx, y2 + dy, maze, blockGate))
		{
			removePlayer(x1, x2, y1, y2);
			x1 += dx; x2 += dx;
			y1 += dy; y2 += dy;
			if (enemyNumber == 1) enemyA(x1, y1, x2, y2);
			else if (enemyNumber == 2) enemyB(x1, y1, x2, y2);
			else if (enemyNumber == 3) enemyC(x1, y1, x2, y2);
			else enemyD(x1, y1, x2, y2);
		}
	}
	return (x1 == targetX && y1 == targetY);
}

void moveChasingEnemy(int& x1, int& x2, int& y1, int& y2, int maze[][cols], bool blockGate, int enemyNumber)
{
	if (enemyConnecting)
	{
		if (routeIndex < routeCount)
		{
			if (moveEnemy(x1, x2, y1, y2, routeX[routeIndex], routeY[routeIndex], maze, blockGate, enemyNumber))
				routeIndex++;
		}
		if (routeIndex >= routeCount)
		{
			enemyConnecting = false;
			trailIndex = 1;
		}
		return;
	}

	int count = getTrailCount();
	if (count <= 1 || trailIndex >= count)
		return;

	// Keep a short gap while the player is moving. If the player has been idle for about half a second,
	// remove the gap so the enemy continues along the saved trail to the player.
	int lastTarget = count - 1;
	if (playerWaiting < 50 && lastTarget > trailIndex + 5)
		lastTarget -= 5;

	if (trailIndex <= lastTarget)
	{
		if (moveEnemy(x1, x2, y1, y2, getTrailX(trailIndex), getTrailY(trailIndex), maze, blockGate, enemyNumber))
			trailIndex++;
	}
}

void moveEnemyA(int& ax1, int& ax2, int& ay1, int& ay2, int maze[][cols])
{
	if (activeEnemy == 1)
		moveChasingEnemy(ax1, ax2, ay1, ay2, maze, false, 1);
}

void moveEnemyB(int& bx1, int& bx2, int& by1, int& by2, int maze[][cols])
{
	if (activeEnemy == 2)
		moveChasingEnemy(bx1, bx2, by1, by2, maze, false, 2);
}

void moveEnemyC(int& cx1, int& cx2, int& cy1, int& cy2, int maze[][cols])
{
	if (activeEnemy == 3)
		moveChasingEnemy(cx1, cx2, cy1, cy2, maze, true, 3);
}
void moveEnemyD(int& dx1, int& dx2, int& dy1, int& dy2, int maze[][cols])
{
	if (activeEnemy == 4)
		moveChasingEnemy(dx1, dx2, dy1, dy2, maze, true, 4);
}

//-------------------------------------------------------- Detect the Collision with Enemy ----------------------------------------------------

bool enemyCollision(int maze[][cols], int playerLeft, int playerRight,
	int playerTop, int playerBottom,
	int& enemyLeft, int& enemyRight,
	int& enemyTop, int& enemyBottom,
	int& lives, bool& keyStatusFlag, bool& wasTouching,
	int& randomX, int& randomY)
{

	char keyLost[] = "        You have lost the key!      ";
	if (playerLeft < enemyRight &&
		playerRight > enemyLeft &&
		playerTop < enemyBottom &&
		playerBottom > enemyTop)
	{
		if (!wasTouching && lives > 0)
		{
			lives--;
			soundHit(); // play the sound for enemy collision
			wasTouching = true;
			if (keyStatusFlag)
			{
				myDrawTextWithFont(600, 900, 40, keyLost, RGB(0, 0, 0), RGB(92, 179, 255));
				keyStatusFlag = false; // Reset the key status flag
				do
				{
					randomX = rand() % cols;
					randomY = rand() % (rows - 1) + 1;
				} while (maze[randomY][randomX] != 0);
				maze[randomY][randomX] = 3; // Place the key at a new random position
				key(maze, randomX, randomY); // Redraw the key at a new random position
				maze[11][24] = 2; // Reset the gate to its original state
				drawGate(startX + 24 * cellSize, startY + 11 * cellSize); // Redraw the gate
			}

			return true;
		}
	}
	else
	{
		wasTouching = false;
	}

	return false;
}

void enemyKeyHeartCollision(int& x1, int& y1, int& x2, int& y2, int maze[][cols], int& randomX, int& randomY, int& ranX, int& ranY) {

	int blockX1h = startX + ranX * cellSize;
	int blockY1h = startY + ranY * cellSize;
	int blockX2h = blockX1h + cellSize;
	int blockY2h = blockY1h + cellSize;

	if (maze[ranY][ranX] == 9 && x1 < blockX2h && x2 > blockX1h && y1 < blockY2h && y2 > blockY1h) {
		removeAddedHeart(maze, ranX, ranY); // Remove the heart from the screen
		soundHeart();    //Play the heart sound
		maze[ranY][ranX] = 0; // Remove the heart from the maze

		do {
			ranX = rand() % cols;
			ranY = rand() % (rows - 1) + 1;
		} while (maze[ranY][ranX] != 0);
		maze[ranY][ranX] = 9;
		addHeart(maze, ranX, ranY); // Add a new heart if lives are already 3
	}

	int blockX1k = startX + randomX * cellSize;
	int blockY1k = startY + randomY * cellSize;
	int blockX2k = blockX1k + cellSize;
	int blockY2k = blockY1k + cellSize;

	if (maze[randomY][randomX] == 3 && x1 < blockX2k && x2 > blockX1k && y1 < blockY2k && y2 > blockY1k) {
		removeKey(randomX, randomY); // Remove the heart from the screen
		soundHeart();    //Play the heart sound
		maze[randomY][randomX] = 0; // Remove the heart from the maze

		do {
			randomX = rand() % cols;
			randomY = rand() % (rows - 1) + 1;
		} while (maze[randomY][randomX] != 0);
		maze[randomY][randomX] = 3;
		key(maze, randomX, randomY);
	}
}


//---------------------------------------------------------- Victory Message --------------------------------------------------------

bool finish(int maze[][cols], int left, int right, int top, int bottom, ULONGLONG& startTime, ULONGLONG& finishTime)
{
	if (maze[11][24] == 100 && left >= startX + 24 * cellSize && right <= startX + (24 + 1) * cellSize && top > startY + 11 * cellSize && bottom <= startY + (11 + 1) * cellSize) {
		finishTime = (GetTickCount64() - startTime) / 1000; // convert milliseconds to seconds
		return true;
	}
	return false;
}

void completionTime(ULONGLONG& finishTime) {
	char complete[9];
	int n = finishTime;

	if (finishTime > 100000) {
		complete[7] = '\0';
		int i = 6;
		while (n > 0) {
			if (i == 3)
				complete[i--] = '.';
			else {
				int temp = n % 10;
				complete[i--] = temp + 48;
				n /= 10;
			}
		}
	}
	else if (finishTime > 10000) {
		complete[6] = '\0';
		int i = 5;
		while (n > 0) {
			if (i == 2)
				complete[i--] = '.';
			else {
				int temp = n % 10;
				complete[i--] = temp + 48;
				n /= 10;
			}
		}
	}
	char record[] = "Completion Time : ";
	char sec[] = "Seconds";
	myDrawTextWithFont(650, 500, 45, record, CREAM, BG);
	myDrawTextWithFont(950, 500, 45, complete, CREAM, BG);
	myDrawTextWithFont(1080, 500, 45, sec, CREAM, BG);

}


// Freezes the game until P is pressed again (continue) or M is pressed (back to the menu).
// Returns how long the pause lasted (in milliseconds). goToMenu becomes true if the player pressed M.
// clearBottom is the lowest y that may be cleared: the message is shown in the top strip of the screen
ULONGLONG pauseGame(int clearBottom, bool& goToMenu) {

	ULONGLONG pauseStart = GetTickCount64();
	COLORREF background = RGB(92, 179, 255);
	char choice = 0;						// stays 0 until the player presses P or M

	goToMenu = false;

	char text[] = "PAUSED    P = CONTINUE    M = MENU";
	myRect(450, 0, 1480, clearBottom, background, background);		// clear the strip
	myDrawTextWithFont(600, 20, 50, text, RGB(0, 0, 0), background);

	while (GetAsyncKeyState('P') & 0x8000)			// wait until the P that paused the game is released
		Sleep(10);

	while (choice == 0) {							// wait for P or M
		if (GetAsyncKeyState('P') & 0x8000)
			choice = 'P';
		else if (GetAsyncKeyState('M') & 0x8000)
			choice = 'M';
		Sleep(10);
	}

	while ((GetAsyncKeyState('P') & 0x8000) || (GetAsyncKeyState('M') & 0x8000))	// wait until that key is released too
		Sleep(10);

	while (_kbhit())								// throw away the keys pressed during the pause
		(void)_getch();

	if (choice == 'M')
		goToMenu = true;

	myRect(450, 0, 1480, clearBottom, background, background);		// remove the message

	return GetTickCount64() - pauseStart;
}



//================================================================================================================================================================
//================================================================================================================================================================






//==========================================================================================================================================
// 
// 
//
//                                                                Boss Level
// 
//
// 
//==========================================================================================================================================




//---------------------------------------------------- Constants and Global Variables ------------------------------------------------------

// Size of the boss maze (maze1)
const int bossRows = 15;			// rows of maze
const int bossCols = 27;			// columns of maze

// Inner edges of the arena: the open area between the walls of maze1
const int arenaLeft = cellSize;                     // right edge of the left wall
const int arenaRight = (bossCols - 1) * cellSize;    // left edge of the right wall
const int arenaTop = 2 * cellSize;                 // bottom edge of the top wall (row 1)
const int arenaBottom = (bossRows - 1) * cellSize;    // top edge of the bottom wall (last row)

// Bullet and combat settings
const int bulletSize = 15;      // width and height of every bullet
const int playerBulletSpeed = 25;      // pixels per frame
const int enemyBulletSpeed = 10;      // pixels per frame
const int enemyBulletCount = 5;       // bullets in one boss volley
const int volleyDelay = 2000;    // ms between the end of one volley and the start of the next
const int invulnerableTime = 800;     // ms the player cannot be hurt again after a hit

// Remaining lives. Both are reset at the start of every boss fight
int playerHealth = 5;
int bossHealth = 5;

// The player's bullet (x and y are the top-left corner of the bullet)
int playerBulletX = 0, playerBulletY = 0;
bool playerBulletActive = false;

// The boss shoots 5 bullets at once. Position i in every array below belongs to the same bullet
int enemyBulletX[enemyBulletCount], enemyBulletY[enemyBulletCount];
int enemyBulletDY[enemyBulletCount] = { 0, -1, 1, -2, 2 };		// how far each bullet moves up (-) or down (+) every frame
bool enemyBulletActive[enemyBulletCount];

// Time of the last hit on the player (so that one hit cannot take several lives)
ULONGLONG lastHitTime = 0;


//--------------------------------------------------------------- Boss Map -----------------------------------------------------------------

// 0 = open water, 1 = wall, 10 = player start, 4 = boss start
const int maze1[bossRows][bossCols] = {
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 },
	{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
	{ 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 },
};

void drawMaze1()
{
	for (int r = 0;r < bossRows;r++)
	{

		for (int c = 0;c < bossCols;c++)
		{
			int x = c * cellSize;
			int y = r * cellSize;

			if (maze1[r][c] == 1)
			{
				drawBlock(x, y);  // Draw the block at required position
			}
		}
	}
}


//---------------------------------------------------------- Drawing the Ships -------------------------------------------------------------

// Draws the player ship
void player1(int& x1, int& x2, int& y1, int& y2)
{
	COLORREF ship = RGB(101, 67, 33);
	COLORREF black = RGB(0, 0, 0);
	COLORREF poll = RGB(92, 64, 51);
	COLORREF white = RGB(255, 255, 255);
	COLORREF  red = RGB(255, 0, 0);


	myRect(x1, y1, x2, y2, ship, ship);
	myRect(x1, y1 - 5, x1 - (x2 - x1) / 6.0, y1 - 5 + (y2 - y1) / 1.12, ship, ship);
	myRect(x1, y1 - 5, x1 - (x2 - x1) / 3.0, y1 - 5 + (y2 - y1) / 3.125, ship, ship);
	myRect(x2, y1 - 5, x2 + (x2 - x1) / 6.0, y1 - 5 + (y2 - y1) / 1.12, ship, ship);
	myRect(x2, y1 - 5, x2 + (x2 - x1) / 3.0, y1 - 5 + (y2 - y1) / 3.125, ship, ship);
	myRect(x1 + (x2 - x1) / 5.56, y1 + (y2 - y1) / 3.0, x1 + (x2 - x1) / 3.03, y1 + (y2 - y1) / 1.5, black, black);
	myRect(x2 - (x2 - x1) / 3.03, y1 + (y2 - y1) / 3.0, x2 - (x2 - x1) / 5.56, y1 + (y2 - y1) / 1.5, black, black);
	myRect(x1 + (x2 - x1) / 2.5, y1, x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) * 2.25, poll, poll);
	myRect(x1 + (x2 - x1) / 10.0, y1 - (y2 - y1) / 1.8, x2 - (x2 - x1) / 10.0, y1 - (y2 - y1) / 1.8 - (y2 - y1) / 1.125, white, white);
	myRect(x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) / 0.549, x2 - (x2 - x1) / 2.5 + (x2 - x1) / 4.0, y1 - (y2 - y1) / 0.549 - (y2 - y1) / 2.25, red, red);
	myRect(x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) / 0.549, x2 - (x2 - x1) / 2.5 + (x2 - x1) / 2.86, y1 - (y2 - y1) / 0.549 - (y2 - y1) / 4.5, red, red);

}

// Draws the boss ship
void enemyBoss(int ax1, int ay1, int ax2, int ay2) {
	COLORREF  red = RGB(255, 0, 0);
	COLORREF ship = red;
	COLORREF black = RGB(0, 0, 0);
	COLORREF poll = red;
	COLORREF white = RGB(255, 255, 255);

	myRect(ax1, ay1, ax2, ay2, ship, ship);
	myRect(ax1, ay1 - 5, ax1 - (ax2 - ax1) / 6.0, ay1 - 5 + (ay2 - ay1) / 1.12, ship, ship);
	myRect(ax2, ay1 - 5, ax2 + (ax2 - ax1) / 6.0, ay1 - 5 + (ay2 - ay1) / 1.12, ship, ship);
	myRect(ax1 + (ax2 - ax1) / 5.56, ay1 + (ay2 - ay1) / 3.0, ax1 + (ax2 - ax1) / 3.03, ay1 + (ay2 - ay1) / 1.5, black, black);
	myRect(ax2 - (ax2 - ax1) / 3.03, ay1 + (ay2 - ay1) / 3.0, ax2 - (ax2 - ax1) / 5.56, ay1 + (ay2 - ay1) / 1.5, black, black);
	myRect(ax1 + (ax2 - ax1) / 2.5, ay1, ax2 - (ax2 - ax1) / 2.5, ay1 - (ay2 - ay1) * 2.25, poll, poll);
	myRect(ax1 + (ax2 - ax1) / 10.0, ay1 - (ay2 - ay1) / 1.8, ax2 - (ax2 - ax1) / 10.0, ay1 - (ay2 - ay1) / 1.8 - (ay2 - ay1) / 1.125, white, white);

}

// Erases a ship by painting its shape in the background colour
void removePlayer1(int x1, int  x2, int y1, int y2)
{

	COLORREF background = RGB(92, 179, 255);

	myRect(x1, y1, x2, y2, background, background);
	myRect(x1, y1 - 5, x1 - (x2 - x1) / 6.0, y1 - 5 + (y2 - y1) / 1.12, background, background);
	myRect(x1, y1 - 5, x1 - (x2 - x1) / 3.0, y1 - 5 + (y2 - y1) / 3.125, background, background);
	myRect(x2, y1 - 5, x2 + (x2 - x1) / 6.0, y1 - 5 + (y2 - y1) / 1.12, background, background);
	myRect(x2, y1 - 5, x2 + (x2 - x1) / 3.0, y1 - 5 + (y2 - y1) / 3.125, background, background);
	myRect(x1 + (x2 - x1) / 5.56, y1 + (y2 - y1) / 3.0, x1 + (x2 - x1) / 3.03, y1 + (y2 - y1) / 1.5, background, background);
	myRect(x2 - (x2 - x1) / 3.03, y1 + (y2 - y1) / 3.0, x2 - (x2 - x1) / 5.56, y1 + (y2 - y1) / 1.5, background, background);
	myRect(x1 + (x2 - x1) / 2.5, y1, x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) * 2.25, background, background);
	myRect(x1 + (x2 - x1) / 10.0, y1 - (y2 - y1) / 1.8, x2 - (x2 - x1) / 10.0, y1 - (y2 - y1) / 1.8 - (y2 - y1) / 1.125, background, background);
	myRect(x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) / 0.549, x2 - (x2 - x1) / 2.5 + (x2 - x1) / 4.0, y1 - (y2 - y1) / 0.549 - (y2 - y1) / 2.25, background, background);
	myRect(x2 - (x2 - x1) / 2.5, y1 - (y2 - y1) / 0.549, x2 - (x2 - x1) / 2.5 + (x2 - x1) / 2.86, y1 - (y2 - y1) / 0.549 - (y2 - y1) / 4.5, background, background);
}


//------------------------------------------------------- Collisions and Hit Boxes ---------------------------------------------------------

// Returns true if a ship at this position is free, false if it overlaps a wall
bool checkCollision1(int x1, int y1, int x2, int y2)
{
	int left = x1 - (x2 - x1) / 2.7;
	int right = x2 + (x2 - x1) / 2.7;
	int top = y1 - (y2 - y1) * 2.3;
	int bottom = y2;

	for (int r = 0; r < bossRows; r++)
		for (int c = 0; c < bossCols; c++)
			if (maze1[r][c] == 1)
			{
				int cellLeft = c * cellSize, cellTop = r * cellSize;
				int cellRight = cellLeft + cellSize, cellBottom = cellTop + cellSize;
				if (left < cellRight && right > cellLeft && top < cellBottom && bottom > cellTop)
					return false;   // overlaps a wall
			}
	return true;                    // free to be here
}

bool boxesOverlap(int l1, int t1, int r1, int b1, int l2, int t2, int r2, int b2) {
	return l1 < r2 && r1 > l2 && t1 < b2 && b1 > t2;
}


//--------------------------------------------------------------- Movement -----------------------------------------------------------------

void movePlayer1(int& x1, int& x2, int& y1, int& y2, int speed) {

	int dx = 0, dy = 0;
	if (GetAsyncKeyState('D') & 0x8000)					// Press D to move right
		dx = speed;
	else if (GetAsyncKeyState('A') & 0x8000)			// Press A to move left
		dx = -speed;
	else if (GetAsyncKeyState('W') & 0x8000)			// Press W to move Upward
		dy = -speed;
	else if (GetAsyncKeyState('S') & 0x8000)			// Press S to move Down
		dy = speed;

	// Throw away buffered key presses so they cannot pile up while playing
	while (_kbhit())
		(void)_getch();

	if ((dx != 0 || dy != 0) && checkCollision1(x1 + dx, y1 + dy, x2 + dx, y2 + dy)) {
		removePlayer1(x1, x2, y1, y2);
		x1 += dx, x2 += dx, y1 += dy, y2 += dy;
		player1(x1, x2, y1, y2);
	}
}

// Moves the boss up and down between the top and bottom walls
void moveEnemy1(int& ax1, int& ax2, int& ay1, int& ay2, int& direction) {

	const int step = 5;
	int height = ay2 - ay1;
	int mastTop = height * 2.3;          // how far the mast sticks out above the hull

	removePlayer1(ax1, ax2, ay1, ay2);          // erase the boss at its old position

	if (direction == 0) {                       // moving down
		if (ay2 + step > arenaBottom)
			direction = 1;
		else {
			ay1 += step;
			ay2 += step;
		}
	}
	else {                                      // moving up
		if (ay1 - mastTop - step < arenaTop)
			direction = 0;
		else {
			ay1 -= step;
			ay2 -= step;
		}
	}

	enemyBoss(ax1, ay1, ax2, ay2);
}


//-------------------------------------------------------------- Health Bar of player -----------------------------------------------------
void drawPlayerHealth()
{
	int x = 100;
	int y = 35;
	int width = 45;
	int height = 22;

	// Background of complete health bar
	myRect(x - 3, y - 3,
		x + 5 * width + 3, y + height + 3,
		RGB(0, 180, 100), RGB(15, 20, 25));

	for (int i = 0; i < 5; i++)
	{
		if (i < playerHealth)
			myRect(x + i * width, y, x + (i + 1) * width, y + height, RGB(0, 220, 100), RGB(0, 220, 100));
		else
			myRect(x + i * width, y, x + (i + 1) * width, y + height, RGB(55, 65, 70), RGB(55, 65, 70));
	}
}
//-------------------------------------------------------------- Health Bar of Boss -----------------------------------------------------

void drawBossHealth()
{
	int x = 1500;
	int y = 35;
	int width = 45;
	int height = 22;

	// Background of complete health bar
	myRect(x - 3, y - 3, x + 5 * width + 3, y + height + 3, RGB(200, 40, 40), RGB(25, 10, 15));

	for (int i = 0; i < 5; i++)
	{
		if (i < bossHealth)
			myRect(x + i * width, y, x + (i + 1) * width, y + height, RGB(255, 45, 45), RGB(255, 45, 45));
		else
			myRect(x + i * width, y, x + (i + 1) * width, y + height, RGB(65, 40, 45), RGB(65, 40, 45));
	}
}
//-------------------------------------------------------- Removal of Health --------------------------------------------------------
void removePlayerHealth()
{
	if (playerHealth > 0)
		playerHealth--;
}

void removeBossHealth()
{
	if (bossHealth > 0)
		bossHealth--;
}
//---------------------------------------------------------- Player and Enemy Info ------------------------------------------------------

void drawPlayerInfo()
{
	char player[] = "PLAYER";

	myDrawText(100, 5, 25, player, RGB(0, 0, 0), RGB(92, 179, 255));

	drawPlayerHealth();
}

void drawBossInfo()
{
	char enemy[] = "FINAL BOSS";

	myDrawText(1650, 5, 25, enemy, RGB(0, 0, 0), RGB(92, 179, 255));

	drawBossHealth();
}
//------------------------------------------------------------- Update health of player and enemy ------------------------------------------------
void updatePlayerHealth()
{
	if (playerHealth > 0)
	{
		removePlayerHealth();
		drawPlayerHealth();
	}
}

void updateBossHealth()
{
	if (bossHealth > 0)
	{
		removeBossHealth();
		drawBossHealth();
	}
}

//--------------------------------------------------------------- Bullets ------------------------------------------------------------------

// Draws one bullet (x and y are its top-left corner)
void drawBullet(int x, int y, COLORREF color) {
	myEllipse(x, y, x + bulletSize, y + bulletSize, color, color);
}

// Erases every bullet that is on the screen
void eraseBullets() {
	COLORREF background = RGB(92, 179, 255);

	if (playerBulletActive)
		drawBullet(playerBulletX, playerBulletY, background);

	for (int i = 0; i < enemyBulletCount; i++) {
		if (enemyBulletActive[i])
			drawBullet(enemyBulletX[i], enemyBulletY[i], background);
	}
}

// Draws every bullet that is on the screen in black
void drawBullets() {
	COLORREF black = RGB(0, 0, 0);

	if (playerBulletActive)
		drawBullet(playerBulletX, playerBulletY, black);

	for (int i = 0; i < enemyBulletCount; i++) {
		if (enemyBulletActive[i])
			drawBullet(enemyBulletX[i], enemyBulletY[i], black);
	}
}

// Takes one life from the player, but not if the player was hit a moment ago
bool damagePlayer() {
	ULONGLONG now = GetTickCount64();

	if (lastHitTime != 0 && now - lastHitTime < invulnerableTime)
		return false;

	lastHitTime = now;
	updatePlayerHealth();
	return true;
}

// Starts the player's bullet at the front of the ship
void firePlayerBullet(int x1, int x2, int y1, int y2) {
	playerBulletX = x2 + (x2 - x1) / 3 + 5;
	playerBulletY = y1 + (y2 - y1) / 2 - bulletSize / 2;
	playerBulletActive = true;
}

// Moves the player's bullet to the right and takes a life from the boss if it hits
void movePlayerBullet(int bossLeft, int bossTop, int bossRight, int bossBottom) {
	if (playerBulletActive) {
		playerBulletX += playerBulletSpeed;

		if (playerBulletX + bulletSize >= arenaRight)			// reached the right wall
			playerBulletActive = false;
		else if (boxesOverlap(playerBulletX, playerBulletY, playerBulletX + bulletSize, playerBulletY + bulletSize,
			bossLeft, bossTop, bossRight, bossBottom)) {
			playerBulletActive = false;
			updateBossHealth();
		}
	}
}

// Returns true if at least one boss bullet is still on the screen
bool anyEnemyBulletActive() {
	for (int i = 0; i < enemyBulletCount; i++) {
		if (enemyBulletActive[i])
			return true;
	}
	return false;
}

// The boss shoots all 5 bullets from the front of its ship
void fireEnemyBullets(int ax1, int ay1, int ay2) {
	for (int i = 0; i < enemyBulletCount; i++) {
		enemyBulletX[i] = ax1 - 15 - bulletSize;
		enemyBulletY[i] = ay1 + (ay2 - ay1) / 2 - bulletSize / 2;
		enemyBulletActive[i] = true;
	}
}

// Moves the boss bullets to the left. A bullet disappears at a wall, or when it hits the player
void moveEnemyBullets(int playerLeft, int playerTop, int playerRight, int playerBottom) {
	for (int i = 0; i < enemyBulletCount; i++) {
		if (enemyBulletActive[i]) {
			enemyBulletX[i] -= enemyBulletSpeed;
			enemyBulletY[i] += enemyBulletDY[i];

			if (enemyBulletX[i] < arenaLeft || enemyBulletY[i] < arenaTop || enemyBulletY[i] + bulletSize > arenaBottom)
				enemyBulletActive[i] = false;						// hit a wall
			else if (boxesOverlap(enemyBulletX[i], enemyBulletY[i], enemyBulletX[i] + bulletSize, enemyBulletY[i] + bulletSize,
				playerLeft, playerTop, playerRight, playerBottom)) {
				if (damagePlayer())
					enemyBulletActive[i] = false;
			}
		}
	}
}


//------------------------------------------------------------ The Boss Level --------------------------------------------------------------

void boss(ULONGLONG& record) {

	// Fresh start every time the boss level begins (also when playing it again)
	playerHealth = 5;
	bossHealth = 5;
	endScreenChoice = -1;
	playerBulletActive = false;
	for (int i = 0; i < enemyBulletCount; i++)
		enemyBulletActive[i] = false;
	lastHitTime = 0;

	drawBackground(); // Draw the background
	drawMaze1();       // Draw the maze
	drawPlayerInfo(); // Draw the player info
	drawBossInfo();  // Draw the boss info

	//---------------------------------------------- Starting Coordinates of Player ----------------------------------------


	int x1 = 0, y1 = 0, x2 = 0, y2 = 0;

	for (int r = 0; r < bossRows; r++) {
		for (int c = 0; c < bossCols; c++) {
			if (maze1[r][c] == 10) {
				x1 = c * cellSize + 20;
				x2 = x1 + 50;
				y1 = r * cellSize + 40;
				y2 = y1 + 22;
			}
		}
	}

	player1(x1, x2, y1, y2); // Draw the player at starting position

	//------------------------------------------------ Starting Coordinates of the Boss -------------------------------------------

	int ax1 = 0, ay1 = 0, ax2 = 0, ay2 = 0;

	for (int r = 0; r < bossRows; r++) {
		for (int c = 0; c < bossCols; c++) {
			if (maze1[r][c] == 4) {
				ax1 = c * cellSize + 20;
				ax2 = ax1 + 75;
				ay1 = r * cellSize + 40;
				ay2 = ay1 + 35;
			}
		}
	}

	enemyBoss(ax1, ay1, ax2, ay2);

	int speed = 5;
	int direction = rand() % 2;

	ULONGLONG startTime = GetTickCount64();
	ULONGLONG lastEnemyFireTime = startTime;

	//------------------------------------------------ Main loop of the boss fight ----------------------------------------------

	while (playerHealth > 0 && bossHealth > 0) {

		if (GetAsyncKeyState('P') & 0x8000) {
			bool goToMenu = false;
			ULONGLONG pausedTime = pauseGame(65, goToMenu);

			if (goToMenu) {
				endScreenChoice = 1;		// 1 = back to menu
				return;						// leave the boss level
			}

			startTime += pausedTime;
			lastEnemyFireTime += pausedTime;
			if (lastHitTime != 0)
				lastHitTime += pausedTime;
		}

		eraseBullets();

		movePlayer1(x1, x2, y1, y2, speed);
		moveEnemy1(ax1, ax2, ay1, ay2, direction);

		int playerLeft = x1 - (x2 - x1) / 3.0, playerRight = x2 + (x2 - x1) / 3.0, playerTop = y1 - (y2 - y1) * 2.3, playerBottom = y2;
		int bossLeft = ax1 - (ax2 - ax1) / 6.0, bossRight = ax2 + (ax2 - ax1) / 6.0, bossTop = ay1 - (ay2 - ay1) * 2.3, bossBottom = ay2;

		if ((GetAsyncKeyState(VK_SPACE) & 0x8000) && !playerBulletActive)
			firePlayerBullet(x1, x2, y1, y2);

		movePlayerBullet(bossLeft, bossTop, bossRight, bossBottom);

		if (anyEnemyBulletActive())
			lastEnemyFireTime = GetTickCount64();
		else if (GetTickCount64() - lastEnemyFireTime > volleyDelay) {
			fireEnemyBullets(ax1, ay1, ay2);
			lastEnemyFireTime = GetTickCount64();
		}

		moveEnemyBullets(playerLeft, playerTop, playerRight, playerBottom);

		if (boxesOverlap(playerLeft, playerTop, playerRight, playerBottom, bossLeft, bossTop, bossRight, bossBottom))
			damagePlayer();

		enemyBoss(ax1, ay1, ax2, ay2);
		player1(x1, x2, y1, y2);
		drawBullets();

		Sleep(1);
	}

	//------------------------------------------------ End of the fight ---------------------------------------------------------

	ULONGLONG finishTime = (GetTickCount64() - startTime) / 1000; // seconds

	Sleep(600);       // short pause so the last hit can be seen

	if (bossHealth <= 0)
		endScreenChoice = finalWinScreen(finishTime, record);
	else
		endScreenChoice = loseScreen();
}



//====================================================================================================================================================================
//====================================================================================================================================================================





//===================================================================================================================================================================



//																May the compiler have mercy on our Souls!


//===================================================================================================================================================================