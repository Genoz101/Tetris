#include <raylib.h>
#include <iostream>
#include <fstream>

using namespace std;

enum Block {BarBlock, BoxBlock, TBlock, LBlock, JBlock, ZBlock, SBlock};
enum Orientation {Up, Right, Down, Left};

const int BOARD_WIDTH = 300;
const int BOARD_HEIGHT = 600;
const int ROWS = 20;
const int COLS = 10;
const int CELL_WIDTH = BOARD_WIDTH / COLS;
const int CELL_HEIGHT = BOARD_HEIGHT / ROWS;

const int INFO_AREA_WIDTH = 250;

const Color WINDOW_BG_COLOR = WHITE;
const Color GRID_LINE_COLOR = LIGHTGRAY;
const Color LOCKED_CELL_COLOR = DARKGRAY;
const Color BLOCK_COLOR[] = {GRAY,RED,ORANGE,PURPLE,BLUE,YELLOW,GREEN};

struct ActiveBlock {
    Block block;
    Orientation orientation;
    int x;
    int y;
    int color;
};

int cellInfo[ROWS][COLS];
int Score = 0;
int HighScore = 0;
int LinesCleared = 0;
int Level = 1;

void init();
void initCells();
void initCell(ActiveBlock &activeBlock);

void spawnBlock(ActiveBlock &activeBlock, ActiveBlock &nextBlock);
void spawnNextBlock(ActiveBlock &nextBlock);
int findMiddle(Block block, Orientation Orientation);

Block chooseRandomBlock();
Orientation chooseRandomOrientation();

void drawGrid();

void playGame(ActiveBlock &activeBlock, ActiveBlock &nextBlock);
void drawActiveBlock(ActiveBlock activeBlock);
bool canBlockGoLeft(ActiveBlock activeBlock);
bool canBlockGoRight(ActiveBlock activeBlock);
void drawLockedCells();
void lockActiveBlock(ActiveBlock activeBlock);
bool canBlockGoDown(ActiveBlock activeBlock);
bool canBlockRotate(ActiveBlock activeBlock);
void rotateBlock(ActiveBlock &activeBlock);
bool clearFullCol();
void restart(ActiveBlock &activeBlock, ActiveBlock &nextBlock, float &gameSpeed);
void score();
void drawScore();
void levels(float &gameSpeed);
void initHighScore();
void highScore(bool &newHighScore);
bool isGameOver(ActiveBlock activeBlock);
void drawGameOverScreen();
void drawGuides();
bool isPause(bool &pause);
void drawPauseScreen();
void drawNextBlockOutline();
void findNextBlockMiddle(ActiveBlock &nextBlock);
 
void drawBarBlock(ActiveBlock activeBlock);
void drawBoxBlock(ActiveBlock activeBlock);
void drawTBlock(ActiveBlock activeBlock);
void drawLBlock(ActiveBlock activeBlock);
void drawJBlock(ActiveBlock activeBlock);
void drawZBlock(ActiveBlock activeBlock);
void drawSBlock(ActiveBlock activeBlock); 

//Bar Block
bool canBarGoDown(ActiveBlock activeBlock);
bool canBarGoLeft(ActiveBlock activeBlock);
bool canBarGoRight(ActiveBlock activeBlock);
bool canBarRotate(ActiveBlock activeBlock);
void lockBarBlock(ActiveBlock activeBlock);

//BoxBlock
bool canBoxGoDown(ActiveBlock activeBlock);
bool canBoxGoLeft(ActiveBlock activeBlock);
bool canBoxGoRight(ActiveBlock activeBlock);
bool canBoxRotate(ActiveBlock activeBlock);
void lockBoxBlock(ActiveBlock activeBlock);

//TBlock 
bool canTGoDown(ActiveBlock activeBlock);
bool canTGoLeft(ActiveBlock activeBlock);
bool canTGoRight(ActiveBlock activeBlock);
bool canTRotate(ActiveBlock activeBlock);
void lockTBlock(ActiveBlock activeBlock);

//LBlock
bool canLGoDown(ActiveBlock activeBlock);
bool canLGoLeft(ActiveBlock activeBlock);
bool canLGoRight(ActiveBlock activeBlock);
bool canLRotate(ActiveBlock activeBlock);
void lockLBlock(ActiveBlock activeBlock);

//JBlock
bool canJGoDown(ActiveBlock activeBlock);
bool canJGoLeft(ActiveBlock activeBlock);
bool canJGoRight(ActiveBlock activeBlock);
bool canJRotate(ActiveBlock activeBlock);
void lockJBlock(ActiveBlock activeBlock);

//ZBlock
bool canZGoDown(ActiveBlock activeBlock);
bool canZGoLeft(ActiveBlock activeBlock);
bool canZGoRight(ActiveBlock activeBlock);
bool canZRotate(ActiveBlock activeBlock);
void lockZBlock(ActiveBlock activeBlock);

//SBlock
bool canSGoDown(ActiveBlock activeBlock);
bool canSGoLeft(ActiveBlock activeBlock);
bool canSGoRight(ActiveBlock activeBlock);
bool canSRotate(ActiveBlock activeBlock);
void lockSBlock(ActiveBlock activeBlock);

int main(){
    init();
    initCells();
    initHighScore();
    ActiveBlock activeBlock;
    ActiveBlock nextBlock;
    spawnNextBlock(nextBlock);
    spawnBlock(activeBlock, nextBlock);
    while(!WindowShouldClose()){
        BeginDrawing();
            ClearBackground(WINDOW_BG_COLOR);
            playGame(activeBlock, nextBlock);
            drawGrid();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

//Game play
void init(){
    InitWindow(BOARD_WIDTH + INFO_AREA_WIDTH, BOARD_HEIGHT, "TETRIS");
}

void initCells(){
    for(int row = 0; row < ROWS; row ++){
        for(int col = 0; col < COLS; col ++){
            cellInfo[row][col] = 0;
        }
    }
}

void findNextBlockMiddle(ActiveBlock &nextBlock){
    int boxX = (GetScreenWidth() - (INFO_AREA_WIDTH / 2) - 90) / CELL_WIDTH;
    int boxY = (GetScreenHeight() / 2 - 60) / CELL_HEIGHT;
    
    switch(nextBlock.block){
        case BarBlock:
            switch(nextBlock.orientation){
                case Up:
                case Down:
                    nextBlock.x = boxX + 3;  
                    nextBlock.y = boxY + 1;  
                    break;
                case Right:
                case Left:
                    nextBlock.x = boxX + 1;  
                    nextBlock.y = boxY + 3;
                    break;
            }
            break;
            default: 
                nextBlock.x = boxX + 2;
                nextBlock.y = boxY + 2;
    }
}

void spawnNextBlock(ActiveBlock &nextBlock){
    nextBlock.block = chooseRandomBlock();
    nextBlock.orientation = chooseRandomOrientation();
    nextBlock.color = nextBlock.block;
    findNextBlockMiddle(nextBlock);
}

void spawnBlock(ActiveBlock &activeBlock, ActiveBlock &nextBlock){
    activeBlock.block =  nextBlock.block;
    activeBlock.orientation = nextBlock.orientation;
    activeBlock.x = findMiddle(activeBlock.block, activeBlock.orientation);
    activeBlock.y = 0;
    activeBlock.color = nextBlock.color;
    spawnNextBlock(nextBlock);
}

int findMiddle(Block block, Orientation orientation){
    switch (block){
        case BarBlock:
            if(orientation == Up || orientation == Down){
                return COLS/2;
            }
            else{
                return (COLS/2) - 2;
            }
            break;
        default: 
            return (COLS/2) - 1;     
    }
}

Block chooseRandomBlock(){
    return Block(GetRandomValue(BarBlock,SBlock));
}

Orientation chooseRandomOrientation(){
    return Orientation(GetRandomValue(Up,Left));
}

void drawGrid(){
    int verticalLineStart = 0;
    int horizontalLineStart = 0;

    for(int row = 0; row <= ROWS; row ++){
        DrawLine(horizontalLineStart, row * CELL_HEIGHT, BOARD_WIDTH, row * CELL_HEIGHT, GRID_LINE_COLOR);
    }

    for(int col = 0; col <= COLS; col ++){
        DrawLine(col * CELL_WIDTH, verticalLineStart, col * CELL_WIDTH, BOARD_HEIGHT, GRID_LINE_COLOR);
    }
}

void playGame(ActiveBlock &activeBlock, ActiveBlock &nextBlock){
    static bool newHighScore;
    static float gameSpeed = 0.5;
    static float fallDelay = 0;
    static bool pause = false;
    float fallSpeed = 0.02;
    static float fallTimer = 0;
    
    drawActiveBlock(activeBlock);
    drawActiveBlock(nextBlock);
    drawLockedCells();
    score();
    drawScore();
    drawGuides();
    drawNextBlockOutline();
    restart(activeBlock, nextBlock, gameSpeed);
    levels(gameSpeed);
    fallDelay += GetFrameTime();

    if(!isGameOver(nextBlock) && !isPause(pause)){
        newHighScore = false;
        if(fallDelay > gameSpeed){
            if(canBlockGoDown(activeBlock)){
                activeBlock.y++;
                fallDelay = 0;
            }
            else {
                lockActiveBlock(activeBlock);
                if(!isGameOver(nextBlock)) spawnBlock(activeBlock, nextBlock);
            }
        }

        if(IsKeyPressed(KEY_LEFT)){
            if(canBlockGoLeft(activeBlock))
                activeBlock.x--;
        }

        if(IsKeyPressed(KEY_RIGHT)){
            if(canBlockGoRight(activeBlock))
                activeBlock.x++;
        }

        if(IsKeyPressed(KEY_UP)){
            if(canBlockRotate(activeBlock)){
                rotateBlock(activeBlock);
            }
        }

        if(IsKeyDown(KEY_DOWN)){
            fallTimer += GetFrameTime();
            if(fallTimer > fallSpeed){
            if(canBlockGoDown(activeBlock)){
                activeBlock.y++;
                fallTimer = 0;
            }
            else{
                lockActiveBlock(activeBlock);
                if(!isGameOver(nextBlock)) spawnBlock(activeBlock, nextBlock);
            }
            }
        }

        if(IsKeyPressed(KEY_SPACE)){
            while(canBlockGoDown(activeBlock)){
                activeBlock.y++;
            }
            lockActiveBlock(activeBlock);
            if(!isGameOver(nextBlock)) spawnBlock(activeBlock, nextBlock);
        }
    }
    if(isGameOver(nextBlock)){
        highScore(newHighScore);
        drawGameOverScreen();
        if(newHighScore){
            DrawText(TextFormat("New HighScore\n      %i", HighScore), GetScreenWidth() / 2 - 140, GetScreenHeight() / 2 - 100, 40, GOLD);
        }
    }
    if(!isGameOver(nextBlock) && pause){
        drawPauseScreen();
    }
}

void drawLockedCells(){
    for(int row = 0; row < ROWS; row++){
        for( int col = 0; col < COLS; col++){
            if(cellInfo[row][col] > 0){
                int colorID = cellInfo[row][col] - 1;
                DrawRectangle(col * CELL_WIDTH, row * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[colorID]);
            }
        }
    }
}

bool clearFullCol(){
    bool isFull;
    for(int row = ROWS - 1; row > 0; row--){
        isFull = true;
        for(int col = 0; col < COLS; col++){
            if(cellInfo[row][col] == 0) isFull = false;
        }
        if(isFull){
            for(int col = 0; col < COLS; col++){
                cellInfo[row][col] = 0;
            }
            for(int y = row; y > 0; y--){
                for(int x = 0; x < COLS; x++){
                    cellInfo[y][x] = cellInfo[y - 1][x];
                }
            }
            return true;
        }
    }
    return false;
}

void score(){
    if(clearFullCol()){
        Score += 10;
        LinesCleared += 1;
    }
}

void initHighScore(){
    fstream file;
    file.open("HighScore.txt", ios::app);
    if(file){
        cout<<"succesfully opend file"<<endl;
        file.close();
    }
    else{
        cout<<"eror opening file"<<endl;
    }
    file.open("HighScore.txt", ios::in);
    if(file){
        file >> HighScore;
    }
}

void highScore(bool &newHighScore){
    if(Score > HighScore){
        HighScore = Score;
        ofstream out;
        out.open("HighScore.txt");
        if(out){
            out << HighScore;
            out.close();
            cout<<"Oppend file"<<endl;
        }
        else{
            cout<<"failed to open file"<<endl;
        }
        newHighScore = true;
    }
}

void restart(ActiveBlock &activeBlock, ActiveBlock &nextBlock, float &gameSpeed){
    if(IsKeyPressed(KEY_R)){
        initCells();
        spawnBlock(activeBlock, nextBlock);
        LinesCleared = 0;
        Score = 0;
        Level = 1;
        gameSpeed = 0.5;
    }
}

bool isPause(bool &pause){
    if(IsKeyPressed(KEY_P)){
        pause = !pause;
    }
    return pause;
}

void rotateBlock(ActiveBlock &activeBlock){
    switch(activeBlock.block){
        case BarBlock:
            switch(activeBlock.orientation){
                case Up:
                case Down:
                    activeBlock.x--;
                    activeBlock.y++;
                    activeBlock.orientation = Right;
                    break;
                case Right:
                case Left:
                    activeBlock.x++;
                    activeBlock.y--;
                    activeBlock.orientation = Up;
                    break;
            }
            break;
        default:
            switch(activeBlock.orientation){
                case Up:
                    activeBlock.x++;
                    activeBlock.y++;
                    activeBlock.orientation = Right;
                    break;
                case Down:
                    activeBlock.x++;
                    activeBlock.y++;
                    activeBlock.orientation = Left;
                    break;
                case Right:
                    activeBlock.x--;
                    activeBlock.y--;
                    activeBlock.orientation = Down;
                    break;
                case Left:
                    activeBlock.x--;
                    activeBlock.y--;
                    activeBlock.orientation = Up;
                    break;
            }
            break;
    }
}

bool isGameOver(ActiveBlock nextBlock){
    ActiveBlock testBlock;
    testBlock.y = 0;
    testBlock.block = nextBlock.block;
    testBlock.orientation = nextBlock.orientation;
    testBlock.x = findMiddle(testBlock.block, testBlock.orientation);

    switch(testBlock.block){
        case BarBlock:
            if(testBlock.orientation == Up || testBlock.orientation == Down){
                for(int y = 0; y < 4; y++){
                    if(cellInfo[testBlock.y + y][testBlock.x] > 0) return true;
                }
            } else {

                for(int x = 0; x < 4; x++){
                    if(cellInfo[testBlock.y][testBlock.x + x] > 0) return true;
                }
            }
            break;
            
        case BoxBlock:
            for(int y = 0; y < 2; y++){
                for(int x = 0; x < 2; x++){
                    if(cellInfo[testBlock.y + y][testBlock.x + x] > 0) return true;
                }
            }
            break;
            
        case TBlock:
            if(testBlock.orientation == Down){
                if(cellInfo[testBlock.y + 1][testBlock.x] > 0) return true;
                for(int col = 0; col < 3; col++){
                    if(cellInfo[testBlock.y][testBlock.x + col] > 0) return true;
                }
            }
            if(testBlock.orientation == Up){
                for(int col = 0; col < 3; col++){
                    if(cellInfo[testBlock.y + 1][testBlock.x + col] > 0) return true;
                }
            }
            if(testBlock.orientation == Right){
                if(cellInfo[testBlock.y + 1][testBlock.x + 1] > 0) return true;
                for(int row = 0; row < 3; row++){
                    if(cellInfo[testBlock.y + row][testBlock.x] > 0) return true;
                }
            }
            if(testBlock.orientation == Left){
                if(cellInfo[testBlock.y + 1][testBlock.x] > 0) return true;
                for(int row = 0; row < 3; row++){
                    if(cellInfo[testBlock.y + row][testBlock.x + 1] > 0) return true;
                }
            }
            break;
            
        case LBlock:
            if(testBlock.orientation == Up){
                for(int y = 0; y < 3; y++){
                    if(cellInfo[testBlock.y + y][testBlock.x] > 0) return true;
                }
                if(cellInfo[testBlock.y + 2][testBlock.x + 1] > 0) return true;
            }
            else if(testBlock.orientation == Down){
                for(int y = 0; y < 3; y++){
                    if(cellInfo[testBlock.y + y][testBlock.x + 1] > 0) return true;
                }
                if(cellInfo[testBlock.y][testBlock.x] > 0) return true;
            }
            else if(testBlock.orientation == Right){
                for(int x = 0; x < 3; x++){
                    if(cellInfo[testBlock.y + 1][testBlock.x + x] > 0) return true;
                }
                if(cellInfo[testBlock.y][testBlock.x + 2] > 0) return true;
            }
            else if(testBlock.orientation == Left){
                for(int x = 0; x < 3; x++){
                    if(cellInfo[testBlock.y][testBlock.x + x] > 0) return true;
                }
                if(cellInfo[testBlock.y + 1][testBlock.x] > 0) return true;
            }
            break;
            
        case JBlock:
            if(testBlock.orientation == Up){
                for(int y = 0; y < 3; y++){
                    if(cellInfo[testBlock.y + y][testBlock.x + 1] > 0) return true;
                }
                if(cellInfo[testBlock.y + 2][testBlock.x] > 0) return true;
            }
            else if(testBlock.orientation == Down){
                for(int y = 0; y < 3; y++){
                    if(cellInfo[testBlock.y + y][testBlock.x] > 0) return true;
                }
                if(cellInfo[testBlock.y][testBlock.x + 1] > 0) return true;
            }
            else if(testBlock.orientation == Right){
                for(int x = 0; x < 3; x++){
                    if(cellInfo[testBlock.y][testBlock.x + x] > 0) return true;
                }
                if(cellInfo[testBlock.y + 1][testBlock.x + 2] > 0) return true;
            }
            else if(testBlock.orientation == Left){
                for(int x = 0; x < 3; x++){
                    if(cellInfo[testBlock.y + 1][testBlock.x + x] > 0) return true;
                }
                if(cellInfo[testBlock.y][testBlock.x] > 0) return true;
            }
            break;
            
        case ZBlock:
            if(testBlock.orientation == Up || testBlock.orientation == Down){
                if(cellInfo[testBlock.y][testBlock.x] > 0) return true;
                if(cellInfo[testBlock.y][testBlock.x + 1] > 0) return true;
                if(cellInfo[testBlock.y + 1][testBlock.x + 1] > 0) return true;
                if(cellInfo[testBlock.y + 1][testBlock.x + 2] > 0) return true;
            } else {
                if(cellInfo[testBlock.y][testBlock.x + 1] > 0) return true;
                if(cellInfo[testBlock.y + 1][testBlock.x + 1] > 0) return true;
                if(cellInfo[testBlock.y + 1][testBlock.x] > 0) return true;
                if(cellInfo[testBlock.y + 2][testBlock.x] > 0) return true;
            }
            break;
            
        case SBlock:
            if(testBlock.orientation == Up || testBlock.orientation == Down){
                if(cellInfo[testBlock.y][testBlock.x + 1] > 0) return true;
                if(cellInfo[testBlock.y][testBlock.x + 2] > 0) return true;
                if(cellInfo[testBlock.y + 1][testBlock.x] > 0) return true;
                if(cellInfo[testBlock.y + 1][testBlock.x + 1] > 0) return true;
            } else {
                if(cellInfo[testBlock.y][testBlock.x] > 0) return true;
                if(cellInfo[testBlock.y + 1][testBlock.x] > 0) return true;
                if(cellInfo[testBlock.y + 1][testBlock.x + 1] > 0) return true;
                if(cellInfo[testBlock.y + 2][testBlock.x + 1] > 0) return true;
            }
            break;
    }
    
    return false;
}

void levels(float &gameSpeed){
    static int n = 0;
    if(Score == n + 50){
        gameSpeed = gameSpeed/1.5;
        Level++;
        n = Score;
    }
}

void drawGameOverScreen(){
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),{0, 0, 0,150} );
    DrawText(TextFormat("Game Over"), (GetScreenWidth() / 2) - 100, GetScreenHeight() / 2, 30, RED);
}

void drawPauseScreen(){
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),{0, 0, 0,150} );
    DrawText(TextFormat("Game Paused"), (GetScreenWidth() / 2) - 100, GetScreenHeight() / 2, 30, BLACK);
}

void drawScore(){
    DrawText(TextFormat("SCORE\n%i", Score),GetScreenWidth() - INFO_AREA_WIDTH + 10, 10, 20, BLACK);
    DrawText(TextFormat("Lines Cleared\n%i", LinesCleared),GetScreenWidth() - INFO_AREA_WIDTH + 10, 60, 20, BLACK);
    DrawText(TextFormat("High Score\n%i", HighScore),GetScreenWidth() - INFO_AREA_WIDTH + 10, 110, 20, BLACK);
    DrawText(TextFormat("LEVEL %i", Level),GetScreenWidth() - INFO_AREA_WIDTH + 10, 160, 20, BLACK);
}

void drawGuides(){
    DrawText(TextFormat(" Up: rotate\n Down: SoftDrop\n Right: MoveRight\n Left: MoveLeft\n Space: HardDrop\n P: Pause\n R: Restart"), GetScreenWidth() - 130, GetScreenHeight() - 125, 15, BLACK);
}

void drawNextBlockOutline(){
    int x = GetScreenWidth() - (INFO_AREA_WIDTH / 2) - 90;
    int y = GetScreenHeight() / 2 - 60;
    DrawText(TextFormat("Next"), x + 60, y - 25, 25, BLACK);
    DrawRectangle(x, y,  6 * CELL_WIDTH, 6 * CELL_HEIGHT, {0, 0, 0, 130});
}


//General Functions
void drawActiveBlock(ActiveBlock activeBlock){
    switch(activeBlock.block){
        case BarBlock: drawBarBlock(activeBlock); break;
        case BoxBlock: drawBoxBlock(activeBlock); break;
        case TBlock: drawTBlock(activeBlock); break;
        case LBlock: drawLBlock(activeBlock); break;
        case JBlock: drawJBlock(activeBlock); break;
        case ZBlock: drawZBlock(activeBlock); break;
        case SBlock: drawSBlock(activeBlock); break;
    }
}

bool canBlockGoDown(ActiveBlock activeBlock){
    switch (activeBlock.block){
        case BarBlock: return canBarGoDown(activeBlock); break;
        case BoxBlock: return canBoxGoDown(activeBlock); break;
        case TBlock: return canTGoDown(activeBlock); break;
        case LBlock: return canLGoDown(activeBlock); break;
        case JBlock: return canJGoDown(activeBlock); break;
        case ZBlock: return canZGoDown(activeBlock); break;
        case SBlock: return canSGoDown(activeBlock); break;
    }
}

void lockActiveBlock(ActiveBlock activeBlock){
    switch (activeBlock.block){
        case BarBlock: lockBarBlock(activeBlock); break;
        case BoxBlock: lockBoxBlock(activeBlock); break;
        case TBlock: lockTBlock(activeBlock); break;
        case LBlock: lockLBlock(activeBlock); break;
        case JBlock: lockJBlock(activeBlock); break;
        case ZBlock: lockZBlock(activeBlock); break;
        case SBlock: lockSBlock(activeBlock); break;
    }
}

bool canBlockGoLeft(ActiveBlock activeBlock){
    switch(activeBlock.block){
        case BarBlock: return canBarGoLeft(activeBlock); break;
        case BoxBlock: return canBoxGoLeft(activeBlock); break;
        case TBlock: return canTGoLeft(activeBlock); break;
        case LBlock: return canLGoLeft(activeBlock); break;
        case JBlock: return canJGoLeft(activeBlock); break;
        case ZBlock: return canZGoLeft(activeBlock); break;
        case SBlock: return canSGoLeft(activeBlock); break;
    }
}

bool canBlockGoRight(ActiveBlock activeBlock){
    switch(activeBlock.block){
        case BarBlock: return canBarGoRight(activeBlock); break;
        case BoxBlock: return canBoxGoRight(activeBlock); break;
        case TBlock: return canTGoRight(activeBlock); break;
        case LBlock: return canLGoRight(activeBlock); break;
        case JBlock: return canJGoRight(activeBlock); break;
        case ZBlock: return canZGoRight(activeBlock); break;
        case SBlock: return canSGoRight(activeBlock); break;
    }
}

bool canBlockRotate(ActiveBlock activeBlock){
    switch(activeBlock.block){
        case BarBlock: return canBarRotate(activeBlock); break;
        case BoxBlock: return canBoxRotate(activeBlock); break;
        case TBlock: return canTRotate(activeBlock); break;
        case LBlock: return canLRotate(activeBlock); break;
        case JBlock: return canJRotate(activeBlock); break;
        case ZBlock: return canZRotate(activeBlock); break;
        case SBlock: return canSRotate(activeBlock); break;
        default: return true;
    }
}

//Bar Block
void drawBarBlock(ActiveBlock activeBlock){
    int barCells = 4;

    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        for(int y = 0; y < barCells; y ++){
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
    }
    else {
        for(int x = 0; x < barCells; x ++){
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
    }
}

bool canBarGoDown(ActiveBlock activeBlock){
    int barCells = 4;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.y + barCells >= ROWS) return false;
        if(cellInfo[activeBlock.y + barCells][activeBlock.x] > 0) return false;
    }
    else {
        if(activeBlock.y + 1 >= ROWS) return false;
        for(int x = 0; x < barCells; x ++){
            if(cellInfo[activeBlock.y + 1][activeBlock.x + x] > 0) return false;
        }
    }
    return true;
}

bool canBarGoRight(ActiveBlock activeBlock){
    int barCells = 4;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 1 >= COLS) return false;
        for(int y = 0; y < barCells; y++){
            if(cellInfo[activeBlock.y + y][activeBlock.x + 1] > 0) return false;
        }
    }
    else {
        if(activeBlock.x + barCells >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + barCells] > 0) return false;
    }
    return true;
}

bool canBarGoLeft(ActiveBlock activeBlock){
    int barCells = 4;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x - 1 < 0) return false;
        for(int y = 0; y < barCells; y++){
            if(cellInfo[activeBlock.y + y][activeBlock.x - 1] > 0) return false;
        }
    }
    else {
        if(activeBlock.x - 1 < 0) return false;
        if(cellInfo[activeBlock.y][activeBlock.x - 1] > 0) return false;
    }
    return true;
}

bool canBarRotate(ActiveBlock activeBlock){
    int barCells = 4;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if((activeBlock.x -1) < 0) return false;
        if((activeBlock.x - 1) + barCells >= COLS) return false;
        for(int x = -1; x < barCells -1; x++){
            if(cellInfo[activeBlock.y][activeBlock.x + x] > 0) return false;
        }
    }
    else {
        if(activeBlock.y + barCells >= ROWS) return false;
        for(int y = 0; y < barCells; y++){
            if(cellInfo[activeBlock.y + y][activeBlock.x + 1] > 0) return false;
        }
    }
    return true;
}

void lockBarBlock(ActiveBlock activeBlock){
    int barCells = 4;
    int colorID = activeBlock.color + 1;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        for(int y = 0; y < barCells; y++){
            cellInfo[activeBlock.y + y][activeBlock.x] = colorID;
        }
    }
    else {
        for(int x = 0; x < barCells ; x++){
            cellInfo[activeBlock.y][activeBlock.x + x] = colorID;
        }
    }
}

//Box Block
void drawBoxBlock(ActiveBlock activeBlock){
    for(int col = 0; col < 2; col++){
        DrawRectangle((col + activeBlock.x) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
    }
    for(int col = 0; col < 2; col++){
        DrawRectangle((col + activeBlock.x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
    }
}

bool canBoxGoDown(ActiveBlock activeBlock){
    int boxCells = 2;
    if(activeBlock.y + boxCells >= ROWS) return false;
    for(int x = 0; x < boxCells; x++){
        if(cellInfo[activeBlock.y + 2][activeBlock.x + x] > 0) return false;
    }
    return true;
}

bool canBoxGoLeft(ActiveBlock activeBlock){
    int boxCells = 2;
    if(activeBlock.x - 1 < 0) return false;
    for(int y = 0; y < boxCells; y++){
        if(cellInfo[activeBlock.y + y][activeBlock.x - 1] > 0) return false;
    }
    return true;
}

bool canBoxGoRight(ActiveBlock activeBlock){
    int boxCells = 2;
    if(activeBlock.x + boxCells >= COLS) return false;
    for(int y = 0; y < boxCells; y++){
        if(cellInfo[activeBlock.y + y][activeBlock.x + boxCells] > 0) return false;
    }
    return true;
}

bool canBoxRotate(ActiveBlock activeBlock){
    return false;
}

void lockBoxBlock(ActiveBlock activeBlock){
    int boxCells = 2;
    int colorID = activeBlock.color + 1;
    for(int col = 0; col < boxCells; col++){
        cellInfo[activeBlock.y][activeBlock.x + col] = colorID;
    }
    for(int row = 0; row < boxCells; row++){
        cellInfo[activeBlock.y + 1][activeBlock.x + row] = colorID;
    }
}

//T Block
void drawTBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up){
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        for(int col = 0; col < 3; col++){
            DrawRectangle((activeBlock.x + col) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
    }
    else if(activeBlock.orientation == Down){
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        for(int col = 0; col < 3; col++){
            DrawRectangle((activeBlock.x + col) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
    }
    else if(activeBlock.orientation == Right){
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        for(int row = 0; row < 3; row++){
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + row) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
    }
    else if(activeBlock.orientation == Left){
        DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        for(int row = 0; row < 3; row++){
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + row) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
    }
}

bool canTGoDown(ActiveBlock activeBlock){
    int tCellsX, tCellsY;
    if(activeBlock.orientation == Up){
        tCellsX = 3;
        tCellsY = 2;
        if(activeBlock.y + tCellsY >= ROWS) return false;
        for(int col = 0; col < tCellsX; col++){
            if(cellInfo[activeBlock.y + tCellsY][activeBlock.x + col] > 0) return false;
        }
    }
    else if(activeBlock.orientation == Down){
        tCellsX = 3;
        tCellsY = 2;
        if(activeBlock.y + tCellsY >= ROWS) return false;
        if(cellInfo[activeBlock.y + tCellsY][activeBlock.x + 1] > 0) return false;
        for(int col = 0; col < tCellsX; col++){
            if(cellInfo[activeBlock.y + 1][activeBlock.x + col] > 0) return false;
        }
    }
    else if(activeBlock.orientation == Right){
        tCellsX = 2;
        tCellsY = 3;
        if(activeBlock.y + tCellsY >= ROWS) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x + 1] > 0) return false;
        if(cellInfo[activeBlock.y + tCellsY][activeBlock.x] > 0) return false;
    }
    else if(activeBlock.orientation == Left){
        tCellsX = 2;
        tCellsY = 3;
        if(activeBlock.y + tCellsY >= ROWS) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x] > 0) return false;
        if(cellInfo[activeBlock.y + tCellsY][activeBlock.x + 1] > 0) return false;
    }
    return true;
}

bool canTGoLeft(ActiveBlock activeBlock){
    if(activeBlock.x - 1 < 0) return false;
    if(activeBlock.orientation == Up){
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] > 0) return false;
        if(cellInfo[activeBlock.y][activeBlock.x] > 0) return false;
    }
    else if(activeBlock.orientation == Down){
        if(cellInfo[activeBlock.y][activeBlock.x - 1] > 0) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x] > 0) return false;
    }
    else if(activeBlock.orientation == Right){
        for(int row = 0; row < 3; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x - 1] > 0) return false;
        }
    }
    else if(activeBlock.orientation == Left){
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] > 0) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x] > 0) return false;
        }
    }
    return true;
}

bool canTGoRight(ActiveBlock activeBlock){
    int tCells;
    if(activeBlock.orientation == Up){
        tCells = 3;
        if(activeBlock.x + tCells >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] > 0) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + tCells] > 0) return false;
    }
    else if(activeBlock.orientation == Down){
        tCells = 3;
        if(activeBlock.x + tCells >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + tCells] > 0) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] > 0) return false;
    }
    else if(activeBlock.orientation == Right){
        tCells = 2;
        if(activeBlock.x + tCells >= COLS) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + tCells] > 0) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[activeBlock.y + col][activeBlock.x + 1] > 0) return false;
        }
    }
    else if(activeBlock.orientation == Left){
        tCells = 2;
        if(activeBlock.x + tCells >= COLS) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[activeBlock.y + col][activeBlock.x + tCells] > 0) return false;
        }
    }
    return true;
}

bool canTRotate(ActiveBlock activeBlock){
    ActiveBlock testBlock;
    testBlock = activeBlock;
    rotateBlock(testBlock);
    if(testBlock.x < 0) return false;
    if(testBlock.orientation == Up){
        if(testBlock.x + 2 >= COLS) return false;
        if(testBlock.y + 1 >= ROWS) return false;
        if(cellInfo[testBlock.y][testBlock.x + 1] > 0) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[testBlock.y + 1][testBlock.x + col] > 0) return false;
        }
    }
    if(testBlock.orientation == Down){
        if(testBlock.x + 2 >= COLS) return false;
        if(testBlock.y + 1 >= ROWS) return false;
        if(cellInfo[testBlock.y + 1][testBlock.x + 1] > 0) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[testBlock.y][testBlock.x + col] > 0) return false;
        }
    }
    if(testBlock.orientation == Right){
        if(testBlock.x + 1 >= COLS) return false;
        if(testBlock.y + 2 >= ROWS) return false;
        if(cellInfo[testBlock.y + 1][testBlock.x + 1] > 0) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[testBlock.y + row][testBlock.x] > 0) return false;
        }
    }
    if(testBlock.orientation == Left){
        if(testBlock.x + 1 >= COLS) return false;
        if(testBlock.y + 2 >= ROWS) return false;
        if(cellInfo[testBlock.y + 1][testBlock.x] > 0) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[testBlock.y + row][testBlock.x + 1] > 0) return false;
        }
    }
    return true;
}

void lockTBlock(ActiveBlock activeBlock){
    int colorID = activeBlock.color + 1;
    if(activeBlock.orientation == Up){
        cellInfo[activeBlock.y][activeBlock.x + 1] = colorID;
        for(int col = 0; col < 3; col++){
            cellInfo[activeBlock.y + 1][activeBlock.x + col] = colorID;
        }
    }
    else if(activeBlock.orientation == Down){
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = colorID;
        for(int col = 0; col < 3; col++){
            cellInfo[activeBlock.y][activeBlock.x + col] = colorID;
        }
    }
    else if(activeBlock.orientation == Right){
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = colorID;
        for(int row = 0; row < 3; row++){
            cellInfo[activeBlock.y + row][activeBlock.x] = colorID;
        }
    }
    else if(activeBlock.orientation == Left){
        cellInfo[activeBlock.y + 1][activeBlock.x] = colorID;
        for(int row = 0; row < 3; row++){
            cellInfo[activeBlock.y + row][activeBlock.x + 1] = colorID;
        }
    }
}

//L Block
void drawLBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up){
        for(int row = 0; row < 3; row++){
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + row) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        DrawRectangle((activeBlock.x + 1)* CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
    }
    if(activeBlock.orientation == Down){
        for(int row = 0; row < 3; row++){
            DrawRectangle((activeBlock.x + 1)* CELL_WIDTH, (activeBlock.y + row) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
    }
    if(activeBlock.orientation == Right){
        for(int col = 0; col < 3; col++){
            DrawRectangle((activeBlock.x + col)* CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        DrawRectangle((activeBlock.x + 2)* CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
    }
    if(activeBlock.orientation == Left){
        for(int col = 0; col < 3; col++){
            DrawRectangle((activeBlock.x + col)* CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
    }
}

bool canLGoDown(ActiveBlock activeBlock){
    int lCells;
    if(activeBlock.orientation == Up){
        lCells = 3;
        if(activeBlock.y + lCells >= ROWS) return false;
        for(int col = 0; col < 2; col++){
            if(cellInfo[activeBlock.y + lCells][activeBlock.x + col] > 0) return false;
        }
    }
    if(activeBlock.orientation == Down){
        lCells = 3;
        if(activeBlock.y + lCells >= ROWS) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x] > 0) return false;
        if(cellInfo[activeBlock.y + lCells][activeBlock.x + 1] > 0) return false;
    }
    if(activeBlock.orientation == Right){
        lCells = 2;
        if(activeBlock.y + lCells >= ROWS) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[activeBlock.y + lCells][activeBlock.x + col] > 0) return false;
        }
    }
    if(activeBlock.orientation == Left){
        lCells = 2;
        if(activeBlock.y + lCells >= ROWS) return false;
        if(cellInfo[activeBlock.y + lCells][activeBlock.x] > 0) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[activeBlock.y + 1][activeBlock.x + col] > 0) return false;
        }
    }
    return true;
}

bool canLGoLeft(ActiveBlock activeBlock){
    if(activeBlock.x - 1 < 0) return false;
    else if(activeBlock.orientation == Up){
        for(int row = 0; row < 3; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x - 1] > 0) return false;
        }
    }
    else if(activeBlock.orientation == Down){
        if(cellInfo[activeBlock.y][activeBlock.x - 1] > 0) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x] > 0) return false;
        }
    }
    else if(activeBlock.orientation == Right){
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] > 0) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 1] > 0) return false;
    }
    else if(activeBlock.orientation == Left){
        for(int row = 0; row < 2; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x - 1] > 0) return false;
        }
    }
    return true;
}

bool canLGoRight(ActiveBlock activeBlock){
    int lCells;
    if(activeBlock.orientation == Up){
        lCells = 2;
        if(activeBlock.x + lCells >= COLS) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x + lCells] > 0) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x + 1] > 0) return false;
        }
    }
    if(activeBlock.orientation == Down){
        lCells = 2;
        if(activeBlock.x + lCells >= COLS) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x + lCells] > 0) return false;
        }
    }
    if(activeBlock.orientation == Right){
        lCells = 3;
        if(activeBlock.x + lCells >= COLS) return false;
        for(int row = 0; row < 2; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x + lCells] > 0) return false;
        }
    }
    if(activeBlock.orientation == Left){
        lCells = 3;
        if(activeBlock.x + lCells >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + lCells] > 0) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] > 0) return false;
    }
    return true;
}

bool canLRotate(ActiveBlock activeBlock){
    ActiveBlock testBlock;
    testBlock = activeBlock;
    rotateBlock(testBlock);
    if(testBlock.x < 0) return false;
    if(testBlock.orientation == Up){
        if(testBlock.x + 1 >= COLS) return false;
        if(testBlock.y + 2 >= ROWS) return false;
        if(cellInfo[testBlock.y + 2][testBlock.x + 1] > 0) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[testBlock.y + row][testBlock.x] > 0) return false;
        }
    }
    if(testBlock.orientation == Down){
        if(testBlock.x + 1 >= COLS) return false;
        if(testBlock.y + 2 >= ROWS) return false;
        if(cellInfo[testBlock.y][testBlock.x] > 0) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[testBlock.y + row][testBlock.x + 1] > 0) return false;
        }
    }
    if(testBlock.orientation == Right){
        if(testBlock.x + 2 >= COLS) return false;
        if(testBlock.y + 1 >= ROWS) return false;
        if(cellInfo[testBlock.y][testBlock.x + 2] > 0) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[testBlock.y + 1][testBlock.x + col] > 0) return false;
        }
    }
    if(testBlock.orientation == Left){
        if(testBlock.x + 2 >= COLS) return false;
        if(testBlock.y + 1 >= ROWS) return false;
        if(cellInfo[testBlock.y + 1][testBlock.x + 2] > 0) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[testBlock.y][testBlock.x + col] > 0) return false;
        }
    }
    return true;
}

void lockLBlock(ActiveBlock activeBlock){
    int colorID = activeBlock.color + 1;
    if(activeBlock.orientation == Up){
        for(int row = 0; row < 3; row++){
            cellInfo[activeBlock.y + row][activeBlock.x] = colorID;
        }
        cellInfo[activeBlock.y + 2][activeBlock.x + 1] = colorID;
    }
    if(activeBlock.orientation == Down){
        for(int row = 0; row < 3; row++){
            cellInfo[activeBlock.y + row][activeBlock.x + 1] = colorID;
        }
        cellInfo[activeBlock.y][activeBlock.x] = colorID;
    }
    if(activeBlock.orientation == Right){
        for(int col = 0; col < 3; col++){
            cellInfo[activeBlock.y + 1][activeBlock.x + col] = colorID;
        }
        cellInfo[activeBlock.y][activeBlock.x + 2] = colorID;
    }
    if(activeBlock.orientation == Left){
        for(int col = 0; col < 3; col++){
            cellInfo[activeBlock.y][activeBlock.x + col] = colorID;
        }
        cellInfo[activeBlock.y + 1][activeBlock.x] = colorID;
    }
}

//J Block
void drawJBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up){
        for(int row = 0; row < 3; row++){
            DrawRectangle((activeBlock.x + 1)* CELL_WIDTH, (activeBlock.y + row) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
    }
    if(activeBlock.orientation == Down){
        for(int row = 0; row < 3; row++){
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + row) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
    }
    if(activeBlock.orientation == Right){
        for(int col = 0; col < 3; col++){
            DrawRectangle((activeBlock.x + col) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
    }
    if(activeBlock.orientation == Left){
        for(int col = 0; col < 3; col++){
            DrawRectangle((activeBlock.x + col) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        DrawRectangle((activeBlock.x) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
    }
}

bool canJGoDown(ActiveBlock activeBlock){
    int jCells;
    if(activeBlock.orientation == Up){
        jCells = 3;
        if(activeBlock.y + jCells >= ROWS) return false;
        for(int col = 0; col < 2; col++){
            if(cellInfo[activeBlock.y + jCells][activeBlock.x + col] > 0) return false;
        }
    }
    if(activeBlock.orientation == Down){
        jCells = 3;
        if(activeBlock.y + jCells >= ROWS) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] > 0) return false;
        if(cellInfo[activeBlock.y + jCells][activeBlock.x] > 0) return false;
    }
    if(activeBlock.orientation == Right){
        jCells = 2;
        if(activeBlock.y + jCells >= ROWS) return false;
        if(cellInfo[activeBlock.y + jCells][activeBlock.x + 2] > 0) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[activeBlock.y + 1][activeBlock.x + col] > 0) return false;
        }
    }
    if(activeBlock.orientation == Left){
        jCells = 2;
        if(activeBlock.y + jCells >= ROWS) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[activeBlock.y + jCells][activeBlock.x + col] > 0) return false;
        }
    }
    return true;
}

bool canJGoLeft(ActiveBlock activeBlock){
    if(activeBlock.x - 1 < 0) return false;
    if(activeBlock.orientation == Up){
        if(cellInfo[activeBlock.y + 2][activeBlock.x - 1] > 0) return false;
        for(int row = 0; row < 2; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x] > 0) return false;
        }
    }
    if(activeBlock.orientation == Down){
        for(int row = 0; row < 3; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x - 1] > 0) return false;
        }
    }
    if(activeBlock.orientation == Right){
        if(cellInfo[activeBlock.y][activeBlock.x - 1] > 0) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] > 0) return false;
    }
    if(activeBlock.orientation == Left){
        for(int row = 0; row < 2; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x - 1] > 0) return false;
        }
    }
    return true;
}

bool canJGoRight(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up){
        if(activeBlock.x + 2 >= COLS) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x + 2] > 0) return false;
        }
    }
    if(activeBlock.orientation == Down){
        if(activeBlock.x + 2 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] > 0) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x + 1] > 0) return false;
        }
    }
    if(activeBlock.orientation == Right){
        if(activeBlock.x + 3 >= COLS) return false;
        for(int row = 0; row < 2; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x + 3] > 0) return false;
        }
    }
    if(activeBlock.orientation == Left){
        if(activeBlock.x + 3 >= COLS) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 3] > 0) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 1] > 0) return false;
    }
    return true;
}

bool canJRotate(ActiveBlock activeBlock){
    ActiveBlock testBlock;
    testBlock = activeBlock;
    rotateBlock(testBlock);
    if(testBlock.x < 0) return false;

    if(testBlock.orientation == Up){
        if(testBlock.x + 1 >= COLS) return false;
        if(testBlock.y + 2 >= ROWS) return false;
        if(cellInfo[testBlock.y + 2][testBlock.x] > 0) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[testBlock.y + row][testBlock.x + 1] > 0) return false;  
        }
    }
    if(testBlock.orientation == Down){
        if(testBlock.x + 1 >= COLS) return false;
        if(testBlock.y + 2 >= ROWS) return false;
        if(cellInfo[testBlock.y][testBlock.x + 1] > 0) return false;
        for(int row = 0; row < 3; row++){
            if(cellInfo[testBlock.y + row][testBlock.x] > 0) return false;  
        }
    }
    if(testBlock.orientation == Right){
        if(testBlock. x + 2 >= COLS) return false;
        if(testBlock.y + 1 >= ROWS) return false;
        if(cellInfo[testBlock.y + 1][testBlock.x + 2] > 0) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[testBlock.y][testBlock.x + col] > 0) return false;  
        }
    }
    if(testBlock.orientation == Left){
        if(testBlock. x + 2 >= COLS) return false;
        if(testBlock.y + 1 >= ROWS) return false;
        if(cellInfo[testBlock.y][testBlock.x] > 0) return false;
        for(int col = 0; col < 3; col++){
            if(cellInfo[testBlock.y + 1][testBlock.x + col] > 0) return false;  
        }
    }
    return true;
}

void lockJBlock(ActiveBlock activeBlock){
    int colorID = activeBlock.color + 1;
    if(activeBlock.orientation == Up){
        cellInfo[activeBlock.y + 2][activeBlock.x] = colorID;
        for(int row = 0; row < 3; row++){
            cellInfo[activeBlock.y + row][activeBlock.x + 1] = colorID;
        }
    }
    if(activeBlock.orientation == Down){
        cellInfo[activeBlock.y][activeBlock.x + 1] = colorID;
        for(int row = 0; row < 3; row++){
            cellInfo[activeBlock.y + row][activeBlock.x] = colorID;
        }
    }
    if(activeBlock.orientation == Right){
        cellInfo[activeBlock.y + 1][activeBlock.x + 2] = colorID;
        for(int col = 0; col < 3; col++){
            cellInfo[activeBlock.y][activeBlock.x + col] = colorID;
        }
    }
    if(activeBlock.orientation == Left){
        cellInfo[activeBlock.y][activeBlock.x] = colorID;
        for(int col = 0; col < 3; col++){
            cellInfo[activeBlock.y + 1][activeBlock.x + col] = colorID;
        }
    }
}

//Z Block
void drawZBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        for(int col = 0; col < 2; col++){
            DrawRectangle((activeBlock.x + col) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        for(int col = 1; col < 3; col++){
            DrawRectangle((activeBlock.x + col) * CELL_WIDTH, (activeBlock.y + 1)* CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
    }
    if(activeBlock.orientation == Left || activeBlock.orientation == Right){
        for(int row = 0; row < 2; row++){
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y +  row) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        for(int row = 1; row < 3; row++){
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + row)* CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
    }
}

bool canZGoDown(ActiveBlock activeBlock) {
    if (activeBlock.orientation == Up || activeBlock.orientation == Down) {
        if (activeBlock.y + 2 >= ROWS) return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x] > 0) return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 1] > 0) return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 2] > 0) return false;
    }
    else {
        if (activeBlock.y + 3 >= ROWS) return false;
        if (cellInfo[activeBlock.y + 3][activeBlock.x] > 0) return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 1] > 0) return false;
    }
    return true;
}

bool canZGoLeft(ActiveBlock activeBlock) {
    if (activeBlock.x - 1 < 0) return false;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down) {
        if (cellInfo[activeBlock.y][activeBlock.x - 1] > 0) return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x] > 0) return false;
    }
    else {
        if (cellInfo[activeBlock.y][activeBlock.x] > 0) return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x - 1] > 0) return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x - 1] > 0) return false;
    }
    return true;
}

bool canZGoRight(ActiveBlock activeBlock) {
    if (activeBlock.orientation == Up || activeBlock.orientation == Down) {
        if (activeBlock.x + 3 >= COLS) return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 2] > 0) return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 3] > 0) return false;
    }
    else {
        if (activeBlock.x + 2 >= COLS) return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 2] > 0) return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 2] > 0) return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 1] > 0) return false;
    }
    return true;
}

bool canZRotate(ActiveBlock activeBlock){
    ActiveBlock testBlock;
    testBlock = activeBlock;
    rotateBlock(testBlock);
    if(testBlock.x < 0) return false;
    if(testBlock.orientation == Up || testBlock.orientation == Down){
        if(testBlock.x + 2 >= COLS) return false;
        if(testBlock.y + 1 >= ROWS) return false;
        for(int col = 0; col < 2; col++){
            if(cellInfo[testBlock.y][testBlock.x + col] > 0) return false;
            if(cellInfo[testBlock.y + 1][testBlock.x + 1 + col] > 0) return false;
        } 
    }
    if(testBlock.orientation == Right || testBlock.orientation == Left){
        if(testBlock.x + 1 >= COLS) return false;
        if(testBlock.y + 2 >= ROWS) return false;
        for(int row = 0; row < 2; row++){
            if(cellInfo[testBlock.y + row][testBlock.x + 1] > 0) return false;
            if(cellInfo[testBlock.y + 1 + row][testBlock.x] > 0) return false;
        }
    }
    return true;
}

void lockZBlock(ActiveBlock activeBlock) {
    int colorID = activeBlock.color + 1;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down) {
        cellInfo[activeBlock.y][activeBlock.x] = colorID;
        cellInfo[activeBlock.y][activeBlock.x + 1] = colorID;
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = colorID;
        cellInfo[activeBlock.y + 1][activeBlock.x + 2] = colorID;
    }
    else {
        cellInfo[activeBlock.y][activeBlock.x + 1] = colorID;
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = colorID;
        cellInfo[activeBlock.y + 1][activeBlock.x] = colorID;
        cellInfo[activeBlock.y + 2][activeBlock.x] = colorID;
    }
}

//S Block
void drawSBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        for(int col = 1; col < 3; col++){
            DrawRectangle((activeBlock.x + col) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        for(int col = 0; col < 2; col++){
            DrawRectangle((activeBlock.x + col) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
    }
    if(activeBlock.orientation == Right || activeBlock.orientation == Left){
        for(int row = 0; row < 2; row++){
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + row) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
        for(int row  = 1; row < 3; row++){
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + row) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, BLOCK_COLOR[activeBlock.color]);
        }
    }
}

bool canSGoDown(ActiveBlock activeBlock){
    int sCells;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        sCells = 2;
        if(activeBlock.y + sCells >= ROWS) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] > 0) return false;
        for(int col = 0; col < 2; col++){
            if(cellInfo[activeBlock.y + sCells][activeBlock.x + col] > 0) return false;
        }
    }
    else if(activeBlock.orientation == Right || activeBlock.orientation == Left){
        sCells = 3;
        if(activeBlock.y + sCells >= ROWS) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x] > 0) return false;
        if(cellInfo[activeBlock.y + sCells][activeBlock.x + 1] > 0) return false;
    }
    return true;
}

bool canSGoLeft(ActiveBlock activeBlock){
    if(activeBlock.x - 1 < 0) return false;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(cellInfo[activeBlock.y][activeBlock.x] > 0) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] > 0) return false;
    }
    if(activeBlock.orientation == Right || activeBlock.orientation == Left){
        for(int row = 0; row < 2; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x - 1] > 0) return false;
        }
        if(cellInfo[activeBlock.y + 1][activeBlock.x] > 0) return false;
    }
    return true;
}

bool canSGoRight(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 3 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 3] > 0) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] > 0) return false;
    }
    if(activeBlock.orientation == Right || activeBlock.orientation == Left){
        if(activeBlock.x + 2 >= COLS) return false;
        for(int row = 1; row < 3; row++){
            if(cellInfo[activeBlock.y + row][activeBlock.x + 2] > 0) return false;
        }
        if(cellInfo[activeBlock.y][activeBlock.x + 1] > 0) return false;
    }
    return true;
}

bool canSRotate(ActiveBlock activeBlock){
    ActiveBlock testBlock;
    testBlock = activeBlock;
    rotateBlock(testBlock);
    if(testBlock.x < 0) return false;
    if(testBlock.orientation == Up || testBlock.orientation == Down){
        if(testBlock.x + 2 >= COLS) return false;
        if(testBlock.y + 1 >= ROWS) return false;
        for(int col = 0; col < 2; col++){
            if(cellInfo[testBlock.y][testBlock.x + 1 + col] > 0) return false;
            if(cellInfo[testBlock.y + 1][testBlock.x + col] > 0) return false;
        }
    }
    if(testBlock.orientation == Right || testBlock.orientation == Left){
        if(testBlock.x + 1 >= COLS) return false;
        if(testBlock.y + 2 >= ROWS) return false;
        for(int row = 0; row < 2; row++){
            if(cellInfo[testBlock.y + row][testBlock.x] > 0) return false;
            if(cellInfo[testBlock.y + row + 1][testBlock.x + 1] > 0) return false;
        }
    }
    return true;
}

void lockSBlock(ActiveBlock activeBlock){
    int colorID = activeBlock.color + 1;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        for(int col = 1; col < 3; col++){
            cellInfo[activeBlock.y][activeBlock.x + col] = colorID;
        }
        for(int col = 0; col < 2; col++){
            cellInfo[activeBlock.y + 1][activeBlock.x + col] = colorID;
        }
    }
    if(activeBlock.orientation == Right|| activeBlock.orientation == Left){
        for(int row = 0; row < 2; row++){
            cellInfo[activeBlock.y + row][activeBlock.x] = colorID;
        }
        for(int row = 1; row < 3; row++){
            cellInfo[activeBlock.y + row][activeBlock.x + 1] = colorID;
        }
    }
}

