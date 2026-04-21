#include <graphics.h> //window BGI (graphic library) to draw shape, text, handle simple mouse helper 
//initgraph, closegraph, cleardevice, bar, setcolor, setfillstyle, fillellipse, outtextxy, delay, getmaxx, getmaxy
#include <conio.h> //it: Simple keyboard input without pressing Enter. getch() (read one key), kbhit() (is a key waiting in the buffer?)
#include <stdlib.h> //Random numbers and general utilities. rand()
#include <time.h> //time/date library use srand(time()) to get the number of swap randomly
#include <stdio.h> //Standard Input/Output formatting (printf, sprintf, file reading/writing).
#include <windows.h> //Access to Windows system functions use GetAsyncKeyState() to check mouse clicks in real-time.

struct Cup { //custom data type
    int x, y; //coordination of cup centre
    bool hasBall; /// true if this cup hides the ball, false otherwise
};

Cup cups[5]; // an array to hold up to 5 cups

void flushKeyboard() {
    while (kbhit()) getch();       // check if a key is in the buffer, if yes, read it
}
void waitForKey() {
    flushKeyboard();               // clears any old key presses left in the buffer.
    while (!kbhit()) delay(10);    // !kbhit() means “no key is waiting in the buffer.” This loop keeps checking every 10 ms (delay(10)) until the player presses a key.
    getch();                       // read the key from the buffer
}
void waitMouseRelease() {
    // make sure left button is fully released before we continue
    while (GetAsyncKeyState(VK_LBUTTON)) delay(10); //GetAsyncKeyState() is a Windows API function that checks the real-time state of a key or mouse button.
    //While the left mouse button is still pressed down, keep looping
}

// Draw a single cup (closed or lifted to reveal ball)
void drawSingleCup(int x, int y, bool reveal, bool hasBall, int labelIndex) {
    // Shadow (no white border)
    setcolor(DARKGRAY);
    setfillstyle(SOLID_FILL, DARKGRAY);
    fillellipse(x + 5, y + 70, 35, 8);

    if (reveal && hasBall) {
        // Lifted cup body + bottom
        setfillstyle(SOLID_FILL, LIGHTGRAY); //set fill colour
        bar(x - 28, y - 70, x + 28, y - 10);  //vertical bar, body of cup
        fillellipse(x, y - 10, 28, 8); //draw oval for the cup's base edge when lifted
        // Rim
        setcolor(BLACK);
        fillellipse(x, y - 70, 28, 10);
        // Ball
        setcolor(BLACK);
        setfillstyle(SOLID_FILL, RED);
        fillellipse(x, y + 60, 18, 18);
        setfillstyle(SOLID_FILL, WHITE);
        fillellipse(x - 5, y + 55, 4, 4);
    } else {
        // Closed cup
        setcolor(LIGHTGRAY);
        setfillstyle(SOLID_FILL, LIGHTGRAY);
        bar(x - 28, y - 10, x + 28, y + 60);
        // Bottom shading ellipse
        fillellipse(x, y + 60, 28, 8);
        // Top rim
        setcolor(BLACK);
        fillellipse(x, y - 10, 28, 10);
    }
}

// Draw all cups
void drawCups(Cup cups[], int count, bool revealBall) {
    for (int i = 0; i < count; i++) {
        drawSingleCup(cups[i].x, cups[i].y, revealBall, cups[i].hasBall, i);
    }
}

// Animate swap between two cups
void animateSwap(Cup &a, Cup &b, int cupCount) {
    int steps = 20;
    int dx = (b.x - a.x) / steps;

    for (int i = 0; i <= steps; i++) {
        // repaint only game band to reduce flicker
        setfillstyle(SOLID_FILL, BLACK);
        bar(0, 100, getmaxx(), 350);

        for (int j = 0; j < cupCount; j++) {
            int x = cups[j].x;
            if (&cups[j] == &a) x += dx * i;
            if (&cups[j] == &b) x -= dx * i;
            drawSingleCup(x, cups[j].y, false, cups[j].hasBall, j);
        }
        delay(30);
    }

    // logical swap of ball
    bool temp = a.hasBall;
    a.hasBall = b.hasBall;
    b.hasBall = temp;
}

// Shuffle a number of times (guaranteed visible swaps)
void shuffleCups(Cup cups[], int cupCount, int shuffleCount) {
    int performed = 0;
    int lastA = -1, lastB = -1;

    while (performed < shuffleCount) {
        int a = rand() % cupCount;
        int b = rand() % cupCount;

        // ensure two distinct cups
        while (b == a) b = rand() % cupCount;

        // avoid immediate back-and-forth ping-pong on 3+ cups
        if (cupCount > 2 && ((a == lastB && b == lastA) || (a == lastA && b == lastB))) {
            continue; // pick a new pair
        }

        animateSwap(cups[a], cups[b], cupCount); // always animates exactly once
        lastA = a; lastB = b;
        performed++;
    }
}

// Draw HUD with Level, Hearts for lives, and Score
void drawHUD(int level, int lives, int score) {
    setcolor(WHITE);
    char buf[64];
    sprintf(buf, "Level: %d", level);
    outtextxy(20, 20, buf);

    // Hearts (3 positions). Red = life, Gray = lost
    int heartX = 20, heartY = 60;
    for (int i = 0; i < 3; i++) {
        if (i < lives) {
            setcolor(RED);
            setfillstyle(SOLID_FILL, RED);
        } else {
            setcolor(DARKGRAY);
            setfillstyle(SOLID_FILL, DARKGRAY);
        }
        // two lobes
        fillellipse(heartX + i * 40 + 7,  heartY, 7, 7);
        fillellipse(heartX + i * 40 + 17, heartY, 7, 7);
        // bottom triangle
        int poly[8] = {
            heartX + i * 40,      heartY,
            heartX + i * 40 + 24, heartY,
            heartX + i * 40 + 12, heartY + 18,
            heartX + i * 40,      heartY
        };
        fillpoly(4, poly);
    }

    setcolor(WHITE);
    sprintf(buf, "Score: %d", score);
    outtextxy(20, 80, buf);
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    srand(time(0));

    // --- Welcome & Name Input ---
    char playerName[50] = "";
    int index = 0;
    char key;

    cleardevice();
    setcolor(WHITE);
    settextstyle(GOTHIC_FONT, HORIZ_DIR, 2);
    outtextxy(100, 180, "Hi, welcome to the Shell Game!");
    outtextxy(100, 220, "Please enter your name:");
    outtextxy(100, 260, ">> ");

    while (true) {
        key = getch();
        if (key == 13) break;                // Enter
        if (key == 8 && index > 0) {         // Backspace
            index--;
            playerName[index] = '\0';
        } else if (index < 49 && key >= 32 && key <= 126) { // Visible ASCII
            playerName[index++] = key;
            playerName[index] = '\0';
        }
        // redraw the input line
        setfillstyle(SOLID_FILL, BLACK);
        bar(140, 260, 540, 285);
        setcolor(WHITE);
        outtextxy(140, 260, playerName);
    }
    flushKeyboard();  // clean start

    // --- Game State ---
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    int level = 1;
    const int maxLevel = 8;
    int score = 0;

    while (level <= maxLevel) {
        // Per-level lives reset to 3
        int lives = 3;

        // Configure level difficulty
        int cupCount = 3, shuffleCount = 6; // defaults
        switch (level) {
            case 1: cupCount = 2; shuffleCount = 2; break;
            case 2: cupCount = 2; shuffleCount = 4; break;
            case 3: cupCount = 3; shuffleCount = 6; break;
            case 4: cupCount = 3; shuffleCount = 8; break;
            case 5: cupCount = 4; shuffleCount = 10; break;
            case 6: cupCount = 4; shuffleCount = 12; break;
            case 7: cupCount = 5; shuffleCount = 14; break;
            case 8: cupCount = 5; shuffleCount = 16; break;
        }

        // Prepare cups layout
        int startX = 150;
        int spacing = 120;
        for (int i = 0; i < cupCount; i++) {
            cups[i] = { startX + i * spacing, 200, false };
        }

        // Place ball and preview
        int ballIndex = rand() % cupCount;
        cups[ballIndex].hasBall = true;

        cleardevice();
        setcolor(WHITE);
        outtextxy(100, 20, "Watch closely...");
        drawCups(cups, cupCount, true);
        delay(1500);

        // Hide area and draw closed cups + HUD
        setfillstyle(SOLID_FILL, BLACK);
        bar(0, 100, getmaxx(), 350);
        drawCups(cups, cupCount, false);
        drawHUD(level, lives, score);

        // Initial shuffle
        shuffleCups(cups, cupCount, shuffleCount);

        bool passed = false;

        while (lives > 0 && !passed) {
            setcolor(WHITE);
            outtextxy(20, 120, "Click the cup where the ball is hidden!");

            // Wait for a valid click on a cup
            bool guessed = false;
            bool correct = false;

            while (!guessed) {
                if (GetAsyncKeyState(VK_LBUTTON)) {
                    int clickX = mousex();
                    int clickY = mousey();
                    for (int i = 0; i < cupCount; i++) {
                        int dx = clickX - cups[i].x;
                        int dy = clickY - cups[i].y;
                        if (dx * dx + dy * dy <= 65 * 65) {
                            guessed = true;
                            correct = cups[i].hasBall;
                            break;
                        }
                    }
                    delay(200);              // de-bounce click
                    waitMouseRelease();      // ensure button fully released
                }
            }

            // Reveal result
            cleardevice();
            drawCups(cups, cupCount, true);
            drawHUD(level, lives, score);
            setcolor(WHITE);

            if (correct) {
                // Pass level: +100 * level
                score += level * 100;
                outtextxy(150, 320, "Correct!");
                char s[64];
                sprintf(s, "+%d points! Press any key to continue.", level * 100);
                outtextxy(150, 350, s);
                waitForKey();      // <<< replaced getch()
                passed = true;     // next level
            } else {
                // Lose a life: -10 points
                lives--;
                score -= 10;
                if (lives <= 0) {
                    outtextxy(150, 320, "Wrong!");
                    outtextxy(150, 350, "You lost all 3 lives. Game Over.");
                    char s2[80];
                    sprintf(s2, "Final Score: %d    Player: %s", score, playerName);
                    outtextxy(150, 380, s2);
                    waitForKey();  // <<< replaced getch()
                    closegraph();
                    return 0;
                } else { // Retry same level: reshuffle again
                    char s[80];
                    sprintf(s, "Wrong! -10 points. Lives left: %d", lives);
                    outtextxy(150, 320, s);
                    outtextxy(150, 350, "Press any key to try again.");
                    waitForKey();  // <<< replaced getch()

                    // Hide band and redraw closed cups + HUD
                    setfillstyle(SOLID_FILL, BLACK);
                    bar(0, 100, getmaxx(), 350);
                    drawCups(cups, cupCount, false);
                    drawHUD(level, lives, score);

                    // Re-shuffle before next attempt
                    shuffleCups(cups, cupCount, shuffleCount);
                }
            }
        }

        if (passed) level++; // advance only if passed
    }

    // Completed all levels
    cleardevice();
    setcolor(WHITE);
    char finalMsg[160];
    sprintf(finalMsg, "Congratulations, %s! You completed the Shell Game!", playerName);
    outtextxy(60, 280, finalMsg);
    char scoreMsg[80];
    sprintf(scoreMsg, "Final Score: %d", score);
    outtextxy(60, 320, scoreMsg);
    outtextxy(60, 360, "Press any key to exit.");
    waitForKey();   // <<< replaced getch()

    closegraph();
    return 0;
}

