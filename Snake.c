#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <windows.h>

int i, j;
int width = 20, height = 20;
int gameover, score;
int x, y, xMakanan, yMakanan, flag;
char penguasa = '^';

// tail
int tailX[100], tailY[100];
int nTail = 0;

void makanan() {
	x = width / 2;
	y = height / 2;

	xMakanan = rand() % (width - 2) + 1;  // supaya tidak di dinding
	yMakanan = rand() % (height - 2) + 1;

	score = 0;
}

void map() {
	system("cls");

	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j++) {
			if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
				printf("#");
			} else {
				int printed = 0;

				// cek apakah ada tail di posisi ini
				for (int k = 0; k < nTail; k++) {
					if (i == tailX[k] && j == tailY[k]) {
						printf("*");
						printed = 1;
						break;
					}
				}

				if (!printed) {
					if (i == x && j == y)
						printf("%c", penguasa);
					else if (i == xMakanan && j == yMakanan)
						printf("0");
					else
						printf(" ");
				}
			}
		}
		printf("\n");
	}

	printf("Score: %d\n", score);
	printf("Press X to quit the game\n");
}

void input() {
	if (_kbhit()) {
		switch (_getch()) {
		case 'a':
			flag = 1; penguasa = '<'; break;
		case 's':
			flag = 2; penguasa = 'v'; break;
		case 'd':
			flag = 3; penguasa = '>'; break;
		case 'w':
			flag = 4; penguasa = '^'; break;
		case 'x':
			gameover = 1; break;
		}
	}
}

void logic() {
	// gerakan tail
	int prevX = tailX[0];
	int prevY = tailY[0];
	int prev2X, prev2Y;
	tailX[0] = x;
	tailY[0] = y;

	for (int i = 1; i < nTail; i++) {
		prev2X = tailX[i];
		prev2Y = tailY[i];
		tailX[i] = prevX;
		tailY[i] = prevY;
		prevX = prev2X;
		prevY = prev2Y;
	}

	// gerakan kepala
	switch (flag) {
	case 1: y--; break;
	case 2: x++; break;
	case 3: y++; break;
	case 4: x--; break;
	default: break;
	}

	// game over jika nabrak dinding
	if (x <= 0 || x >= height - 1 || y <= 0 || y >= width - 1) {
		gameover = 1;
	}

	// game over jika nabrak buntut sendiri
	for (int i = 0; i < nTail; i++) {
		if (x == tailX[i] && y == tailY[i]) {
			gameover = 1;
		}
	}

	// makan makanan
	if (x == xMakanan && y == yMakanan) {
		score += 10;
		xMakanan = rand() % (width - 2) + 1;
		yMakanan = rand() % (height - 2) + 1;
		nTail++;
	}
}

int main() {
	makanan();

	while (!gameover) {
		map();
		input();
		logic();
		Sleep(10); // delay per frame
	}

	system("cls");
	printf("Game Over! Your score: %d\n", score);
	return 0;
}
