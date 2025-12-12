/*
	Author:		Mohammed Ali Akbani
	Level :		Beginner
	E-mail:		duke@samwonline.com
	Web Site:	http://www.akbani.20m.com
		Please do not repost it in your name.
*/
#ifndef graphics.h
#include <graphics.h>
#endif

int huge Mode() {return(4);}

void SVGAinitgraph( char* dir)
{
	int driver=DETECT, mode=DETECT;

	installuserdriver("SVGA256", Mode);
	initgraph(&driver, &mode, dir);
}
