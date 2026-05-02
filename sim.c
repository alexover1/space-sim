#include <raylib.h>
#include <raymath.h>

typedef struct
{
	unsigned short x;
	unsigned short y;
} Window;

static unsigned int SeedFromWindow(Window window)
{
	return (window.x << 2U) | window.y;
}

static Color palette[] =
{
	{0x2D,0x30,0x47,0xFF},  // Background - "Space Indigo"
	{0x41,0x9D,0x78,0xFF},  // Primary - "Seaweed"
	{0xE0,0xA4,0x58,0xFF},  // Secondary - "Sunlit Clay"
	{0xC3,0x3C,0x54,0xFF},  // Tertiary - "Rosewood"
	{0xA1,0xB5,0xD8,0xFF},  // Accent - "Powder Blue"
};

int main(void)
{
	InitWindow(1280, 720, "Space Simulation");
	SetTargetFPS(60);

	Window window = {0};
	
	for (;!WindowShouldClose();)
	{
		int cx = GetScreenWidth()/2;
		int cy = GetScreenHeight()/2;

		BeginDrawing();

			ClearBackground(palette[0]);

			SetRandomSeed(SeedFromWindow(window));

			for (int i = 0; i < 75; i += 1)
			{
				int radius = GetRandomValue(5, 60);
				int angle = GetRandomValue(0, 359);
				int distance = GetRandomValue(0, 1500);
				int color = GetRandomValue(1, sizeof(palette)/sizeof(palette[0]) - 1);

				DrawCircle(cx + cosf(angle)*distance, cy + sinf(angle)*distance, radius, palette[color]);
			}


		EndDrawing();
	}

	CloseWindow();

	return 0;
}
