#include "raylib.h"
#define CANVAS_WIDTH 600
#define CANVAS_HEIGHT 600
#define CANVAS_COLOR WHITE
#define BRUSH_COLOR BLACK
int draw_buttons();
int mouse_over_buttons();

int main(void){
	bool disable_drawing=false;
	float brush_size=10.0f;
	Vector2 position={0,0};
	Vector2 previous_mouse={0,0};
	Vector2 current_mouse={0,0};
	float x,y;
	bool first_point_of_interaction=true;
	int button_value=0;
	InitWindow(CANVAS_WIDTH, CANVAS_HEIGHT, "DrawingScreen");
	SetTargetFPS(60);
	RenderTexture2D canvas = LoadRenderTexture(CANVAS_WIDTH, CANVAS_HEIGHT);
	BeginTextureMode(canvas);
	ClearBackground(CANVAS_COLOR);
	EndTextureMode();
	Rectangle canvas_dims={0,0, canvas.texture.width, -canvas.texture.height};
	while(!WindowShouldClose())
	{

		if(button_value==1){
			BeginTextureMode(canvas);
			ClearBackground(CANVAS_COLOR);
			EndTextureMode();
			button_value=0;
		}else if(button_value==2){
			//Export image as specified format as input for other project;
			Image img=LoadImageFromTexture(canvas.texture);
			ImageFlipVertical(&img);//Because OpenGL renders RenderTexture2D vertically inverted in memory
			ExportImage(img, "img.png");
			UnloadImage(img);
			button_value=0;
		}
		if(IsMouseButtonDown(MOUSE_BUTTON_LEFT) && !mouse_over_buttons()){
			BeginTextureMode(canvas);
			x=GetMouseX();
			y=GetMouseY();
			current_mouse=(Vector2){x,y};
			if(!first_point_of_interaction){
				DrawLineEx(previous_mouse, current_mouse, brush_size, BRUSH_COLOR);
			}
			DrawCircle(x, y, (float)brush_size/2, BRUSH_COLOR);
			first_point_of_interaction=false;
			previous_mouse=current_mouse;
			EndTextureMode();
		}else{
			first_point_of_interaction=true;
		}
		disable_drawing=false;
		BeginDrawing();
		ClearBackground(WHITE);
		//Canvas
		DrawTextureRec(canvas.texture, canvas_dims, position, CANVAS_COLOR);
		DrawFPS(5,5);
		button_value=draw_buttons();
		EndDrawing();
	}
	UnloadRenderTexture(canvas);
	CloseWindow();
	return 0;
}
int draw_buttons(){
	//Clear button
	Rectangle rec1={(float)CANVAS_WIDTH*(1.0f/4), (float)CANVAS_HEIGHT*(9.0f/10), 100, 50};
	Vector2 origin1={(float)rec1.width/2, (float)rec1.height/2};
	DrawRectanglePro(rec1, origin1, 0, LIGHTGRAY);

	Vector2 text_size1=MeasureTextEx(GetFontDefault(), "Clear", 20, 10);
	Vector2 text_origin1={text_size1.x/2, text_size1.y/2};
	Vector2 text_position1={rec1.x, rec1.y};
	DrawTextPro(GetFontDefault(), "Clear", text_position1, text_origin1, 0, 20, 10, BLACK);

	//Done button
	Rectangle rec2={(float)CANVAS_WIDTH*(3.0f/4), (float)CANVAS_HEIGHT*(9.0f/10), 100, 50};
	Vector2 origin2={(float)rec2.width/2, (float)rec2.height/2};
	DrawRectanglePro(rec2, origin2, 0, LIGHTGRAY);

	Vector2 text_size2=MeasureTextEx(GetFontDefault(), "Done", 20, 10);
	Vector2 text_origin2={text_size2.x/2, text_size2.y/2};
	Vector2 text_position2={rec2.x, rec2.y};
	DrawTextPro(GetFontDefault(), "Done", text_position2, text_origin2, 0, 20, 10, BLACK);

	//Collision checks for button presses
	Vector2 mouse_coords={GetMouseX(), GetMouseY()};
	Rectangle collision_box1={(float)CANVAS_WIDTH*(1.0f/4)-50, (float)CANVAS_HEIGHT*(9.0f/10)-25, 100, 50};
	Rectangle collision_box2={(float)CANVAS_WIDTH*(3.0f/4)-50, (float)CANVAS_HEIGHT*(9.0f/10)-25, 100, 50};
	int button_value=0;
	if(CheckCollisionPointRec(mouse_coords, collision_box1) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
		return 1;
	}else if(CheckCollisionPointRec(mouse_coords, collision_box2) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
		return 2;
	}
	return 0;
}
int mouse_over_buttons(){
	Vector2 mouse_coords={GetMouseX(), GetMouseY()};
	Rectangle collision_box1={(float)CANVAS_WIDTH*(1.0f/4)-50, (float)CANVAS_HEIGHT*(9.0f/10)-25, 100, 50};
	Rectangle collision_box2={(float)CANVAS_WIDTH*(3.0f/4)-50, (float)CANVAS_HEIGHT*(9.0f/10)-25, 100, 50};
	if(CheckCollisionPointRec(mouse_coords, collision_box1) || CheckCollisionPointRec(mouse_coords, collision_box2)){
		return 1;
	}else{
		return 0;
	}

}
