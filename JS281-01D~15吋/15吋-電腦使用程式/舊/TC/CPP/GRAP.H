#include <graphics.h>
#define X_MAX 1024.0
#define Y_MAX 768.0
float hor_rat,vert_rat,max_x,max_y;

void initg()
{
  int driver,mode;
  detectgraph(&driver,&mode);
  initgraph(&driver,&mode,"c:\\tc\\bgi");
  max_x=getmaxx();
  max_y=getmaxy();
  hor_rat=(max_x+1)/X_MAX;
  vert_rat=(max_y+1)/Y_MAX;
}
int huge Mode() {return(4);}

void svgainitg( char* dir)
{
	int driver=DETECT, mode=DETECT;
	installuserdriver("SVGA256", Mode);
	initgraph(&driver, &mode, dir);
	max_x=getmaxx();
	max_y=getmaxy();
	hor_rat=(max_x+1)/X_MAX;
	vert_rat=(max_y+1)/Y_MAX;
}

int ix(int x)
  {
  int xx;
  xx=((int)(x*hor_rat));
  return xx;
  }

int iy(int y)
  {
  int yy;
  yy=((int)(y*vert_rat));
  return yy;
  }

void gline(int x0,int y0,int x1,int y1)
  {
  line(ix(x0),iy(y0),ix(x1),iy(y1));
  }
void gbar(int x0,int y0,int x1,int y1)
  {
  bar(ix(x0),iy(y0),ix(x1),iy(y1));
  }
void gmoveto(int x0,int y0)
  {
  moveto(ix(x0),iy(y0));
  }
void glinerel(int x0,int y0)
  {
  linerel(ix(x0),iy(y0));
  }
