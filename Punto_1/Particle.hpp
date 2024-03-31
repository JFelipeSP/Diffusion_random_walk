#pragma once
#include <random>

struct Particle
{
    int x;
    int y;

    Particle()
    {
        x = 0;
        y = 0;
    }

    // Function to perform a single random step
    void move(std::mt19937 &rdm, const int &step_size)
    {
    
        // Generate random direction (up, down, left, right)
        std::uniform_int_distribution<> dis2(0, 1);
        int direction2 = dis2(rdm);

        std::uniform_int_distribution<> dis3(0, 2);
        int direction3 = dis3(rdm);
        // Update position based on direction
        if (x>-100 && x<100 && y>-100 && y<100){
            std::uniform_int_distribution<> dis(0, 3);
            int direction = dis(rdm);
            switch (direction)
            {
            case 0:
                y ++;
                break;
            case 1:
                y --;
                break;
            case 2:
                x ++;
                break;
            case 3:
                x --;
                break;
        }}
        else if (x==100){
            switch(y){
            case 100:
                switch (direction2)
                {
                case 0:
                    x --;
                    break;
                case 1:
                    y --;
                    break;  
                }  
                break;       
            case -100:
                switch (direction2)
                {
                case 0:
                    x --;
                    break;
                case 1:
                    y ++;
                    break;  
                }  
                break;           
            default:
                switch (direction3)
                {
                case 0:
                    y ++;
                    break;
                case 1:
                    y --;
                    break;
                case 2:
                    x --;
                    break;
            }
    }}
        else if (x==-100){
            switch(y){
            case 100:
                switch (direction2)
                {
                case 0:
                    x ++;
                    break;
                case 1:
                    y --;
                    break;  
                }   
                break;      
            case -100:
                switch (direction2)
                {
                case 0:
                    x ++;
                    break;
                case 1:
                    y ++;
                    break;  
                }
                break;           
            default:
                switch (direction3)
                {
                case 0:
                    y ++;
                    break;
                case 1:
                     y --;
                    break;
                case 2:
                    x ++;
                    break;
                }
                break;
    }}
            else if (y==100){
            switch (direction3)
            {
            case 0:
                x ++;
                break;
            case 1:
                y --;
                break;
            case 2:
                x --;
                break;
        }
    }
            else if (y==-100){
            switch (direction3)
            {
            case 0:
                y ++;
                break;
            case 1:
                x --;
                break;
            case 2:
                x ++;
                break;
        }
    }
}
};