#include <raylib.h>
#include <iostream>
#include <ctime>
#include <fstream>
#include <string>

using namespace std;

int player_score = 0, computer_score = 0;
Color red = {225,127,127,200} ,green = {144,238,144,200} ,yellow = {225,225,100,200};

int random(){
    int random_number = (rand() % (GetScreenHeight() + 40)) + 20;
    cout<<"The random number: "<<random_number<<endl;;
    return random_number;
}

class Ball{
    public:
    float x ,y;
    int speed_x ,speed_y ,radius;

    void Draw(){
        DrawCircle(x,y,radius,yellow);
    }

    void Update(){
        x+=speed_x;
        y+=speed_y;

        if(y + radius > GetScreenHeight() ||  y - radius < 0){
            speed_y*=-1;
        }
        if(x + radius > GetScreenWidth()){
            player_score+=1;
            x=GetScreenWidth()/2;
            y=random();
        }
        if(x - radius < 0){
            computer_score+=1;
            x=GetScreenWidth()/2;
            y=random();
        }
    }
};

class Paddle{
    public:
    float x ,y;
    float Height ,width ,speed_y;

    void Draw(){
        DrawRectangle(x ,y ,width, Height ,WHITE);
    }

    void Update(){
        if(IsKeyDown(KEY_UP)){
            y-=speed_y;
        }
        if(IsKeyDown(KEY_DOWN)){
            y+=speed_y;
        }
        if(y<=0){
            y=0;
        }
        if(y + Height>=GetScreenHeight()){
            y=GetScreenHeight()-Height;
        }
    }
};

class CPUpaddle:public Paddle {
    public:

    void Update(int ball_y){
        if(y < ball_y){
            y+=speed_y;
        }
        if(y > ball_y){
            y-=speed_y;
        }
        if(y<=0){
            y=0;
        }
        if(y + Height>=GetScreenHeight()){
            y=GetScreenHeight()-Height;
        }
    }
};

void High_score(int high_score ,int new_score){
    ifstream in;
    ofstream out;
    if(player_score > high_score){
        new_score = player_score;
    }
    if(new_score > high_score){
        high_score = new_score;
        out.open("highscore.txt");
        if(out.is_open()){
            out << high_score;
            out.close();
        }
    }
    in.open("highscore.txt");
    if(in.is_open()){
        in >> high_score;
        in.close();
    }
    
    DrawText(TextFormat("High Score"), (GetScreenWidth()/2) - 500, GetScreenHeight() - 70, 50, WHITE);
    DrawText(TextFormat("%i", high_score), (GetScreenWidth()/2) - 200, GetScreenHeight() - 70, 50, WHITE);
}

int main(){
    srand(time(0));
    cout<<"starting game"<<endl;
    const int screen_width=1280;
    const int screen_hight=800;
    InitWindow(screen_width,screen_hight,"ping pong game");
    SetTargetFPS(60);
    int high_score = 0 ,old_score = 0;
    //ball
    Ball ball;
    ball.x = screen_width/2;
    ball.y = screen_hight/2;
    ball.radius = 20;
    ball.speed_x = 7;
    ball.speed_y = 7;

    //paddle for player
    Paddle player;
    player.Height = 120;
    player.width = 25;
    player.x = 10;
    player.y = screen_hight/2 - player.Height/2;
    player.speed_y = 7;

    //paddle for computer
    CPUpaddle computer;
    computer.Height = 120;
    computer.width = 25;
    computer.x = screen_width - 35;
    computer.y = screen_hight/2 - player.Height/2;
    computer.speed_y = 3;
    
    //game loop
    while (!WindowShouldClose()){
        //Updating position
        ball.Update();
        player.Update();
        computer.Update(ball.y);

        //Check for collisions Event handling
        if(ball.x = player.x + player.width && ball.y >= player.y && ball.y <= player.y + player.Height){
            ball.speed_x*=-1;  
        }
        if(CheckCollisionCircleRec(Vector2{ball.x ,ball.y},ball.radius, Rectangle{computer.x, computer.y, computer.width, computer.Height})){
            ball.speed_x*=-1;  
        }

        //Drawing
        BeginDrawing();
        ClearBackground(red);
        DrawCircle(screen_width/2, screen_hight/2, 100,WHITE);
        ball.Draw();
        player.Draw();
        computer.Draw();
        DrawLine(screen_width/2,0,screen_width/2,screen_hight,WHITE);
        DrawText(TextFormat("%i", player_score), screen_width/2 - 200, 20, 80, WHITE);
        DrawText(TextFormat("%i", computer_score), screen_width/2 + 200, 20, 80, WHITE);
        High_score(high_score ,old_score);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}