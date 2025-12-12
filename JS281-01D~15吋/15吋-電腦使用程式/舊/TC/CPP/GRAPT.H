#include <graphics.h>
#define X_MAX 1024.0
#define Y_MAX 768.0



typedef struct bmp_head{
	char hdType0;
	char hdType1;
	long hfSize;
	int hdRes1;
	int hdRes2;
	long hdByte;
	} BMPH;
typedef struct bmp_inf{
	long fiSize;
	long fiWidth;
	long fiHeigh;
	int fiPlans;
	int fiBitcount;
	long fiCompression;
	long fiSizeImage;
	long fiXpelsPerMeter;
	long fiYpelsPreMeter;
	long fiClrUsed;
	long fiClrimportant;
	} BMPI;
typedef struct bmp_color{
	unsigned char rgbBlue;
	unsigned char rgbGreen;
	unsigned char rgbRed;
	unsigned char rgbReserve;
	} BMPC;









float hor_rat,vert_rat,max_x,max_y;

void initg()
{
  int driver,mode;
  detectgraph(&driver,&mode);
  initgraph(&driver,&mode,"e:\\tc\\bgi");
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


void showbmp(FILE *fp,int curx,int cury)
{
  BMPH bmph;
  BMPI bmpi;
  BMPC bmpc[256];
  int i,j,x,y;
  unsigned char ch;
  fseek(fp,0,SEEK_SET);
  if(fread(&bmph,sizeof(BMPH),1,fp)!=1)
    exit(1);
  if(fread(&bmpi,sizeof(BMPI),1,fp)!=1)
    exit(1);
  if(fread(bmpc,sizeof(BMPC),256,fp)!=256)
    exit(1);
  for(i=0;i<bmpi.fiHeigh;i++)
    for(j=0;j<bmpi.fiWidth;j++)
    {
      if(fread(&ch,1,1,fp)!=1)
	return;
      putpixel(curx+j,cury-i,ch);
    }
}
