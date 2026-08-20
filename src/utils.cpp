#include "raylib.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include "constants.hpp"
#include <numbers>
#include <vector>

struct celestial_object{
    Vector2 pos;
    int mass;
    Vector2 vel;

    bool operator<(const celestial_object& other)const{
        if(pos.x != other.pos.x){
            return pos.x < other.pos.x;
        }
        return pos.y < other.pos.y;
    }
};

std::random_device rd;
std::mt19937 gen(rd());

std::vector<celestial_object> init_gen(int height,
                                  int width,
                                  int count){

    std::uniform_int_distribution<> w_dis(width/4,(3*width/4));
    std::uniform_int_distribution<> h_dis(height/4,(3*height/4));

    std::vector<celestial_object> res{};

    for(int i =0;i<count;i++){
        float c_x = w_dis(gen);
        float c_y = h_dis(gen);

        celestial_object ces{
            Vector2{c_x,c_y},
            INITIAL_MASS,
            Vector2{0,0},
        };

        res.push_back(ces);
    }

    return res;
}

float get_radius(float density,float mass){
    float num{3*mass};
    float den{static_cast<float>(4*std::numbers::pi)*density};

    float thing = num/den;

    return std::cbrt(thing);
}

void draw_objects(std::vector<celestial_object>& obj){
    
    ClearBackground(BLACK);

    for(auto& ces:obj){
        float radius = get_radius(DENSITY,ces.mass);
        DrawCircleV(ces.pos,radius, WHITE);
    }
}

Vector2 get_acceleration(std::vector<celestial_object>& obj,
                          Vector2 c_pos){
    Vector2 acc{0,0};
    
    for(auto&[pos,mass,_]:obj){
        if(!(c_pos.x == pos.x && c_pos.y == pos.y)){
            float x_dist = std::abs(c_pos.x - pos.x);
            float a_x{};
            if(!x_dist){
                a_x = 0;
            }else{
                a_x = (G*mass)/(x_dist*x_dist);
            }

            float y_dist = std::abs(c_pos.y - pos.y);
            float a_y{};
            if(!y_dist){
                a_y = 0;
            }else{
                a_y = (G*mass)/(y_dist*y_dist);
            }

            if(c_pos.x < pos.x){
                acc.x += a_x;
            }else{
                acc.x -= a_x;
            }
            if(c_pos.y < pos.y){
                acc.y += a_y;
            }else{
                acc.y -= a_y;
            }
        }
    }

    acc.x /= time_speed;
    acc.y /= time_speed;

    return acc;
}

void print_celestial_object(celestial_object& obj){
    printf("Mass:%8d, pos.x:%8f, pos.y:%8f, vel.x:%8f, vel.y:%8f\n",
           obj.mass,obj.pos.x,obj.pos.y,obj.vel.x,obj.vel.y);
}

void update_celestial_objects(std::vector<celestial_object>& obj){
    int a{};
    for(auto& ces:obj){
        auto [a_x,a_y] = get_acceleration(obj, ces.pos);

        ces.vel.x += a_x * (1.0/FPS);
        ces.vel.y += a_y * (1.0/FPS);

        ces.pos.x += ces.vel.x * (1.0/FPS);
        ces.pos.y += ces.vel.y * (1.0/FPS);

        std::cout<<a++<<"->";
        printf("a_x: %8f, a_y: %8f ",a_x,a_y);
        print_celestial_object(ces);
    }
}


// Vector2 pos;
// Vector2 vel;
// int mass;
