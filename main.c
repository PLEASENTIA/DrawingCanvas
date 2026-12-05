#include "raylib.h"
#define CANVAS_WIDTH 600
#define CANVAS_HEIGHT 600

int main(void){
	float brush_size=10.0f;
	Vector2 position={0,0};
	Vector2 previous_mouse={0,0};
	Vector2 current_mouse={0,0};
	float x,y;
	bool first_point_of_interaction=true;
	InitWindow(CANVAS_WIDTH, CANVAS_HEIGHT, "DrawingScreen");
	SetTargetFPS(60);
	RenderTexture2D canvas = LoadRenderTexture(CANVAS_WIDTH, CANVAS_HEIGHT);
	BeginTextureMode(canvas);
	ClearBackground(BLANK);//BLANK represents Transparent.
	EndTextureMode();
	Rectangle canvas_dims={0,0, canvas.texture.width, -canvas.texture.height};
	while(!WindowShouldClose())
	{

		if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
			BeginTextureMode(canvas);
			x=GetMouseX();
			y=GetMouseY();
			current_mouse=(Vector2){x,y};
			if(!first_point_of_interaction){
				DrawLineEx(previous_mouse, current_mouse, brush_size, BLACK);
			}
			DrawCircle(x, y, (float)brush_size/2, BLACK);
			first_point_of_interaction=false;
			previous_mouse=current_mouse;
			EndTextureMode();
		}else{
			first_point_of_interaction=true;
		}
		BeginDrawing();
		ClearBackground(WHITE);
		//Canvas
		DrawTextureRec(canvas.texture, canvas_dims, position, WHITE);
		DrawFPS(50,50);
		EndDrawing();
	}
	UnloadRenderTexture(canvas);
	CloseWindow();
	return 0;
}
