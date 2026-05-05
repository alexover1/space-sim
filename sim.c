#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

typedef struct
{
	Vector2 camera;

	int width;
	int height;
	int cell_size;
} World;

/*
static inline float Hash2(int seed)
{
	seed = (seed << 13) ^ seed;
	return 1.0f - ((seed * (seed * seed * 15731 + 789221) + 1376312589) & 0x7fffffff) / 1073741824.0f;
}
*/

static inline float Hash(int x, int y, int seed)
{
	int n = x * 374761393 + y * 668265263 + seed * 982451653;
	n = (n ^ (n >> 13)) * 1274126177;
	return (float)(n & 0x7fffffff) / 2147483647.0f;
}

static Color palette[] =
{
	{0x2D,0x30,0x47,0xFF},  // Background - "Space Indigo"
	{0x41,0x9D,0x78,0xFF},  // Primary - "Seaweed"
	{0xE0,0xA4,0x58,0xFF},  // Secondary - "Sunlit Clay"
	{0xC3,0x3C,0x54,0xFF},  // Tertiary - "Rosewood"
	{0xA1,0xB5,0xD8,0xFF},  // Accent - "Powder Blue"
};

static inline void DrawPlanet(int cx, int cy, int seed, int cell_size)
{
	float h = Hash(cx, cy, seed);

	// Not every cell is required to have a planet
	if (h < 0.7f) return;

	float px = (cx + Hash(cx, cy, seed+1)) * cell_size;
	float py = (cy + Hash(cx, cy, seed+2)) * cell_size;

	float radius = 10 + Hash(cx, cy, seed+3) * 40;

	Color color = {
		(unsigned char)(100 + Hash(cx, cy, seed+4) * 155),
		(unsigned char)(100 + Hash(cx, cy, seed+5) * 155),
		(unsigned char)(100 + Hash(cx, cy, seed+6) * 155),
		255
	};

	rlPushMatrix();

		rlTranslatef(px, py, 0.0f);

		DrawCircleGradient(
			(Vector2){0},
			radius,
			Fade(color, 0.7f),
			Fade(color, 0.3f)
		);

#if 0 // Enable orbiting moon
		float angle = GetTime() * 50.0f;

		rlPushMatrix();

			rlRotatef(angle, 0, 0, 1);
			rlTranslatef(radius + 20, 0, 0);

			DrawCircle(0, 0, 5, LIGHTGRAY);

		rlPopMatrix();
#endif

	rlPopMatrix();
}

int main(void)
{
	World world = {0};
	world.width = 4*1280;
	world.height = 4*720;
	world.cell_size = 256;

	InitWindow(1280, 720, "Space Simulation");
	SetTargetFPS(60);
	
	for (;!WindowShouldClose();)
	{
		Vector2 delta = {0};
		delta.x = (int)IsKeyDown(KEY_D) - (int)IsKeyDown(KEY_A);
		delta.y = (int)IsKeyDown(KEY_S) - (int)IsKeyDown(KEY_W);

		delta = Vector2Normalize(delta);
		world.camera = Vector2Add(world.camera, Vector2Scale(delta, 500.0f*GetFrameTime()));

		BeginDrawing();

			ClearBackground(palette[0]);

			rlPushMatrix();

				rlTranslatef(-world.camera.x, -world.camera.y, 0.0f);

				int screen_width = GetScreenWidth();
				int screen_height = GetScreenHeight();

				int start_x = (int)(world.camera.x / world.cell_size) - 2;
				int start_y = (int)(world.camera.y / world.cell_size) - 2;
				
				int end_x = start_x + screen_width / world.cell_size + 4;
				int end_y = start_y + screen_height / world.cell_size + 4;

				for (int x = start_x; x < end_x; x += 1)
				{
					for (int y = start_y; y < end_y; y += 1)
					{
						DrawPlanet(x, y, 0, world.cell_size);
					}
				}

			rlPopMatrix();

			DrawText("WASD to move", 20, 20, 36, LIGHTGRAY);

		EndDrawing();
	}

	CloseWindow();

	return 0;
}
