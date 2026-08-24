#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <random>
#include "constants.hpp"
#include <numbers>
#include <set>
#include <vector>

struct celestial_object{
    Vector2 pos;
    int mass;
    Vector2 vel;
    Color color;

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

    std::vector<Color> color_list{WHITE,RED,BLUE,ORANGE,VIOLET,GREEN,PINK};

    std::uniform_int_distribution<> w_dis(width/8,(7*width/8));
    std::uniform_int_distribution<> h_dis(height/8,(7*height/8));

    std::vector<celestial_object> res{};

    for(int i =0;i<count;i++){
        float c_x = w_dis(gen);
        float c_y = h_dis(gen);

        float dist = std::sqrt(
            ((c_x-(WIDTH>>1))*(c_x-(WIDTH>>1)))+
            ((c_y-(HEIGHT>>1))*(c_y-(HEIGHT>>1)))
        );

        celestial_object ces{
            Vector2{c_x,c_y},
            INITIAL_MASS,
            Vector2{0,0},
            Color{color_list[i%color_list.size()]}
        };

        ces.vel.x = std::abs(initial_speed*((c_x-(WIDTH>>1))/dist));
        ces.vel.y = std::abs(initial_speed*((c_y-(HEIGHT>>1))/dist));

        if(c_y<=0){
            ces.vel.x = -ces.vel.x;
        }
        if(c_x<0){
            ces.vel.y = -ces.vel.y;
        }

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

    for(int i =0;i<obj.size();i++){
        auto& ces = obj[i];
        float radius = get_radius(DENSITY,ces.mass);
        DrawCircleV(ces.pos,radius, ces.color);
    }
}

Vector2 get_acceleration(std::vector<celestial_object>& obj,
                          Vector2 c_pos,int c_mass){
    Vector2 acc{0,0};
    float c_radius = get_radius(DENSITY,c_mass);

    for(auto&[pos,mass,_,__]:obj){
        if(!(pos.x == c_pos.x && pos.y == c_pos.y)){
            float d_x = c_pos.x - pos.x;
            float d_y = c_pos.y - pos.y;
            float ab_d_x = std::abs(d_x);
            float ab_d_y = std::abs(d_y);

            float dist = std::sqrt(ab_d_x*ab_d_x + ab_d_y*ab_d_y);
            dist = std::max(dist,(float)1);

            float radius = get_radius(DENSITY,mass);

            if(dist+Gravity_Buffer < (radius + c_radius))break;

            float acceleration = (G * mass) / (dist*dist);

            if(pos.x > c_pos.x){
                acc.x += acceleration*(ab_d_x/dist);
            }else{
                acc.x -= acceleration*(ab_d_x/dist);
            }

            if(pos.y > c_pos.y){
                acc.y += acceleration*(ab_d_y/dist);
            }else{
                acc.y -= acceleration*(ab_d_y/dist);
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

std::vector<celestial_object> update_celestial_objects(std::vector<celestial_object>& obj){
    int a{};
    std::vector<celestial_object> upd{};
    for(auto& ces:obj){
        auto [a_x,a_y] = get_acceleration(obj, ces.pos,ces.mass);

        auto upd_obj = ces;
        upd_obj.vel.x += a_x * (1.0/FPS);
        upd_obj.vel.y += a_y * (1.0/FPS);

        upd_obj.pos.x += upd_obj.vel.x * (1.0/FPS);
        upd_obj.pos.y += upd_obj.vel.y * (1.0/FPS);

        std::cout<<a++<<"->";
        printf("a_x: %8f, a_y: %8f ",a_x,a_y);
        print_celestial_object(upd_obj);
        upd.push_back(upd_obj);
    }

    return upd;
}

float find_distance(Vector2 x,Vector2 y){
    float d_x = std::abs(x.x - y.x);
    float d_y = std::abs(x.y - y.y);

    float dist = std::sqrt((d_x*d_x) + (d_y*d_y));

    return dist;
}


bool are_colliding(celestial_object& x, celestial_object& y){
    float r_x = get_radius(DENSITY,x.mass);
    float r_y = get_radius(DENSITY,y.mass);

    float dist = find_distance(x.pos, y.pos);

    if(dist <= (r_x + r_y)){
        return true;
    }
    return false;
}

std::vector<celestial_object> detect_collisions(std::vector<celestial_object>& obj){
    std::vector<celestial_object> res{};

    std::set<int> collided_index{};
    for(int i =0;i<obj.size();i++){
        bool collided = false;
        if(collided_index.contains(i)){
            collided=true;
            continue;
        }
        for(int j = i+1;j<obj.size();j++){
            if(collided_index.contains(j)){
                continue;
            }

            if(are_colliding(obj[i], obj[j])){
                collided_index.insert(j);

                celestial_object nw{};

                nw.mass = obj[i].mass + obj[j].mass;

                if(obj[i].mass > obj[j].mass){
                    nw.pos = obj[i].pos;
                    nw.color = obj[i].color;
                }else{
                    nw.pos = obj[j].pos;
                    nw.color = obj[j].color;
                }

                float nw_mom_x = (obj[i].mass*obj[i].vel.x) +
                    (obj[j].mass*obj[j].vel.x);

                float nw_mom_y = (obj[i].mass*obj[i].vel.y) +
                    (obj[j].mass*obj[j].vel.y);

                nw.vel.x = nw_mom_x/nw.mass;
                nw.vel.y = nw_mom_y/nw.mass;

                res.push_back(nw);
                collided = true;
                break;
            }
        }
        if(!collided){
            res.push_back(obj[i]);
        }
    }

    return res;
}


// Vector2 pos;
// Vector2 vel;
// int mass;
