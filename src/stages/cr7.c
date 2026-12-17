/*
  This Source Code Form is subject to the terms of the Mozilla Public
  License, v. 2.0. If a copy of the MPL was not distributed with this
  file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

#include "cr7.h"

#include "psx/archive.h"
#include "psx/mem.h"

//Stage background structure
typedef struct
{
	//Stage background base structure
	StageBack back;

	//Textures
	Gfx_Tex tex_back0; //Stadium
} Back_Cr7;

//Stage functions
void Back_Cr7_Tick(StageBack *back)
{
	(void)back;
}

void Back_Cr7_DrawBG(StageBack *back)
{
	Back_Cr7 *this = (Back_Cr7*)back;

	fixed_t fx, fy;

	//Stadium. 256x256 texture stretched over the screen, slight parallax.
	fx = stage.camera.x >> 1;
	fy = stage.camera.y >> 1;

	RECT back_src = {0, 0, 255, 255};
	RECT_FIXED back_dst = {
		FIXED_DEC(-256,1) - fx,
		FIXED_DEC(-150,1) - fy,
		FIXED_DEC(512,1),
		FIXED_DEC(288,1)
	};

	Stage_DrawTex(&this->tex_back0, &back_src, &back_dst, stage.camera.bzoom);
}

void Back_Cr7_Free(StageBack *back)
{
	Back_Cr7 *this = (Back_Cr7*)back;

	//Free structure
	Mem_Free(this);
}

StageBack *Back_Cr7_New(void)
{
	//Allocate background structure
	Back_Cr7 *this = (Back_Cr7*)Mem_Alloc(sizeof(Back_Cr7));
	if (this == NULL)
		return NULL;

	//Set background functions
	this->back.tick = Back_Cr7_Tick;
	this->back.draw_fg = NULL;
	this->back.draw_md = NULL;
	this->back.draw_bg = Back_Cr7_DrawBG;
	this->back.free = Back_Cr7_Free;

	//Load background textures
	IO_Data arc_back = IO_Read("\\WEEK8\\BACK.ARC;1");
	Gfx_LoadTex(&this->tex_back0, Archive_Find(arc_back, "back0.tim"), 0);
	Mem_Free(arc_back);

	return (StageBack*)this;
}
