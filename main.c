#include "raylib.h"
#define CANVAS_WIDTH 600
#define CANVAS_HEIGHT 600

int main(void){
	InitWindow(CANVAS_WIDTH, CANVAS_HEIGHT, "DrawingScreen");
	SetTargetFPS(60);
	RenderTexture2D canvas = LoadRenderTexture(CANVAS_WIDTH, CANVAS_HEIGHT);
	BeginTextureMode(canvas);
	ClearBackground(BLANK);//BLANK represents Transparent.
	EndTextureMode();
	Rectangle canvas_dims={0,0, canvas.texture.width, -canvas.texture.height};
	Vector2 position={0,0};
	while(!WindowShouldClose())
	{

		if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
			BeginTextureMode(canvas);
			DrawCircle(GetMouseX(), GetMouseY(), 10, BLACK);
			EndTextureMode();
		}
		BeginDrawing();
		ClearBackground(WHITE);
		//Canvas
		DrawTextureRec(canvas.texture, canvas_dims, position, BLACK);
		DrawFPS(50,50);
		EndDrawing();
	}
	UnloadRenderTexture(canvas);
	CloseWindow();
	return 0;
}
