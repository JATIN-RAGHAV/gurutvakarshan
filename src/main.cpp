#include "raylib.h"
#include "string"

#include "resource_dir.h"
#include "constants.hpp"
#include "utils.cpp"
#include <string>

int main ()
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    SetTargetFPS(FPS);

	InitWindow(HEIGHT, WIDTH, "Gurutvakarshan");

	SearchAndSetResourceDir("resources");

	Texture wabbit = LoadTexture("wabbit_alpha.png");
    std::string str{"Hello tere"};
    int font_size{50};
    int str_width = MeasureText(str.c_str(), font_size);
    int str_height = MeasureText(str.c_str(), font_size);


    std::vector<celestial_object> obs = init_gen(HEIGHT,WIDTH,INITIAL_RANDOM);

    bool working{true};
	
	while (!WindowShouldClose())
    {
		BeginDrawing();

        if(IsKeyPressed(KEY_SPACE)){
            working = !working;
        }
        if(working){
            obs = update_celestial_objects(obs);
            obs = detect_collisions(obs);
        }

        draw_objects(obs);

		EndDrawing();
	}

	UnloadTexture(wabbit);

	CloseWindow();
	return 0;
}
