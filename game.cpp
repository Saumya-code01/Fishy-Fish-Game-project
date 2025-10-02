#include <graphics.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <iostream>
#include <stdio.h>

using namespace std;

const int WIDTH = 640;
const int HEIGHT = 480;
const int SPEED = 2;
const int JELLYFISH_COUNT = 5;
// Structure to define a point (used for fish, food, and jellyfish positions)
struct Point {
    int x, y;
    int dirY;
};
Point fish = {200, 240};// initial fish position
Point food = {440, 240};//initial food position
Point jellyfish[JELLYFISH_COUNT];// Array of jellyfish
int dirX = SPEED, dirY = 0;
int score = 0;
bool gameOver = false;
// generating food at random location.
void generateFood() {
    food.x = rand() % (WIDTH - 50) + 25;
    food.y = rand() % (HEIGHT - 50) + 25;
}
// generating jellyfish at random location
void generateJellyfish() {
    for (int i = 0; i < JELLYFISH_COUNT; i++) {
        jellyfish[i].x = rand() % (WIDTH - 50) + 25;
        jellyfish[i].y = rand() % (HEIGHT - 50) + 25;
        jellyfish[i].dirY = (rand() % 2 == 0) ? 1 : -1;
    }
}
// For moving jellyfish in verticle directions
void moveJellyfish() {
    for (int i = 0; i < JELLYFISH_COUNT; i++) {
        jellyfish[i].y += jellyfish[i].dirY;
        if (jellyfish[i].y < 20 || jellyfish[i].y > HEIGHT - 20) {
            jellyfish[i].dirY *= -1;
        }
    }
}
// Drawing the main fish
void drawFish(int x, int y) {
    setcolor(BLUE);
    ellipse(x, y, 0, 360, 40, 20);
    setfillstyle(SOLID_FILL, LIGHTBLUE);
    floodfill(x + 1, y, BLUE);
    line(x - 40, y, x - 60, y - 10);
    line(x - 40, y, x - 60, y + 10);
    line(x - 60, y - 10, x - 60, y + 10);
    setfillstyle(SOLID_FILL, YELLOW);
    floodfill(x - 50, y, BLUE);
    setcolor(WHITE);
    circle(x + 25, y - 5, 4);
    setfillstyle(SOLID_FILL, WHITE);
    floodfill(x + 26, y - 4, WHITE);
    setcolor(RED);
    arc(x + 30, y, 200, 340, 7);
}
// Drawing food.
void drawFood() {
    setfillstyle(SOLID_FILL, RED);
    fillellipse(food.x, food.y, 5, 5);
}
// Drawing jellyfish.
void drawJellyfish() {
    setcolor(MAGENTA);
    for (int i = 0; i < JELLYFISH_COUNT; i++) {
        fillellipse(jellyfish[i].x, jellyfish[i].y, 10, 15);
        line(jellyfish[i].x - 5, jellyfish[i].y + 10, jellyfish[i].x - 5, jellyfish[i].y + 20);
        line(jellyfish[i].x, jellyfish[i].y + 10, jellyfish[i].x, jellyfish[i].y + 20);
        line(jellyfish[i].x + 5, jellyfish[i].y + 10, jellyfish[i].x + 5, jellyfish[i].y + 20);
    }
}
// function to display the scores.
void displayScore() {
    setcolor(WHITE);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    char scoreText[20];
    sprintf(scoreText, "Score: %d", score);
    outtextxy(10, 10, scoreText);
}
// Function for beckground setting.
void drawBackground() {
    setfillstyle(SOLID_FILL, LIGHTCYAN);
    bar(0, 0, getmaxx(), getmaxy());
}
//Function to move fish or stop from tackling the jellyfish.
void moveFish() {
    fish.x += dirX;
    fish.y += dirY;
    if (fish.x < 20 || fish.x > WIDTH - 20 || fish.y < 20 || fish.y > HEIGHT - 20) {
        gameOver = true;
    }
    if (abs(fish.x + 30 - food.x) < 10 && abs(fish.y - food.y) < 10) {
        score += 5;
        generateFood();
    }
    for (int i = 0; i < JELLYFISH_COUNT; i++) {
        if (abs(fish.x - jellyfish[i].x) < 20 && abs(fish.y - jellyfish[i].y) < 20) {
            gameOver = true;
        }
    }
}
//Function to take input from keyboard in directions up,down,left,right.
void processInput() {
    if (kbhit()) {
        char key = getch();
        if (key == 27) gameOver = true;
        else if (key == 75) { dirX = -SPEED; dirY = 0; }
        else if (key == 77) { dirX = SPEED; dirY = 0; }
        else if (key == 72) { dirX = 0; dirY = -SPEED; }
        else if (key == 80) { dirX = 0; dirY = SPEED; }
    }
}
//Function for Starting screen
void showStartScreen() {
    setbkcolor(BLACK);
    cleardevice();
    setcolor(WHITE);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 4);
    outtextxy(WIDTH / 2 - 120, HEIGHT / 6, "FISHY FISH");
    drawFish(WIDTH / 3, HEIGHT / 2);
    drawFood();
    setcolor(LIGHTCYAN);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    outtextxy(WIDTH / 2 - 100, HEIGHT - 100, "Press ENTER to Start");
    while (true) {
        if (kbhit()) {
            char key = getch();
            if (key == 13) break;
        }
    }
}
//Function for GAME over screen
void showGameOverScreen() {
    setactivepage(0);
    setvisualpage(0);
    cleardevice();
    setbkcolor(DARKGRAY);
    setcolor(RED);
    
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 5);
    outtextxy(WIDTH / 3 - 100, HEIGHT / 4, "GAME OVER");

    char scoreText[30];
    sprintf(scoreText, "Final Score: %d", score);
    setcolor(YELLOW);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 3);
    outtextxy(WIDTH / 2 - 80, HEIGHT / 4 + 70, scoreText);

    setcolor(LIGHTCYAN);
    outtextxy(WIDTH / 2 - 120, HEIGHT / 4 + 120, "Press any key to Exit");

    getch();
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    showStartScreen();
    srand(time(0));
    generateFood();
    generateJellyfish();
   int page = 0; // Add this before the loop

    while (!gameOver) {
    setactivepage(page);   // Set the active drawing page
    setvisualpage(1 - page); // Display the previous frame
    cleardevice();         // Clear only the active page

    drawBackground();
    drawFood();
    drawJellyfish();
    drawFish(fish.x, fish.y);
    displayScore();

    processInput();
    moveFish();
    moveJellyfish();

    delay(20);
    page = 1 - page; // Toggle between pages
}

    showGameOverScreen();
    closegraph();
    return 0;
}
