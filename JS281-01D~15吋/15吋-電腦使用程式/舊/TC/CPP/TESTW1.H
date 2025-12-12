void _cursor();
void sel_page();
void _background_attrib(int high_blink);
void _cpoke();
void _cpoke1();
void _spoke();
void _spoke1();
int _getbut();
WINDOW *_window_create();
void _window_extrn_save();
void _window_extrn_restore();
void _window_intern_save();
void _window_intern_restore();
void _window_open();
void _window_close();
void _window_delete();
void _window_shadow();
FRAME *_frame_create();
void _frame_mapping();
void _window_move();
void _window_fixed();
void _window_file_fixed();
void _window_size();
void _window_file_size();
void _window_bar();
void _window_page();
MENU *_menu_create();
void _menu_mapping();
void _menu_size();
int _menu_roll_fixed();
void _menu_mapping2();
int _menu_unroll_page();
void _menu_norule_mapping();
int _menu_no_rule();
//BUTTON *_button_create();
//int _button_norull_mapping();
//int _button_no_rule();
void file_view();
//***************************************
int Mouse_reset(void);
void Mouse_on(void);
void Mouse_off(void);
void Mouse_data(MOUSE *);
void Mouse_setxy(int,int);
void Mouse_range(int,int,int,int);
void Mouse_speed(int);

int Mouse_reset(void)
{
  _AX = 0;
  geninterrupt (0x33);
  Mouse_setxy(0,0);
  return(abs(_AX));
}

void Mouse_on(void)
{
  _AX = 1;
  geninterrupt(0x33);
}

void Mouse_off(void)
{
   _AX = 2;
   geninterrupt (0x33);
}
int Mouse_dat3(MOUSE *mouse)
{
	union REGS r;
	int buf;
	r.x.ax=3;
	int86(0x33,&r,&r);
	mouse->x = r.x.cx;
	mouse->y = r.x.dx;
	buf=r.x.bx;
	buf=buf&0003;
	mouse->button=buf;
	return buf;
}
int Mouse_dat(void)
{
	union REGS r            ;
	r.x.ax=3                ;
	int86(0x33,&r,&r)       ;
	return (r.x.bx&0x0003)  ;
}
int Mouse_dat1(void)
{
	union REGS r            ;
	r.x.ax=3                ;
	int86(0x33,&r,&r)       ;
	return (r.x.bx&0x0003);
}

void Mouse_xy(MOUSE *mouse)
{
  union REGS r;
  r.x.ax=3;
  int86(0x33,&r,&r);
  mouse->x = r.x.cx;
  mouse->y = r.x.dx;
}
void Mouse_yrang(void)
{
  union REGS r;
  r.x.ax=8;
  r.x.cx=0;
  r.x.dx=489;
  int86(0x33,&r,&r);
  r.x.ax=7;
  r.x.cx=0;
  r.x.dx=639;
  int86(0x33,&r,&r);
}
void Mouse_xyrang(void)
{
  union REGS r;
  r.x.ax=8;
  r.x.cx=0;
  r.x.dx=199;
  int86(0x33,&r,&r);
  r.x.ax=7;
  r.x.cx=0;
  r.x.dx=639;
  int86(0x33,&r,&r);
}

void Mouse_setxy(int x,int y)
{
   union REGS r;
   r.x.ax=4;
   r.x.cx=x;
   r.x.dx=y;
   int86(0x33,&r,&r);
}

void Mouse_range(int x1,int y1,int x2,int y2)
{
  _AX=7;
  _CX=x1;
  _DX=x2;
  geninterrupt(0x33);

  _AX=8;
  _CX=y1;
  _DX=y2;
  geninterrupt(0x33);
}

void Mouse_speed(int speed)
{
  _AX=15;
  _CX=speed;
  _DX=speed;
  geninterrupt(0x33);
}

void exit1()
{
	union REGS r            ;
	r.h.ah=0x4c             ;
	int86(0x21,&r,&r);      ;
}
void _cursor(int start_line,int end_line)
{
	union REGS r            ;
	r.h.ah = 1              ;
	r.h.ch = start_line     ;
	r.h.cl = end_line       ;
	int86(0x10,&r,&r)       ;
}

void sel_page(int x)
{
	union REGS r            ;
	r.h.ah = 5      ;
	r.h.al=x                ;
	int86(0x10,&r,&r)       ;
}
//***************************************
void _background_attrib(int high_blink)
{
	union REGS r            ;
	r.h.ah = 0x10           ;
	r.h.al = 3              ;
	r.h.bl = high_blink     ;
	int86(0x10,&r,&r)       ;
}
//****************************************
char _color_peekb(int x,int y)
{
	int offset;
	char attrib;
	char buf;
	offset=2*(x-1+(y-1)*80)+1;
	attrib=peekb(MONITOR,offset);
	buf=attrib>>4;
	attrib=attrib<<4;
	attrib=buf|attrib;
	return attrib;
}
void _color_pokeb(char attrib,int x,int y)
{
	int offset;
	offset=2*(x-1+(y-1)*80)+1;
	pokeb(MONITOR,offset,attrib);
}

void _cpoke(unsigned char chr,int x,int y,int color,int attr,
		int back_color,int back_attr)
{
	int offset,attrib       ;
	attrib =((color+(attr<<3)+(back_color<<4)+(back_attr<<7))<<8);
	offset =2*(x-1+(y-1)*80)        ;
	poke(MONITOR,offset,attrib | chr)       ;
}
void _cpoke1(unsigned char chr,int x,int y,int color,int backcolor)
{
	int offset,attrib       ;
        attrib =(color+(backcolor<<4)<<8);
	offset =2*(x-1+(y-1)*80)        ;
        poke(MONITOR,offset,attrib | chr)       ;
}
//*****************************************
void _spoke(char *str,int x,int y,int color,int attr,
		int back_color,int back_attr)
{
        int offset,attrib       ;
	attrib = ((color+(attr<<3)+(back_color<<4)+(back_attr<<7))<<8) ;
	for(;*str!=NULL;str++,x++) {
	   offset = 2*(x-1+(y-1)*80)    ;
	   poke(MONITOR,offset,attrib | *str)    ;
     }
}
void _spoke1(char *str,int x,int y,int color,int back_color)
{
	int offset,attrib       ;
	attrib = (color+(back_color<<4)<<8) ;
	for(;*str!=NULL;str++,x++) {
	   offset = 2*(x-1+(y-1)*80)    ;
	   poke(MONITOR,offset,attrib | *str)    ;
     }
}
//******************************************
WINDOW *_window_create( int left,int top,int right,int bottom,
			int color,int attr)
    {
	WINDOW *wnd;
	wnd=(WINDOW *)malloc(sizeof(WINDOW))    ;
	wnd->left   = left              ;
	wnd->top    =top                ;
	wnd->right  =right              ;
	wnd->bottom  =bottom            ;
	wnd->color  =color              ;
	wnd->attr   =attr               ;
	wnd->extrn  =NULL               ;
	wnd->intrn  =NULL               ;
	wnd->status =CLOSE              ;
	return(wnd)                     ;
    }
//*******************************************
void _window_extrn_save(WINDOW *wnd)
{
        int leftsave ,rightsave  ;
	int topsave  ,bottomsave ;
	if(wnd->left<=1)
                leftsave=0       ;
	else
	   leftsave=1            ;
	switch(wnd->right+3-80)
        {
           case 1:  rightsave=2  ;
                    break        ;
           case 2:  rightsave=1  ;
                    break        ;
           case 3:  rightsave=0  ;
                    break        ;
	   default: rightsave=3  ;
        }
        if(wnd->top<=1)
	   topsave=0    ;
	else
           topsave=1    ;
        switch(wnd->bottom+2-25) {
	   case 1:
		bottomsave=1    ;
		break           ;
           case 2:
                bottomsave=0    ;
		break           ;
           default:
		bottomsave=2    ;
	}
        if(!gettext(wnd->left-leftsave,wnd->top-topsave,
           wnd->right+rightsave,wnd->bottom+bottomsave, wnd->extrn))
           cputs("Fail to save text") ;
     }
//********************************************
void _window_extrn_restore(WINDOW *wnd)
{
	int leftsave ,rightsave  ;
        int topsave  ,bottomsave ;
	if(wnd->left<=1)
                leftsave=0       ;
	else
		leftsave=1       ;
        switch(wnd->right+3-80)  {
           case 1:  rightsave=2  ;
                    break        ;
	   case 2:  rightsave=1  ;
                    break        ;
           case 3:  rightsave=0  ;
		    break        ;
	   default: rightsave=3  ;
        }
        if(wnd->top<=1)
	   topsave=0    ;
	else
           topsave=1    ;
	switch(wnd->bottom+2-25) {
	   case 1:
                bottomsave=1    ;
                break           ;
           case 2:
		bottomsave=0    ;
		break           ;
           default:
                bottomsave=2    ;
	}
	if(!puttext(wnd->left-leftsave,wnd->top-topsave,
           wnd->right+rightsave,wnd->bottom+bottomsave, wnd->extrn))
          cputs("Fail to resore text")  ;
}
//***********************************************
void _window_intern_save(WINDOW *wnd)
{
        if(!gettext(wnd->left,wnd->top,wnd->right,wnd->bottom,wnd->intrn))
	   cputs("Fail to save window") ;
}
//***********************************************
void _window_intern_restore(WINDOW *wnd)
{
        if(!puttext(wnd->left,wnd->top,wnd->right,wnd->bottom,wnd->intrn))
	   cputs("Fail to restore window") ;
}
//***********************************************

void _window_open(WINDOW *wnd,int i)
{
int height,width        ;
int x,y                 ;
if (wnd->status!=OPEN)  {
	height=wnd->bottom-wnd->top +4          ;
	width =wnd->right -wnd->left+5          ;
	if(height*width > 2000) {
		height =25 ;width = 80 ; }
	if ((wnd->extrn=(char *)malloc(height*width*2)) == NULL)
		cputs("Not enough for RAM !")   ;
	_window_extrn_save(wnd)                 ;
	if(wnd->intrn!=NULL && i==RESTORE)
	  _window_intern_restore(wnd)           ;
        else
	  for(y=wnd->top;y<=wnd->bottom;y++)
            for(x=wnd->left;x<=wnd->right;x++)
		_cpoke(' ',x,y,0,0,wnd->color,wnd->attr)  ;
	free(wnd->intrn)                                  ;
        wnd->status=OPEN                                  ;
    }
}
//************************************************************
void _window_close(WINDOW *wnd,int i)
{
int height,width  ;
if (wnd->status==OPEN)
   {
        height=wnd->bottom-wnd->top +1          ;
	width =wnd->right -wnd->left+1          ;
	if ((wnd->intrn=(char *)malloc(height*width*2)) == NULL)
                cputs("Not enough for RAM !")   ;
	_window_intern_save(wnd)         ;
	if(i==RESTORE)
		_window_extrn_restore(wnd);
        free(wnd->extrn)        ;
        wnd->status=CLOSE         ;
	}
}

void _window_delete( WINDOW *wnd )
{
	if (wnd->status==OPEN)
	   _window_close(wnd,RESTORE)   ;
        free(wnd)       ;
}

void _window_shadow(WINDOW *wnd,int fme)
{
	int addr,i   ;
	union {int charattr ; char temp[2] ; } var ;
  if(fme)
    {
      if(wnd->right+3 <= 81)
	{
          for (i=wnd->top-1;i<= wnd->bottom+1;i++)
            {
	      addr = (i*80+wnd->right+1)*2;
	      var.charattr = peek(MONITOR,addr);
 //           if (((var.charattr >> 8) & 0x80) == 0x00)
 //             {
 //               poke(MONITOR,addr,var.charattr & 0x8fff);
 //               var.charattr =peek(MONITOR,addr);
 //             }
 //           poke(MONITOR,addr, var.charattr & 0x77ff);
 //           var.charattr =peek(MONITOR,addr);
 //           if (((var.charattr>>8) & 0x77) == 0x00)
//              {
                var.temp[1] = 0x08;//(var.temp[1] | 0x07);
		poke(MONITOR,addr, var.charattr)  ;
//              }
              if(wnd->right+3 <= 80)
		{
		  var.charattr =peek(MONITOR,addr+2);
//                if (((var.charattr >> 8) & 0x80) == 0x00)
//                  {
//                     poke(MONITOR,addr+2,var.charattr & 0x8fff);
//                     var.charat9tr =peek(MONITOR,addr+2);
//                  }
//                poke(MONITOR, addr+2, var.charattr & 0x77ff);
//                var.charattr =peek(MONITOR,addr+2) ;
//                if (((var.charattr>>8) & 0x77) == 0x00)
//                  {
                       var.temp[1] = 0x08;//(var.temp[1] | 0x07);
                       poke(MONITOR, addr+2,  var.charattr)     ;
//                  }
		}
	    }
        }
      if(wnd->bottom<24)
	{
          for (i=wnd->left; i<= wnd->right; i++)
            {
	      addr = ((wnd->bottom+1)*80+i)*2;
              var.charattr = peek(MONITOR,addr);
//            if (((var.charattr >> 8) & 0x80) == 0x00)
//              {
//                poke(MONITOR,addr,var.charattr & 0x8fff);
//                var.charattr =peek(MONITOR,addr);
//              }
//            poke(MONITOR, addr, var.charattr & 0x77ff);
//            var.charattr =peek(MONITOR,addr);
//            if (((var.charattr>>8) & 0x77) == 0x00)
//              {
                  var.temp[1] = 0x08;//(var.temp[1] | 0x07);
		  poke(MONITOR,addr, var.charattr)  ;
//              }
            }
        }
    }
else
      {
	if(wnd->right+2 <= 81)
	  {
	    for (i=wnd->top;i<= wnd->bottom;i++)
	      {
		addr = (i*80+wnd->right)*2;
		var.charattr = peek(MONITOR,addr);
//              if (((var.charattr >> 8) & 0x80) == 0x00)
//                {
//                  poke(MONITOR,addr,var.charattr & 0x8fff);
//                  var.charattr =peek(MONITOR,addr);
//                }
//              poke(MONITOR, addr, var.charattr & 0x77ff);
//              var.charattr =peek(MONITOR,addr);
//              if (((var.charattr>>8) & 0x77) == 0x00)
//                {
                    var.temp[1] =0x08;// (var.temp[1] | 0x07);
                    poke(MONITOR,addr, var.charattr)  ;
//                }
		if(wnd->right+2 <= 80)
		  {
                    var.charattr =peek(MONITOR,addr+2);
//                  if (((var.charattr >> 8) & 0x80) == 0x00)
//                    {
//                      poke(MONITOR,addr+2,var.charattr & 0x8fff);
//                      var.charattr =peek(MONITOR,addr+2);
//                    }
//                  poke(MONITOR, addr+2, var.charattr & 0x77ff);
//                  var.charattr =peek(MONITOR,addr+2) ;
//                  if (((var.charattr>>8) & 0x77) == 0x00)
//                    {
		      var.temp[1] = 0x08;//(var.temp[1] | 0x07);
		      poke(MONITOR, addr+2,  var.charattr)      ;
//                    }
		  }
              }
          }
        if(wnd->bottom<25)
	  {
	    for(i=wnd->left+1;i<=wnd->right-1;i++)
              {
                addr=(wnd->bottom*80+i)*2;
		var.charattr=peek(MONITOR,addr);
//              if (((var.charattr >> 8) & 0x80)==0x00)
//                {
//                  poke(MONITOR,addr,var.charattr & 0x8fff);
//                  var.charattr=peek(MONITOR,addr);
//                }
//              poke(MONITOR,addr,var.charattr & 0x77ff);
//              var.charattr=peek(MONITOR,addr);
//              if(((var.charattr >> 8) & 0x77)==0x00)
//                {
                    var.temp[1]=0x08;//(var.temp[1] | 0x07);
		    poke(MONITOR,addr,var.charattr);
//                }
              }
          }
      }
}

FRAME *_frame_create
(
	  int left,int top,int right,int bottom,
	  int ftype                     ,
	  char *title                   ,
	  int tcolor,int tcolor_attr    ,
	  int btcolor,int btcolor_attr  ,
	  int color,int attr            ,
	  int back_color,int back_attr
)
{
  FRAME *frame          ;
  frame=(FRAME *)malloc(sizeof(FRAME));
  frame->left=left      ;
  frame->top=top        ;
  frame->right=right    ;
  frame->bottom=bottom  ;
  frame->ftype=ftype    ;
  frame->title=title    ;
  frame->tcolor=tcolor  ;
  frame->tcolor_attr=tcolor_attr        ;
  frame->btcolor=btcolor                ;
  frame->btcolor_attr=btcolor_attr      ;
  frame->color=color                    ;
  frame->attr=attr                      ;
  frame->back_color=back_color          ;
  frame->back_attr=back_attr            ;
  return (frame)                        ;
}
/*void *_win_create(WIN **win,int *co,int *now)
{
  if(*co>=10)
  {
    return ;
  }
  *co=*co+1;
  win[*co}=(WIN *)malloc(sizeof(WIN));
  int xl,xr,yt,yb;
  if((win[*now]->window->right-win[*now]->window->left)>24)
     xl=win[*now]->window->left+1;
  else
     xl=win[*now]->window->left;
     xr=win[*now]->window->right;
  if((win[*now]->window->bottom-win[*now]->window->top)>0)
     yt=win[*now]->window->top+1;
  else
     yt=win[*now]->window->top;
     yb=win[*now]->window->bottom;
     win[*co]->window=_window_create(xl,yt,xr,yb,win[*now]->window->color,win[*now]->window->attr);
     win[*co]->frame=_frame_create
     (
	xl-1,yt-1,xr+1,yb+1,
	win[*now]->frame->ftype,title,
	win[*now]->frame->tcolor,win[*now]->frame->tcolor_attr,
	win[*now]->frame->btcolor,win[*now]->frame->btcolor_attr        ,
	win[*now]->frame->color,win[*now]->frame->attr          ,
	win[*now]->frame->back_color,win[*now]->frame->back_attr
     );
     win[*co]->fp=fp;
     win[*co]->xb_left=xl;
     win[*co]->xb_right=xr;
     win[*co]->yb_top=yt;
     win[*co]->yb_bottom=yb;
     win[*co]->size=0;
}

*/

void _frame_mapping(FRAME *frame)
{
  unsigned char type[8];
  int i,l;
  switch(frame->ftype)
    {
      case SS :
		type[0]='\xda';type[1]='\xc4';type[2]='\xbf';
		type[3]='\xb3';               type[4]='\xb3';
		type[5]='\xc0';type[6]='\xc4';type[7]='\xd9';
		break;
      case DD :
		type[0]='\xc9';type[1]='\xcd';type[2]='\xbb';
		type[3]='\xba';               type[4]='\xba';
		type[5]='\xc8';type[6]='\xcd';type[7]='\xbc';
		break;
      case SD :
		type[0]='\xd6';type[1]='\xc4';type[2]='\xb7';
		type[3]='\xba';               type[4]='\xba';
		type[5]='\xd3';type[6]='\xc4';type[7]='\xbd';
		break;
      case DS :
		type[0]='\xd5';type[1]='\xcd';type[2]='\xb8';
		type[3]='\xb3';               type[4]='\xb3';
		type[5]='\xd4';type[6]='\xcd';type[7]='\xbe';
		break;
      default :
		type[0]='\\';type[1]='\xc4';type[2]='/';
		type[3]='\xb3';               type[4]='\xb3';
		type[5]='/';type[6]='\xc4';type[7]='\\';
    }
  _cpoke(type[0],frame->left,frame->top,frame->color,frame->attr,frame->back_color,frame->back_attr);
  _cpoke(type[2],frame->right,frame->top,frame->color,frame->attr,frame->back_color,frame->back_attr);
  _cpoke(type[5],frame->left,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
  _cpoke(type[7],frame->right,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
  for(i=frame->left+1;i<frame->right;i++)
    {
      _cpoke(type[1],i,frame->top,frame->color,frame->attr,frame->back_color,frame->back_attr);
      _cpoke(type[6],i,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
    }
  for(i=frame->top+1;i<frame->bottom;i++)
    {
      _cpoke(type[3],frame->left,i,frame->color,frame->attr,frame->back_color,frame->back_attr);
      _cpoke(type[4],frame->right,i,frame->color,frame->attr,frame->back_color,frame->back_attr);
    }
  l=strlen(frame->title);
  if(l==0)
  return;
  if((l+2)<=(frame->right-frame->left-1))
    {
      i=(frame->right-frame->left-1-l)/2+1;
      _cpoke(' ',frame->left+i-1,frame->top,frame->tcolor,frame->tcolor_attr,frame->btcolor,frame->btcolor_attr);
      _spoke(frame->title,frame->left+i,frame->top,frame->tcolor,frame->tcolor_attr,frame->btcolor,frame->btcolor_attr);
      _cpoke(' ',frame->left+i+l,frame->top,frame->tcolor,frame->tcolor_attr,frame->btcolor,frame->btcolor_attr);
    }
}
void _ch_frame_mapping(FRAME *frame)
{
  unsigned char type[8][2];
  int i,l;
  type[0][0]=0xa2;type[1][0]=0xa2;type[2][0]=0xa2;
  type[0][1]=0x7a;type[1][1]=0x77;type[2][1]=0x7b;
  type[3][0]=0xa2;                type[4][0]=0xa2;
  type[3][1]=0x78;                type[4][1]=0x78;
  type[5][0]=0xa2;type[6][0]=0xa2;type[7][0]=0xa2;
  type[5][1]=0x7c;type[6][1]=0x77;type[7][1]=0x7d;
  _cpoke(type[0][0],frame->left,frame->top,frame->color,frame->attr,frame->back_color,frame->back_attr);
  _cpoke(type[0][1],frame->left+1,frame->top,frame->color,frame->attr,frame->back_color,frame->back_attr);
//
  _cpoke(type[2][1],frame->right,frame->top,frame->color,frame->attr,frame->back_color,frame->back_attr);
  _cpoke(type[2][0],frame->right-1,frame->top,frame->color,frame->attr,frame->back_color,frame->back_attr);
//
  _cpoke(type[5][0],frame->left,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
  _cpoke(type[5][1],frame->left+1,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
//
  _cpoke(type[7][1],frame->right,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
  _cpoke(type[7][0],frame->right-1,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);

  for(i=frame->left+2;i<frame->right-1;i+=2)
    {
      _cpoke(type[1][0],i,frame->top,frame->color,frame->attr,frame->back_color,frame->back_attr);
      _cpoke(type[1][1],i+1,frame->top,frame->color,frame->attr,frame->back_color,frame->back_attr);
//
      _cpoke(type[6][0],i,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
      _cpoke(type[6][1],i+1,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);

    }
  for(i=frame->top+1;i<frame->bottom;i++)
    {
      _cpoke(type[3][0],frame->left,i,frame->color,frame->attr,frame->back_color,frame->back_attr);
      _cpoke(type[3][1],frame->left+1,i,frame->color,frame->attr,frame->back_color,frame->back_attr);
//
      _cpoke(type[4][1],frame->right,i,frame->color,frame->attr,frame->back_color,frame->back_attr);
      _cpoke(type[4][0],frame->right-1,i,frame->color,frame->attr,frame->back_color,frame->back_attr);

    }
  l=strlen(frame->title);
  if(l==0)
  return;
  if((l+2)<=(frame->right-frame->left-3))
  {
  if(l%2)
    {
      i=(frame->right-frame->left-1-l)/2+1;
      _cpoke(' ',frame->left+i-1,frame->top,frame->tcolor,frame->tcolor_attr,frame->btcolor,frame->btcolor_attr);
      _spoke(frame->title,frame->left+i,frame->top,frame->tcolor,frame->tcolor_attr,frame->btcolor,frame->btcolor_attr);
      _cpoke(' ',frame->left+i+l,frame->top,frame->tcolor,frame->tcolor_attr,frame->btcolor,frame->btcolor_attr);

    }
  else
    {
      i=(frame->right-frame->left-1-l)/2+1;
      _cpoke(' ',frame->left+i-1,frame->top,frame->tcolor,frame->tcolor_attr,frame->btcolor,frame->btcolor_attr);
      _spoke(frame->title,frame->left+i,frame->top,frame->tcolor,frame->tcolor_attr,frame->btcolor,frame->btcolor_attr);
      _cpoke(' ',frame->left+i+l,frame->top,frame->tcolor,frame->tcolor_attr,frame->btcolor,frame->btcolor_attr);
    }
  }
}

void _frame_mapping2(FRAME *frame,int size,int count,int xx,int yy)
{
  unsigned char type[8];
  int i,l,j,k,m,o,p;
  char s[6];
  char s0[6];
  char s1[6];
  k=frame->ftype;
  j=frame->color;
  m=frame->attr;
  if(size==2)
  {
    k=SS;
    j=2;
  }
  if(size==3)
  {
    k=SS;
    j=7;
    m=0;
  }
  switch(k)
    {
      case SS :
		type[0]='\xda';type[1]='\xc4';type[2]='\xbf';
		type[3]='\xb3';               type[4]='\xb3';
		type[5]='\xc0';type[6]='\xc4';type[7]='\xd9';
		break;
      case DD :
		type[0]='\xc9';type[1]='\xcd';type[2]='\xbb';
		type[3]='\xba';               type[4]='\xba';
		type[5]='\xc8';type[6]='\xcd';type[7]='\xbc';
		break;
      case SD :
		type[0]='\xd6';type[1]='\xc4';type[2]='\xb7';
		type[3]='\xba';               type[4]='\xba';
		type[5]='\xd3';type[6]='\xc4';type[7]='\xbd';
		break;
      case DS :
		type[0]='\xd5';type[1]='\xcd';type[2]='\xb8';
		type[3]='\xb3';               type[4]='\xb3';
		type[5]='\xd4';type[6]='\xcd';type[7]='\xbe';
		break;
      default :
		type[0]='\\';type[1]='\xc4';type[2]='/';
		type[3]='\xb3';               type[4]='\xb3';
		type[5]='/';type[6]='\xc4';type[7]='\\';
    }
  _cpoke(type[0],frame->left,frame->top,j,m,frame->back_color,frame->back_attr);
  _cpoke(type[2],frame->right,frame->top,j,m,frame->back_color,frame->back_attr);
  _cpoke(type[5],frame->left,frame->bottom,j,m,frame->back_color,frame->back_attr);
  _cpoke(type[7],frame->right,frame->bottom,j,m,frame->back_color,frame->back_attr);
  for(i=frame->left+1;i<frame->right;i++)
    {
      _cpoke(type[1],i,frame->top,j,m,frame->back_color,frame->back_attr);
      _cpoke(type[6],i,frame->bottom,j,m,frame->back_color,frame->back_attr);
    }
  for(i=frame->top+1;i<frame->bottom;i++)
    {
      _cpoke(type[3],frame->left,i,j,m,frame->back_color,frame->back_attr);
      _cpoke(type[4],frame->right,i,j,m,frame->back_color,frame->back_attr);
    }
    if(size!=2)
    {
     if(size!=3)
     {
  _cpoke(0x5b,frame->left+2,frame->top,j,m,frame->back_color,frame->back_attr);
  _cpoke(0xfe,frame->left+3,frame->top,2,m,frame->back_color,frame->back_attr);
  _cpoke(0x5d,frame->left+4,frame->top,j,m,frame->back_color,frame->back_attr);
  _cpoke(0x5b,frame->right-4,frame->top,j,m,frame->back_color,frame->back_attr);
  if(size==1)
 _cpoke(0x18,frame->right-3,frame->top,2,m,frame->back_color,frame->back_attr);
  if(size==0)
  _cpoke(0x12,frame->right-3,frame->top,2,m,frame->back_color,frame->back_attr);
  _cpoke(0x5d,frame->right-2,frame->top,j,m,frame->back_color,frame->back_attr);
     }
    itoa(count,s,10);
  _spoke(s,frame->right-6,frame->top,j,m,frame->back_color,frame->back_attr);
  l=strlen(frame->title);
  if(l!=0)
  {
  if((l+2)<=(frame->right-frame->left-1))
    {
      i=(frame->right-frame->left-1-l)/2+1;
      _cpoke(' ',frame->left+i-1,frame->top,j,m,frame->btcolor,frame->btcolor_attr);
      _spoke(frame->title,frame->left+i,frame->top,j,m,frame->btcolor,frame->btcolor_attr);
      _cpoke(' ',frame->left+i+l,frame->top,j,m,frame->btcolor,frame->btcolor_attr);
    }
   }
   if(xx!=NULL)
   {
   itoa(xx,s0,10);
   itoa(yy,s1,10);
	o=strlen(s0);
	p=strlen(s1);
      _cpoke(' ',frame->left+6-o,frame->bottom,j,m,frame->back_color,frame->back_attr);
      _spoke(s0,frame->left+7-o,frame->bottom,j,m,frame->back_color,frame->back_attr);
      _cpoke(':',frame->left+7,frame->bottom,j,m,frame->back_color,frame->back_attr);
      _spoke(s1,frame->left+8,frame->bottom,j,m,frame->back_color,frame->back_attr);
      _cpoke(' ',frame->left+8+p,frame->bottom,j,m,frame->back_color,frame->back_attr);
     }
}
}

void _frame_bo_mapping(FRAME *frame,char *xx,char *yy)
{
  unsigned char type;
  int i,l;
  switch(frame->ftype)
    {
      case SS :
                type='\xc4';
		break;
      case DD :

		type='\xcd';
                break;
      case SD :
		type='\xc4';
                break;
      case DS :
		type='\xcd';
		break;
      default :
		type='\xc4';
    }

  for(i=frame->left+1;i<frame->right;i++)
    {
      _cpoke(type,i,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
    }
        l=strlen(xx);
	i=strlen(yy);
      _cpoke(' ',frame->left+6-l,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
      _spoke(xx,frame->left+7-l,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
      _cpoke(':',frame->left+7,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
      _spoke(yy,frame->left+8,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
      _cpoke(' ',frame->left+8+i,frame->bottom,frame->color,frame->attr,frame->back_color,frame->back_attr);
}
void _window_move(WINDOW *wnd,int shadow,FRAME *frame)
{
  union KB key;
  int onoff;
  int llmt,tlmt,rlmt,dlmt;
  if(frame)
    {
      onoff=FRAMEON;
      llmt=2;
      tlmt=2;
      rlmt=79;
      dlmt=24;
    }
  else
    {
      onoff=FRAMEOFF;
      llmt=1;
      tlmt=1;
      rlmt=80;
      dlmt=25;
    }
  while(1)
    {
      if(onoff)
      _frame_mapping(frame);
      key.i=bioskey(0);
      if(key.ch[0])
        switch(key.ch[0])
          {
	    case CR:
            case ESC:
	    return;
          }
      else
	{
	  switch(key.ch[1])
	    {
	      case UP:
		       if(wnd->top>tlmt)
			 {
                           _window_close(wnd,RESTORE);
                           wnd->top--;
			   wnd->bottom--;
			   if(onoff)
			     {
			       frame->top--;
                               frame->bottom--;
                             }
			   _window_open(wnd,RESTORE);
			   if(shadow==SHADOW)
			     _window_shadow(wnd,onoff);
                         }
                       break;
	      case DOWN:
		       if(wnd->bottom<dlmt)
			 {
			   _window_close(wnd,RESTORE);
                           wnd->top++;
			   wnd->bottom++;
			   if(onoff)
                             {
                               frame->top++;
			       frame->bottom++;
			     }
			   _window_open(wnd,RESTORE);
			   if(shadow==SHADOW)
                             _window_shadow(wnd,onoff);
                         }
                       break;
	      case LEFT:
		       if(wnd->left>llmt)
                         {
                           _window_close(wnd,RESTORE);
			   wnd->left--;
			   wnd->right--;
			   if(onoff)
			     {
                               frame->left--;
			       frame->right--;
			     }
                           _window_open(wnd,RESTORE);
			   if(shadow==SHADOW)
			     _window_shadow(wnd,onoff);
			 }
		       break;
	      case RIGHT:
                       if(wnd->right<rlmt)
                         {
			   _window_close(wnd,RESTORE);
			   wnd->right++;
                           wnd->left++;
                           if(onoff)
			     {
			       frame->right++;
			       frame->left++;
			     }
			   _window_open(wnd,RESTORE);
                           if(shadow==SHADOW)
			     _window_shadow(wnd,onoff);
			 }
                       break;
            }
	}
    }
}

void _window_fixed(WINDOW *wnd,char *str[],int color,int attr,int back_color,int back_attr)
{
  int x,y,t;
  char *substr;
  for(y=wnd->top,t=0;y<=wnd->bottom && str[t]!=NULL;y++,t++)
    {
      substr=str[t];
      for(x=wnd->left;x<=wnd->right && *substr!=NULL && *substr!='\n';x++,substr++)
	_cpoke(*substr,x,y,color,attr,back_color,back_attr);
       for(;x<=wnd->right;x++)
	_cpoke(' ',x,y,color,attr,back_color,back_attr);
    }
  for(;y<=wnd->bottom;y++)
    for(x=wnd->left;x<=wnd->right;x++)
      _cpoke(' ',x,y,color,attr,back_color,back_attr);
}
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
void _window_file_fixed(WINDOW *wnd,FILE *fp,int color,int attr,int back_color,int back_attr)
{
  int x,y,t,z;
  unsigned char s;
  if(fp==NULL)
  {
  printf("the fill can't be opened");
  return;
  }
  x=wnd->left;
  y=wnd->top;
  while(!feof(fp))
    {
       s=fgetc(fp);
       while(s=='\n')
	 {
	   for(;x<=wnd->right;x++)
             _cpoke(' ',x,y,color,attr,back_color,back_attr);
           x=wnd->left;
	   y++;
	   if(y>wnd->bottom)
	     return;
	   if(feof(fp))
             return;
	   s=fgetc(fp);
         }
       while(s==9)
         {
           z=x;
           for(;z<=((x-1)/8)*8+9&&z<=wnd->right;z++)
	     _cpoke(' ',z,y,color,attr,back_color,back_attr);
	   x=((x-1)/8)*8+9;
	   if(feof(fp))
	   return;
           s=fgetc(fp);
	 }
       if(x<=wnd->right)
         _cpoke(s,x,y,color,attr,back_color,back_attr);
       x++;
    }
  for(;y<=wnd->bottom;y++)
    {
      for(;x<=wnd->right;x++)
        _cpoke(' ',x,y,color,attr,back_color,back_attr);
      x=wnd->left;
    }
}

void _window_file_fixed2(WINDOW *wnd,FILE *fp,int offset,int color,int attr,int back_color,int back_attr)
{
  int x,y,t,z,x_real,i;
  unsigned char s;
  if(fp==NULL)
  {
  printf("the fill can't be opened");
  return;
  }
  x_real=0;
  y=wnd->top;
  while(!feof(fp))
    {
      s=fgetc(fp);
      if(s=='\n')
         {
           x=x_real+wnd->left-offset;
           for(;x<=wnd->right;x++)
	     if(x>=wnd->left)
             {
	     _cpoke(' ',x,y,color,attr,back_color,back_attr);
             }
	   x_real=0;
	   y++;
	   if(y>wnd->bottom)
	     return;
          continue;
	 }
       if(s==9)
         {
           z=x_real;
	   for(;z<=((x_real/8)*8+7)&&z+wnd->left-offset<=wnd->right;z++)
	       if((z-offset)>=0)
	       _cpoke(' ',z+wnd->left-offset,y,color,attr,back_color,back_attr);
		 x_real=z;
                 continue;

         }
       if(x_real+wnd->left-offset<=wnd->right)
       {
         if(x_real-offset>=0)
         _cpoke(s,x_real+wnd->left-offset,y,color,attr,back_color,back_attr);
	  x_real++;
       }
    }
    x=x_real+wnd->left-offset;
    if(x<wnd->left)
    x=wnd->left;
  for(;y<=wnd->bottom;y++)
    {
      for(;x<=wnd->right;x++)
	_cpoke(' ',x,y,color,attr,back_color,back_attr);
      x=wnd->left;
    }
}


void _window_size(WINDOW *wnd,int shadow,FRAME *frame,char *str[],
		  int color,int attr,int back_color,int back_attr)
{
  union KB key;
  int onoff;
  int llmt,tlmt,rlmt,dlmt;
  if(frame)
    {
      onoff=FRAMEON;
      llmt=2;
      tlmt=2;
      rlmt=79;
      dlmt=24;
    }
  else
    {
      onoff=FRAMEOFF;
      llmt=1;
      tlmt=1;
      rlmt=80;
      dlmt=25;
    }
  while(1)
    {
      _window_fixed(wnd,str,color,attr,back_color,back_attr);
      if(onoff)
	_frame_mapping(frame);
      key.i=bioskey(0);
      if(key.ch[0])
	switch(key.ch[0])
	  {
	    case CR:
            case ESC:
            return;
	  }
      else
	{
	  switch(key.ch[1])
            {
              case UP:
		       if((wnd->bottom-wnd->top+2)>tlmt)
			 {
                           _window_close(wnd,RESTORE);
                           wnd->bottom--;
                           if(onoff)
			     {
			       frame->bottom--;
			     }
			   _window_open(wnd,NORESTORE);
                           if(shadow==SHADOW)
			     _window_shadow(wnd,onoff);
			 }
                       break;
              case DOWN:
		       if(wnd->bottom<dlmt)
			 {
			   _window_close(wnd,RESTORE);
			   wnd->bottom++;
                           if(onoff)
                             {
                               frame->bottom++;
			     }
			   _window_open(wnd,NORESTORE);
                           if(shadow==SHADOW)
                             _window_shadow(wnd,onoff);
			 }
		       break;
	      case LEFT:
		       if((wnd->right-wnd->left)>llmt)
			 {
			   _window_close(wnd,RESTORE);
			   wnd->right--;
                           if(onoff)
			     {
			       frame->right--;
			     }
			   _window_open(wnd,NORESTORE);
			   if(shadow==SHADOW)
                             _window_shadow(wnd,onoff);
                         }
                       break;
	      case RIGHT:
                       if(wnd->right<rlmt)
                         {
			   _window_close(wnd,RESTORE);
			   wnd->right++;
			   if(onoff)
			     {
			       frame->right++;
                             }
			   _window_open(wnd,NORESTORE);
			   if(shadow==SHADOW)
                             _window_shadow(wnd,onoff);
                         }
		       break;
	    }
	}
    }
}
void _window_file_size(WINDOW *wnd,int shadow,FRAME *frame,FILE *fp,
                  int color,int attr,int back_color,int back_attr)
{
  union KB key;
  int onoff;
  int llmt,tlmt,rlmt,dlmt;
  fpos_t offset;
  if(fp==NULL)
  {
  printf("the fill can't be opened");
  return;
  }
  fgetpos(fp,&offset);
  if(frame)
    {
      onoff=FRAMEON;
      llmt=2;
      tlmt=2;
      rlmt=79;
      dlmt=24;
    }
  else
    {
      onoff=FRAMEOFF;
      llmt=1;
      tlmt=1;
      rlmt=80;
      dlmt=25;
    }
  while(1)
    {
      fsetpos(fp,&offset);
      _window_file_fixed(wnd,fp,color,attr,back_color,back_attr);
      if(onoff)
        _frame_mapping(frame);
      key.i=bioskey(0);
      if(key.ch[0])
	switch(key.ch[0])
	  {
            case CR:
	    case ESC:
            return;
	  }
      else
        {
          switch(key.ch[1])
	    {
	      case UP:
		       if((wnd->bottom-wnd->top+2)>tlmt)
			 {
                           _window_close(wnd,RESTORE);
			   wnd->bottom--;
			   if(onoff)
                             {
                               frame->bottom--;
			     }
			   _window_open(wnd,NORESTORE);
			   if(shadow==SHADOW)
			     _window_shadow(wnd,onoff);
                         }
                       break;
              case DOWN:
		       if(wnd->bottom<dlmt)
                         {
                           _window_close(wnd,RESTORE);
			   wnd->bottom++;
			   if(onoff)
			     {
			       frame->bottom++;
			     }
                           _window_open(wnd,NORESTORE);
			   if(shadow==SHADOW)
			     _window_shadow(wnd,onoff);
			 }
                       break;
	      case LEFT:
		       if((wnd->right-wnd->left)>llmt)
			 {
			   _window_close(wnd,RESTORE);
                           wnd->right--;
                           if(onoff)
                             {
			       frame->right--;
                             }
			   _window_open(wnd,NORESTORE);
                           if(shadow==SHADOW)
			     _window_shadow(wnd,onoff);
			 }
		       break;
	      case RIGHT:
                       if(wnd->right<rlmt)
			 {
			   _window_close(wnd,RESTORE);
                           wnd->right++;
                           if(onoff)
			     {
			       frame->right++;
			     }
			   _window_open(wnd,NORESTORE);
                           if(shadow==SHADOW)
                             _window_shadow(wnd,onoff);
                         }
		       break;
	    }
        }
    }
}

void _window_bar(WINDOW *wnd,float loc)
{
  if((wnd->bottom-wnd->top+1)<=3)
  return;
  int bar,b;
  bar=((wnd->bottom-1.0)-(wnd->top+1.0)+1)*loc;
  for(b=wnd->top+1;b<=wnd->bottom-1;b++)
    _cpoke(176,wnd->right+1,b,LIGHTGRAY,NORM,BLUE,NORM);
     {
      _cpoke(176,wnd->right+1,wnd->top+1+bar,LIGHTGRAY,HIGH,RED,HIGH);
      _cpoke(24,wnd->right+1,wnd->top,BLACK,NORM,GREEN,HIGH);
      _cpoke(25,wnd->right+1,wnd->bottom,BLACK,NORM,GREEN,HIGH);
    }
}

void _window_page(WINDOW *wnd,char *str[],int color,int attr,int back_color,int back_attr)
{
  union KB key;
  int jump,t,total_item;
  float loc;
  for(total_item=0;str[total_item]!=NULL;total_item++);
  t=0;
  jump=wnd->bottom-wnd->top+1;
  while(1)
    {
      _window_fixed(wnd,&str[t],color,attr,back_color,back_attr);
      loc=(float)t/(total_item-jump+1);
      if(loc>=1)
      loc=0.99;
      _window_bar(wnd,loc);
      key.i=bioskey(0);
      if(key.ch[0])
        switch(key.ch[0])
	  {
	    case CR:
            case ESC:
            return;
          }
      else
	{
	  switch(key.ch[1])
	    {
              case PGUP:
			 t=t-jump;
			 if(t<0) t=0;
                         break;
              case PGDN:
			  if(t+jump>=total_item)
			  break;
			   t=t+jump;
			    break;
              case HOME:
			 t=0;
                         break;
	      case END:
                         t=total_item+1-jump;
                         if(t<0) t=0;
                         break;
	      case UP:
			 t--;
			 if(t<0) t=0;
			 break;
              case DOWN:

			 if(t>(total_item-jump)) break;
                         if(t<0) t=0;
                         t=t++;
			 break;
	    }
	}
    }
}
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
void _window_file_page(WINDOW *wnd,FILE *fp,FRAME *frame,int color,int attr,int back_color,int back_attr)
{
  union KB key;
  int jump,t,x,from=0,total_item=1;
  float loc=0.0;
  unsigned char s;
  char ss[5],tt[5];
  fpos_t offset[2000];
  fseek(fp,0,0);
  fgetpos(fp,&offset[0]);
  t=0;x=1;
  while(!feof(fp))
    {
      if(fgetc(fp)=='\n')
      {
	total_item++;
	if(total_item>=2000)
	{
        printf("The fill is too large");
        return;
        }
       fgetpos(fp,&offset[x]);
       x++;
      }
    }
  jump=wnd->bottom-wnd->top+1;
  fsetpos(fp,&offset[0]);
  _window_file_fixed2(wnd,fp,from,color,attr,back_color,back_attr);
  while(1)
    {
      loc=(float)t/(total_item-jump+1);
      if(loc>=1)
      loc=0.99;
      _window_bar(wnd,loc);
      itoa(t+1,ss,10);
      itoa(from+1,tt,10);
      _frame_bo_mapping(frame,ss,tt);
       key.i=bioskey(0);
      if(key.ch[0])
        switch(key.ch[0])
          {
	    case CR:
            case ESC:
            return;
          }
      else
	{
	  switch(key.ch[1])
	    {
              case PGUP:
			 t=t-jump+1;
	      if(t<0)
                {
                   t=0;
		}
		  fsetpos(fp,&offset[t]);
  _window_file_fixed2(wnd,fp,from,color,attr,back_color,back_attr);

                         break;
              case PGDN:
                        if((t+jump-1)>=total_item)
			  break;
                    t=t+jump-1;
                   fsetpos(fp,&offset[t]);
  _window_file_fixed2(wnd,fp,from,color,attr,back_color,back_attr);
			     break;
	      case HOME:
			 t=0;
			 from=0;
                  fsetpos(fp,&offset[t]);
  _window_file_fixed2(wnd,fp,from,color,attr,back_color,back_attr);
			 break;
              case END:
                         t=total_item+1-jump;
			 if(t<0) t=0;
			 from=0;
		  fsetpos(fp,&offset[t]);
  _window_file_fixed2(wnd,fp,from,color,attr,back_color,back_attr);
                         break;
              case UP:
                         t--;
			 if(t<0) t=0;
                  fsetpos(fp,&offset[t]);
  _window_file_fixed2(wnd,fp,from,color,attr,back_color,back_attr);
                         break;
	      case DOWN:

			 if(t>(total_item-jump)) break;
			 if(t<0) t=0;
			 t=t++;
		  fsetpos(fp,&offset[t]);
  _window_file_fixed2(wnd,fp,from,color,attr,back_color,back_attr);
                         break;
	      case LEFT:
			from--;
			if(from<0)
			from=0;
		  fsetpos(fp,&offset[t]);
  _window_file_fixed2(wnd,fp,from,color,attr,back_color,back_attr);
                        break ;
              case RIGHT:
			from++;
                  fsetpos(fp,&offset[t]);
  _window_file_fixed2(wnd,fp,from,color,attr,back_color,back_attr);
                        break;
	    }
	}
    }
}

MENU *_menu_create(struct element *table[],int pcolor,int pattr,
		   int pback_color,int pback_attr,int color,int attr,
		   int back_color,int back_attr)
{
MENU *menu;
menu=(MENU *)malloc(sizeof(MENU));
menu->table=table;
menu->first=0;
menu->now=0;
menu->color=color;
menu->attr=attr;
menu->back_color=back_color;
menu->back_attr=back_attr;
menu->pcolor=pcolor;
menu->pattr=pattr;
menu->pback_color=pback_color;
menu->pback_attr=pback_attr;
menu->x=0;
menu->y=0;
menu->count=0;
while(menu->table[menu->count])
menu->count++;
return menu;
}
void _menu_mapping(WINDOW *wnd,MENU *menu)
{
  int row,col;
  int i,j,t,n;
  char *s;
  row=wnd->bottom-wnd->top+1;
  col=wnd->right-wnd->left+1;
  for(j=0;j<row;j++)
    for(i=0;i<col;i++)
      _cpoke(32,wnd->left+i,wnd->top+j,0,0,wnd->color,wnd->attr);
  col=(wnd->right-wnd->left+1)/strlen(menu->table[0]->chart);
  for(i=0,t=menu->first;col>0 && i<col && menu->table[t]!=NULL;i++)
    for(j=0;j<row && menu->table[t]!=NULL;j++,t++)
      {
	_spoke(menu->table[t]->chart,wnd->left+strlen(menu->table[0]->chart)*i,
	       wnd->top+j,menu->color,menu->attr,menu->back_color,menu->back_attr);
	n=wnd->left+strlen(menu->table[0]->chart)*i;
	for(s=menu->table[t]->chart;*s!=menu->table[t]->charpoint && *s!=NULL;s++,n++);
        if (*s!=NULL)
          _cpoke(*s,n,wnd->top+j,menu->pcolor,menu->pattr,menu->pback_color,menu->pback_attr);
      }
   i=wnd->left+strlen(menu->table[0]->chart)*i;
   for(col=i,j=0;j<row&&menu->table[t]!=NULL;j++,t++)
     for(s=menu->table[t]->chart,i=col;i<=wnd->right&&*s!=NULL;s++,i++)
       {
         _cpoke(*s,i,wnd->top+j,menu->color,menu->attr,menu->back_color,menu->back_attr);
         if(*s==menu->table[t]->charpoint)
	 _cpoke(*s,i,wnd->top+j,menu->pcolor,menu->pattr,menu->pback_color,menu->pback_attr);

       }
}
void _menu_mapping2(WINDOW *wnd,MENU *menu)
{
  int row,col;
  int i,j,t,n;
  char *s;
  row=wnd->bottom-wnd->top+1;
  col=wnd->right-wnd->left+1;
  for(j=0;j<row;j++)
    for(i=0;i<col;i++)
      _cpoke(32,wnd->left+i,wnd->top+j,0,0,wnd->color,wnd->attr);
  col=(wnd->right-wnd->left+1)/strlen(menu->table[0]->chart);
  for(i=0,t=menu->first;col>0 && i<col && menu->table[t]!=NULL;i++)
    for(j=0;j<row && menu->table[t]!=NULL;j++,t++)
      {
	_spoke(menu->table[t]->chart,wnd->left+strlen(menu->table[0]->chart)*i,
               wnd->top+j,menu->color,menu->attr,menu->back_color,menu->back_attr);
	n=wnd->left+strlen(menu->table[0]->chart)*i;
        for(s=menu->table[t]->chart;*s!=menu->table[t]->charpoint && *s!=NULL;s++,n++);
        if (*s!=NULL)
	  _cpoke(*s,n,wnd->top+j,menu->pcolor,menu->pattr,menu->pback_color,menu->pback_attr);
      }
   i=wnd->left+strlen(menu->table[0]->chart)*i;
   for(col=i,j=0;j<row&&menu->table[t]!=NULL;j++,t++)
     for(s=menu->table[t]->chart,i=col;i<=wnd->right&&*s!=NULL;s++,i++)
       {
	 _cpoke(*s,i,wnd->top+j,menu->color,menu->attr,menu->back_color,menu->back_attr);
	 if(*s==menu->table[t]->charpoint)
	 _cpoke(*s,i,wnd->top+j,menu->pcolor,menu->pattr,menu->pback_color,menu->pback_attr);

       }
}
void _menu_mapping3(WINDOW *wnd,MENU *menu)
{
  int row,col;
  int i,j,t,n;
  int v=3;
  char *s;
  row=wnd->bottom-wnd->top+1;
  col=wnd->right-wnd->left-1;
  for(j=0;j<row;j++)
    for(i=0;i<col;i++)
      _cpoke(32,wnd->left+i+1,wnd->top+j,0,0,wnd->color,wnd->attr);
  col=(wnd->right-wnd->left+1)/strlen(menu->table[0]->chart);
  for(i=0,t=menu->first;col>0 && i<col && menu->table[t]!=NULL;i++)
    for(j=0;j<row && menu->table[t]!=NULL;j++,t++)
      {
	_spoke(menu->table[t]->chart,wnd->left+strlen(menu->table[0]->chart)*i+v,
	       wnd->top+j,menu->color,menu->attr,menu->back_color,menu->back_attr);
      }
}
void _menu_mapping4(int x_t,int y_t,int x_d,int y_d,MENU *menu)
{
  int row,col;
  int i,j,t,n;
  char *s;
  int v=3;
  row=y_d-y_t+1;
  col=x_d-x_t+1;
  for(j=0;j<row;j++)
    for(i=0;i<col;i++)
      _cpoke(' ',x_t+i,y_t+j,0,0,0,0);
  col=1;//(wnd->right-wnd->left+1)/strlen(menu->table[0]->chart);
  for(i=0,t=menu->first;col>0 && i<col && menu->table[t]!=NULL;i++)
    for(j=0;j<row && menu->table[t]!=NULL;j++,t++)
      {
	_spoke(menu->table[t]->chart,x_t+v,
	       y_t+j,7,1,0,0);//menu->color,menu->attr,menu->back_color,menu->back_attr);
      }
}

void _menu_size(WINDOW *wnd,int shadow,MENU *menu,FRAME *frame)
{
  union KB key;
  int onoff;
  int llmt,tlmt,rlmt,dlmt;
  if(frame)
    {
      onoff=FRAMEON;
      llmt=2;
      tlmt=2;
      rlmt=79;
      dlmt=24;
    }
  else
    {
      onoff=FRAMEOFF;
      llmt=1;
      tlmt=1;
      rlmt=80;
      dlmt=25;
    }
  while(1)
    {
      _menu_mapping(wnd,menu);
      if(onoff)
        _frame_mapping(frame);
      key.i=bioskey(0);
      if(key.ch[0])
        switch(key.ch[0])
          {
	    case CR:
	    case ESC:
	    return;
	  }
      else
	{
	  switch(key.ch[1])
	    {
              case UP:
                       if((wnd->bottom-wnd->top+2)>tlmt)
			 {
			   _window_close(wnd,RESTORE);
			   wnd->bottom--;
                           if(onoff)
			     {
                               frame->bottom--;
			     }
			   _window_open(wnd,NORESTORE);
                           if(shadow==SHADOW)
                             _window_shadow(wnd,onoff);
			 }
                       break;
	      case DOWN:
		       if(wnd->bottom<dlmt)
                         {
			   _window_close(wnd,RESTORE);
			   wnd->bottom++;
			   if(onoff)
                             {
                               frame->bottom++;
			     }
			   _window_open(wnd,NORESTORE);
			   if(shadow==SHADOW)
                             _window_shadow(wnd,onoff);
			 }
                       break;
	      case LEFT:
		       if((wnd->right-wnd->left)>llmt)
                         {
			   _window_close(wnd,RESTORE);
			   wnd->right--;
                           if(onoff)
			     {
			       frame->right--;
                             }
			   _window_open(wnd,NORESTORE);
			   if(shadow==SHADOW)
			     _window_shadow(wnd,onoff);
                         }
                       break;
	      case RIGHT:
		       if(wnd->right<rlmt)
			 {
                           _window_close(wnd,RESTORE);
			   wnd->right++;
                           if(onoff)
			     {
			       frame->right++;
			     }
                           _window_open(wnd,NORESTORE);
			   if(shadow==SHADOW)
                             _window_shadow(wnd,onoff);
			 }
		       break;
            }
	}
    }
}
int _menu_roll_fixed(WINDOW *wnd,MENU  *menu,int bar, int color, int attr,  int back_color, int back_attr)
{
  union KB key          ;
  int t,row,col,len,hi,n        ;
  char *s               ;
  float rate            ;
  len=strlen(menu->table[0]->chart)  ;
  hi =wnd->bottom-wnd->top         ;
  _menu_mapping2(wnd,menu);
  while (1)
    {
      _spoke(menu->table[menu->now]->reverse,
      wnd->left+menu->x+menu->table[menu->now]->column,
      wnd->top+menu->y,color,attr,
      back_color,back_attr)  ;
 for(s=menu->table[menu->now]->reverse,n=0;*s!=menu->table[menu->now]->charpoint && *s!=EOS;s++,n++);
      if(*s!=NULL)
      _cpoke(*s,wnd->left+menu->x+n+menu->table[menu->now]->column,wnd->top+menu->y,menu->pcolor,menu->pattr,back_color,back_attr);
      if(bar)
	{
          rate=(float) (menu->now+1)/menu->count;
          if(menu->now==0)
	  rate=0;
	  if(rate==1)
	  rate=0.99;
          _window_bar(wnd,rate)  ;
	}
      key.i=bioskey(0)   ;
      if (key.ch[0])
	{
          switch(key.ch[0])
            {
	      case     CR        :
              return menu->now  ;
	      case     ESC  :
	      return -1  ;
              default:
		row=menu->y   ;   col=menu->x   ;
		for(t=0,menu->x=0,menu->y=0;
		menu->table[t]!=NULL;t++,menu->y++)
                  {
                    if(wnd->top+menu->y>wnd->bottom)
		  {
		    menu->y=0  ;
		    menu->x+=len  ;
                  }
	      if(toupper(menu->table[t]->charpoint)==toupper(key.ch[0]))
		{
		  _spoke(menu->table[menu->now]->chart,wnd->left+col,
		  wnd->top+row,menu->color,menu->attr,
                  menu->back_color,menu->back_attr)  ;
                  n=wnd->left+col  ;
		  for(s=menu->table[menu->now]->chart;
                  *s!=menu->table[menu->now]->charpoint && *s!=NULL;s++,n++)  ;
		  if(*s!=NULL)
		    _cpoke(*s,n,wnd->top+row,menu->pcolor,menu->pattr, menu->pback_color,menu->pback_attr)      ;
                  menu->now = t  ;
		  _spoke(menu->table[menu->now]->reverse, wnd->left+menu->x+menu->table[menu->now]->column,
		  wnd->top+menu->y,color,attr, back_color,back_attr)  ;
		  return menu->now  ;
                }
            }
	  menu->y=row    ;   menu->x=col   ;
	}
    }
      else
	{
          _spoke(menu->table[menu->now]->chart,
	  wnd->left+menu->x,wnd->top+menu->y,
	  menu->color,menu->attr,
          menu->back_color,menu->back_attr)  ;
          n=wnd->left+menu->x  ;
	  for(s=menu->table[menu->now]->chart;
          *s!=menu->table[menu->now]->charpoint && *s!=NULL;s++,n++)  ;
	  if(*s!=NULL)
	    _cpoke(*s,n,wnd->top+menu->y,menu->pcolor,menu->pattr, menu->pback_color,menu->pback_attr)  ;
          switch (key.ch[1])
	    {
	      case PGUP:
	      case HOME:
                menu->now=0  ;
                menu->x=0  ;
		menu->y=0  ;
		break  ;
	      case PGDN:
	      case END :
		menu->now=menu->count-1  ;
                col=menu->count/(hi+1)  ;
		menu->y=menu->count-(hi+1)*col-1  ;
		menu->x=len*col  ;
                if(menu->y<0)
                  {
		    menu->y=hi  ;
                    menu->x-=len  ;
		  }
		break  ;
              case LEFT:
		if(menu->now==0)
		  {
		    menu->now=menu->count-1  ;
                    col=menu->count/(hi+1)  ;
                    menu->y=menu->count-(hi+1)*col-1  ;
		    menu->x=len*col  ;
		    if(menu->y<0)
		      {
                        menu->y=hi  ;
			menu->x-=len  ;
                      }
		  }
		else
                  if((menu->now-(hi+1))>=0)
                    {
		      menu->now-=(hi+1)  ;
                      menu->x-=len  ;
		    }
		break  ;
              case RIGHT:
		if(menu->now==(menu->count-1))
		  {
		    menu->now=0  ;
                    menu->x  =0  ;
                    menu->y  =0  ;
		  }
		else
		  if(menu->count>(menu->now+hi+1))
                    {
		      menu->now+=(hi+1)  ;
                      menu->x+=len      ;
		    }
		break   ;
              case UP :
                if(menu->now==0)
		  {
                    menu->now=menu->count-1  ;
		    col=menu->count/(hi+1)  ;
		    menu->y=menu->count-(hi+1)*col-1  ;
                    menu->x=len*col  ;
		    if(menu->y<0)
		      {
			menu->y=hi  ;
                        menu->x-=len  ;
                      }
		  }
		else
		  if(menu->y>0)
                    {
		      menu->now--  ;
                      menu->y--    ;
		    }
		  else
                    {
                      menu->now--  ;
		      menu->x-=len ;
                      menu->y=hi   ;
		    }
		break  ;
              case DOWN :
		if(menu->now==(menu->count-1))
		  {
		    menu->now=0  ;
                    menu->x  =0  ;
		    menu->y  =0  ;
		  }
		else
		  {
                    if(menu->y<hi)
		      {
                        menu->now++     ;
			menu->y++       ;
		      }
                    else
                      {
			menu->now++     ;
                        menu->y=0       ;
			menu->x+=len ;
		      }
		  }
	    }
	}
    }
}

int _menu_roll_fixed2(WINDOW *wnd,MENU  *menu,int bar, int color, int attr,  int back_color, int back_attr)
{
  union KB key          ;
  int t,row,col,len,hi,n        ;
  char *s               ;
  float rate            ;
  len=strlen(menu->table[0]->chart)  ;
  hi =wnd->bottom-wnd->top         ;
  _menu_mapping2(wnd,menu);
  while (1)
    {
      _spoke(menu->table[menu->now]->reverse,
      wnd->left+menu->x+menu->table[menu->now]->column,
      wnd->top+menu->y,color,attr,
      back_color,back_attr)  ;
 for(s=menu->table[menu->now]->reverse,n=0;*s!=menu->table[menu->now]->charpoint && *s!=EOS;s++,n++);
      if(*s!=NULL)
      _cpoke(*s,wnd->left+menu->x+n+menu->table[menu->now]->column,wnd->top+menu->y,menu->pcolor,menu->pattr,back_color,back_attr);
      if(bar)
        {
	  rate=(float) (menu->now+1)/menu->count;
	  if(menu->now==0)
	  rate=0;
	  if(rate==1)
	  rate=0.99;
          _window_bar(wnd,rate)  ;
	}
      key.i=bioskey(0)   ;
      if (key.ch[0])
        {
	  switch(key.ch[0])
            {
	      case     CR        :
	      return menu->now  ;
              case     ESC  :
	      return -1  ;
	      default:
		row=menu->y   ;   col=menu->x   ;
                for(t=0,menu->x=0,menu->y=0;
                menu->table[t]!=NULL;t++,menu->y++)
		  {
		    if(wnd->top+menu->y>wnd->bottom)
		  {
                    menu->y=0  ;
		    menu->x+=len  ;
                  }
	      if(toupper(menu->table[t]->charpoint)==toupper(key.ch[0]))
		{
                  _spoke(menu->table[menu->now]->chart,wnd->left+col,
                  wnd->top+row,menu->color,menu->attr,
		  menu->back_color,menu->back_attr)  ;
                  n=wnd->left+col  ;
		  for(s=menu->table[menu->now]->chart;
		  *s!=menu->table[menu->now]->charpoint && *s!=NULL;s++,n++)  ;
                  if(*s!=NULL)
		    _cpoke(*s,n,wnd->top+row,menu->pcolor,menu->pattr, menu->pback_color,menu->pback_attr)      ;
		  menu->now = t  ;
		  _spoke(menu->table[menu->now]->reverse, wnd->left+menu->x+menu->table[menu->now]->column,
                  wnd->top+menu->y,color,attr, back_color,back_attr)  ;
                  return menu->now  ;
		}
	    }
	  menu->y=row    ;   menu->x=col   ;
        }
    }
      else
	{
	  _spoke(menu->table[menu->now]->chart,
          wnd->left+menu->x,wnd->top+menu->y,
          menu->color,menu->attr,
	  menu->back_color,menu->back_attr)  ;
          n=wnd->left+menu->x  ;
	  for(s=menu->table[menu->now]->chart;
	  *s!=menu->table[menu->now]->charpoint && *s!=NULL;s++,n++)  ;
	  if(*s!=NULL)
	    _cpoke(*s,n,wnd->top+menu->y,menu->pcolor,menu->pattr, menu->pback_color,menu->pback_attr)  ;
	  switch (key.ch[1])
	    {
              case PGUP:
              case HOME:
		menu->now=0  ;
		menu->x=0  ;
		menu->y=0  ;
                break  ;
	      case PGDN:
              case END :
		menu->now=menu->count-1  ;
		col=menu->count/(hi+1)  ;
                menu->y=menu->count-(hi+1)*col-1  ;
                menu->x=len*col  ;
		if(menu->y<0)
                  {
		    menu->y=hi  ;
		    menu->x-=len  ;
                  }
		break  ;
	      case LEFT: return -2;
//              if(menu->now==0)
//                {
//                  menu->now=menu->count-1  ;
//                  col=menu->count/(hi+1)  ;
//                  menu->y=menu->count-(hi+1)*col-1  ;
//                  menu->x=len*col  ;
//                  if(menu->y<0)
//                    {
//                      menu->y=hi  ;
//                      menu->x-=len  ;
//                    }
//                }
//              else
//                if((menu->now-(hi+1))>=0)
//                  {
//                    menu->now-=(hi+1)  ;
//                    menu->x-=len  ;
//                  }
//              break  ;
	      case RIGHT:return -3;
//              if(menu->now==(menu->count-1))
 //               {
//                  menu->now=0  ;
//                  menu->x  =0  ;
//                  menu->y  =0  ;
//                }
//              else
//                if(menu->count>(menu->now+hi+1))
//                  {
//                    menu->now+=(hi+1)  ;
//                    menu->x+=len      ;
//                  }
//              break   ;
	      case UP :
		if(menu->now==0)
		  {
		    menu->now=menu->count-1  ;
                    col=menu->count/(hi+1)  ;
		    menu->y=menu->count-(hi+1)*col-1  ;
		    menu->x=len*col  ;
		    if(menu->y<0)
                      {
                        menu->y=hi  ;
			menu->x-=len  ;
		      }
		  }
                else
		  if(menu->y>0)
                    {
		      menu->now--  ;
		      menu->y--    ;
                    }
                  else
		    {
                      menu->now--  ;
		      menu->x-=len ;
		      menu->y=hi   ;
                    }
		break  ;
	      case DOWN :
		if(menu->now==(menu->count-1))
                  {
                    menu->now=0  ;
		    menu->x  =0  ;
		    menu->y  =0  ;
		  }
                else
		  {
                    if(menu->y<hi)
		      {
			menu->now++     ;
                        menu->y++       ;
		      }
		    else
                      {
			menu->now++     ;
			menu->y=0       ;
                        menu->x+=len ;
		      }
		  }
	    }
        }
    }
}
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
int _menu_unroll_page(WINDOW *wnd,MENU  *menu,int bar,int color, int attr,  int back_color, int back_attr)
{
  union KB key          ;
  int col,len,hi,many   ;
  float rate            ;
  len=strlen(menu->table[0]->chart)  ;
  hi =wnd->bottom-wnd->top         ;
  _menu_mapping3(wnd,menu);
  many=(hi+1)*((wnd->right-wnd->left+1)/len)  ;
  menu->x=0;
  menu->y=0;
  menu->now=0;
  while (1)
    {
      _spoke(menu->table[menu->now]->reverse,
      wnd->left+menu->x+menu->table[menu->now]->column,
      wnd->top+menu->y,color,attr,
      back_color,back_attr)  ;
      if(bar)
	{
	  rate=(float) (menu->now+1)/menu->count        ;
          if(menu->now==0)
	  rate=0;
          if(rate==1)
	  rate=0.99;
	  _window_bar(wnd,rate)  ;
        }
      key.i=bioskey(0)   ;
      if (key.ch[0])
        {
	  switch(key.ch[0])
	    {
              case     CR        :
	      return menu->now  ;
	      case     ESC  :
	      return -1  ;
            }
        }
      else
	{
	  _spoke(menu->table[menu->now]->chart,
          wnd->left+menu->x,wnd->top+menu->y,
	  menu->color,menu->attr,
          menu->back_color,menu->back_attr)  ;
	  switch (key.ch[1])
	    {
              case HOME:
		menu->first=0  ;
		menu->now=0  ;
                menu->x=0  ;
		menu->y=0  ;
		_menu_mapping3(wnd,menu)  ;
                break  ;
	      case END :
		if(menu->count<=many)
		  {
                    menu->now=menu->count-1  ;
                    col=menu->count/(hi+1)  ;
		    menu->y=menu->count-(hi+1)*col-1  ;
		    menu->x=len*col  ;
		    if(menu->y<0)
                      {
			menu->y=hi      ;
			menu->x-=len  ;
		      }
		  }
                else
		  {
		    menu->first=menu->count-many  ;
                    menu->now=menu->count-1  ;
		    menu->y=hi  ;
		    menu->x=((wnd->right-wnd->left+1)/len-1)*len  ;
                    _menu_mapping3(wnd,menu)  ;
		  }
		break  ;
	      case PGUP :
                if(menu->first-many >=0)
                  {
		    menu->now-=many  ;
		    menu->first-=many  ;
		    _menu_mapping3(wnd,menu)  ;
                  }
		else
                  {
		    menu->first=0  ;
		    menu->now=0 ;
                    menu->x=0  ;
		    menu->y=0  ;
		    _menu_mapping3(wnd,menu);
                  }
		break;
	      case PGDN:
                if(menu->now+many<menu->count)
		  {
		    menu->now+=many;
		    menu->first+=many;
                  }
                else
		  {
		    menu->first=menu->now;
		    menu->x=0;
		    menu->y=0;
		  }
                _menu_mapping3(wnd,menu);
		break;
	      case LEFT:
                if(menu->now-(hi+1) >=menu->first)
		  {
		    menu->now-=(hi+1);
                    menu->x-=len;
		  }
		else
                  {
		    if(menu->first-(hi+1) >=0)
		      {
			menu->first-=(hi+1);
                        menu->now-=(hi+1);
                      }
		    else
		      {
			menu->first=0;
                        menu->now=0;
			menu->x=0;
                        menu->y=0;
		      }
		    _menu_mapping3(wnd,menu);
                  }
		break;
	      case RIGHT:
                if(menu->count<=menu->first+many)
		  if(menu->now+hi+1<menu->count)
		    {
                      menu->now+=(hi+1);
		      menu->x+=len;
		    }
		  else
                    {
                      menu->now=menu->count-1;
		      col=(menu->count-menu->first)/(hi+1);
		      menu->y=menu->count-menu->first-(hi+1)*col-1;
		      menu->x=len*col;
                      if(menu->y<0)
			{
                          menu->y=hi;
			  menu->x-=len;
			}
                    }
		  else
		    {
                      if(menu->now+hi+1<menu->first+many)
			{
			  menu->now+=(hi+1);
                          menu->x+=len;
			}
		      else
			{
                          if(menu->now+hi<menu->count)
                            menu->now+=(hi+1);
			  else
			    {
			      menu->y=(menu->count-1-menu->now)-(hi+1-menu->y);
                              menu->now=menu->count-1;
			    }
                          menu->first+=(hi+1);
			  _menu_mapping3(wnd,menu);
			}
                    }
		break;
	      case UP:
                if(menu->y>0)
		  {
		    menu->now--;
                    menu->y--;
		  }
		else
		  if(menu->first>0)
                      {
			menu->now--;
			menu->first--;
			_menu_mapping3(wnd,menu);
		      }
                    else
		      {
                        if(menu->now!=menu->first)
			  {
			    menu->now--;
                            menu->x-=len;
			    menu->y=hi;
			  }
                      }
		break;
	      case DOWN:
                if(menu->now<menu->count-1)
		  {
		    menu->now++;
		    if(menu->y<hi)
		      menu->y++;
                    else if
		      (menu->count-menu->first<=many)
			{
			  menu->y=0  ;
                          menu->x+=len  ;
			}
                    else
		      {
			menu->first++  ;
			_menu_mapping3(wnd,menu)  ;
		      }
		  }

	    }
	}
   }
}
int _chmenu_unroll_page(WINDOW *wnd,char color_file_name1[],int x_t,int y_t,int x_d,
			int y_d,MENU  *menu,int bar,int color, int attr,
			int back_color, int back_attr)
{
  union KB key          ;
  int col,len,hi,many,i,x,y  ;
  char color_file_name[20];
  float rate            ;
  int v=3;
  int buf;
  len=strlen(menu->table[0]->chart)  ;
  hi =y_d-y_t;
  _menu_mapping4(x_t,y_t,x_d,y_d,menu);
  many=hi+1;
  menu->x=0;
  menu->y=0;
  menu->now=0;
  _spoke1("                           ",x_t,y_d+2,15,1);
  while (1)
    {
      _spoke(menu->table[menu->now]->reverse,
      x_t+menu->x+menu->table[menu->now]->column+v,
      y_t+menu->y,color,attr,
      back_color,back_attr)  ;
      if(bar)
	{
	  rate=(float) (menu->now+1)/menu->count        ;
	  if(menu->now==0)
	  rate=0;
	  if(rate==1)
	  rate=0.99;
	  _window_bar(wnd,rate)  ;
	}
      key.i=bioskey(0)   ;
      if (key.ch[0])
	{
	  switch(key.ch[0])
	    {
	      case     CR        :
				 return menu->now  ;
	      case     ESC  :
			    return -1  ;
	      case TAB:
input_begin:
		       _menu_mapping4(x_t,y_t,x_d,y_d,menu);
		       _cursor(15,14);
		       _spoke1("                           ",x_t,y_d+2,15,1);
		       x=x_t;y=y_d+2;
		       gotoxy(x,y);
		       i=0;
		       while(1)
			 {
			 key.i=bioskey(0);
			 if(key.ch[0])
			   {
			   switch(key.ch[0])
			     {
			     case CR:
			       color_file_name[i]='\0';
			       buf=strlen(color_file_name);
			       if(buf==0)
				 goto input_begin;
			       if(buf>13)
				 goto input_begin;
			       _cursor(-1,1);
			       return -2;
			     case ESC:
			       break;
			     case TAB:
			       goto input_end;
			     case BS:
			       i--;
			       if(i<0)
				 i=0;
			       color_file_name[i]='\0';
			       _cpoke1(' ',i+x_t,y_d+2,15,1);
			       gotoxy(i+x_t,y_d+2);
			       break;
			     default:
			       _cpoke1(key.ch[0],i+x_t,y_d+2,15,1);
			       color_file_name[i]=key.ch[0];
			       i++;
			       if(i>=13)
				 goto input_begin;
			       gotoxy(i+x_t,y_d+2);
			     }
			   }
			 else
			   {
			   //*************
			   }
			 }
input_end:
		       _cursor(-1,1);
		       _spoke1("                           ",x_t,y_d+2,15,1);

	    }
	}
      else
	{
	  _spoke(menu->table[menu->now]->chart,
	  x_t+menu->x+v,y_t+menu->y,7,1,0,0);
//	  menu->color,menu->attr,
//	  menu->back_color,menu->back_attr)  ;
	  switch (key.ch[1])
	    {
	      case HOME:
		menu->first=0  ;
		menu->now=0  ;
		menu->x=0  ;
		menu->y=0  ;
  _menu_mapping4(x_t,y_t,x_d,y_d,menu);
		break  ;
	      case END :
		if(menu->count<=many)
		  {
		    menu->now=menu->count-1  ;
		    col=menu->count/(hi+1)  ;
		    menu->y=menu->count-(hi+1)*col-1  ;
		    menu->x=len*col  ;
		    if(menu->y<0)
		      {
			menu->y=hi      ;
			menu->x-=len  ;
		      }
		  }
		else
		  {
		    menu->first=menu->count-many  ;
		    menu->now=menu->count-1  ;
		    menu->y=hi  ;
		    menu->x=((wnd->right-wnd->left+1)/len-1)*len  ;
  _menu_mapping4(x_t,y_t,x_d,y_d,menu);
		  }
		break  ;
	      case PGUP :
		if(menu->first-many >=0)
		  {
		    menu->now-=many  ;
		    menu->first-=many  ;
  _menu_mapping4(x_t,y_t,x_d,y_d,menu);
		  }
		else
		  {
		    menu->first=0  ;
		    menu->now=0 ;
		    menu->x=0  ;
		    menu->y=0  ;
  _menu_mapping4(x_t,y_t,x_d,y_d,menu);
		  }
		break;
	      case PGDN:
		if(menu->now+many<menu->count)
		  {
		    menu->now+=many;
		    menu->first+=many;
		  }
		else
		  {
		    menu->first=menu->now;
		    menu->x=0;
		    menu->y=0;
		  }
  _menu_mapping4(x_t,y_t,x_d,y_d,menu);
		break;
	      case LEFT:
		if(menu->now-(hi+1) >=menu->first)
		  {
		    menu->now-=(hi+1);
		    menu->x-=len;
		  }
		else
		  {
		    if(menu->first-(hi+1) >=0)
		      {
			menu->first-=(hi+1);
			menu->now-=(hi+1);
		      }
		    else
		      {
			menu->first=0;
			menu->now=0;
			menu->x=0;
			menu->y=0;
		      }
  _menu_mapping4(x_t,y_t,x_d,y_d,menu);
		  }
		break;
	      case RIGHT:
		if(menu->count<=menu->first+many)
		  if(menu->now+hi+1<menu->count)
		    {
		      menu->now+=(hi+1);
		      menu->x+=len;
		    }
		  else
		    {
		      menu->now=menu->count-1;
		      col=(menu->count-menu->first)/(hi+1);
		      menu->y=menu->count-menu->first-(hi+1)*col-1;
		      menu->x=len*col;
		      if(menu->y<0)
			{
			  menu->y=hi;
			  menu->x-=len;
			}
		    }
		  else
		    {
		      if(menu->now+hi+1<menu->first+many)
			{
			  menu->now+=(hi+1);
			  menu->x+=len;
			}
		      else
			{
			  if(menu->now+hi<menu->count)
			    menu->now+=(hi+1);
			  else
			    {
			      menu->y=(menu->count-1-menu->now)-(hi+1-menu->y);
			      menu->now=menu->count-1;
			    }
			  menu->first+=(hi+1);
  _menu_mapping4(x_t,y_t,x_d,y_d,menu);

			}
		    }
		break;
	      case UP:
		if(menu->y>0)
		  {
		    menu->now--;
		    menu->y--;
		  }
		else
		  if(menu->first>0)
		      {
			menu->now--;
			menu->first--;
  _menu_mapping4(x_t,y_t,x_d,y_d,menu);

		      }
		    else
		      {
			if(menu->now!=menu->first)
			  {
			    menu->now--;
			    menu->x-=len;
			    menu->y=hi;
			  }
		      }
		break;
	      case DOWN:
		if(menu->now<menu->count-1)
		  {
		    menu->now++;
		    if(menu->y<hi)
		      menu->y++;
		    else if
		      (menu->count-menu->first<=many)
			{
			  menu->y=0  ;
			  menu->x+=len  ;
			}
		    else
		      {
			menu->first++  ;
  _menu_mapping4(x_t,y_t,x_d,y_d,menu);

		      }
		  }

	    }
	}
   }
}

void _menu_norule_mapping(WINDOW *wnd,MENU *menu)
{
  int i,n,j;
  char *s;
  for(i=wnd->left,n=menu->first;n<menu->count;
      i+=strlen(menu->table[n]->chart),n++)
    {
      _spoke(menu->table[n]->chart,i,wnd->top,menu->color,menu->attr,
	     menu->back_color,menu->back_attr);
      for(j=i,s=menu->table[n]->chart;
	  *s!=menu->table[n]->charpoint && *s!=NULL;s++,j++);
      if(*s!=NULL)
	_cpoke(*s,j,wnd->top,menu->pcolor,menu->pattr,menu->pback_color,
	       menu->pback_attr);
    }
}


int _menu_no_rule(WINDOW *wnd,MENU *menu,int bar,int cy,int color,
		  int attr,int back_color,int back_attr)
{
  union KB key;
  int t,col,n;
  char *s;
  float rate;
  _menu_norule_mapping(wnd,menu);

  if(cy==(-2))
  {
 if(menu->now==0)
     for(menu->now=0,menu->x=0;menu->now<menu->count-1;
    menu->x+=strlen(menu->table[menu->now]->chart),menu->now++);
     else
      {
	menu->x-=strlen(menu->table[menu->now-1]->chart);
	menu->now--;
      }
      _spoke(menu->table[menu->now]->reverse,wnd->left+menu->x+menu->table[menu->now]->column,
      wnd->top,color,attr,back_color,back_attr);
	    n=wnd->left+menu->x;
      for(s=menu->table[menu->now]->chart;
	  *s!=menu->table[menu->now]->charpoint && *s!=NULL;s++,n++);
        if(*s!=NULL)
          _cpoke(*s,n,wnd->top,menu->pcolor,menu->attr,back_color,back_attr);
      return menu->now;
  }
  if(cy==(-3))
  {
       if(menu->now==(menu->count-1))
           {
                menu->now=0;
		menu->x=0;
           }
	    else
	      {
		menu->x+=strlen(menu->table[menu->now]->chart);
                menu->now++;
	      }
      _spoke(menu->table[menu->now]->reverse,wnd->left+menu->x+menu->table[menu->now]->column,
      wnd->top,color,attr,back_color,back_attr);
	    n=wnd->left+menu->x;
      for(s=menu->table[menu->now]->chart;
          *s!=menu->table[menu->now]->charpoint && *s!=NULL;s++,n++);
        if(*s!=NULL)
          _cpoke(*s,n,wnd->top,menu->pcolor,menu->attr,back_color,back_attr);
	  return menu->now;
  }
  while (1)
    {
      _spoke(menu->table[menu->now]->reverse,wnd->left+menu->x+menu->table[menu->now]->column,
      wnd->top,color,attr,back_color,back_attr);
	    n=wnd->left+menu->x;
      for(s=menu->table[menu->now]->chart;
	  *s!=menu->table[menu->now]->charpoint && *s!=NULL;s++,n++);
	if(*s!=NULL)
	  _cpoke(*s,n,wnd->top,menu->pcolor,menu->attr,back_color,back_attr);
      if(bar)
	{
          rate=(float)(menu->now+1)/menu->count;
	  _window_bar(wnd,rate);
	}
      key.i=bioskey(0);
      if(key.ch[0])
        {
          switch(key.ch[0])
	    {
	      case CR :return menu->now;
              case ESC:return(-1);
              default :col=menu->x;
              for(t=0,menu->x=0;menu->table[t]!=NULL;menu->x+=strlen(menu->table[t]->chart),t++)
                if(toupper(menu->table[t]->charpoint)==toupper(key.ch[0]))
		  {
                    _spoke(menu->table[menu->now]->chart,wnd->left+col,
		    wnd->top,menu->color,menu->attr,menu->back_color,menu->back_attr);
		    n=wnd->left+col;
		    for(s=menu->table[menu->now]->chart;*s!=menu->table[menu->now]->charpoint &&
			*s!=NULL;s++,n++);
		      if(*s!=NULL)
                        _cpoke(*s,n,wnd->top,menu->pcolor,menu->pattr,menu->pback_color,menu->pback_attr);
		      menu->now=t;
		      _spoke(menu->table[menu->now]->reverse,wnd->left+menu->x+
		      menu->table[menu->now]->column,wnd->top,color,attr,back_color,back_attr);
                            n=wnd->left+menu->x;
      for(s=menu->table[menu->now]->chart;
	  *s!=menu->table[menu->now]->charpoint && *s!=NULL;s++,n++);
	if(*s!=NULL)
	  _cpoke(*s,n,wnd->top,menu->pcolor,menu->attr,back_color,back_attr);
                      return menu->now;
                  }
              menu->x=col;
            }
	}
  else
    {
      if(key.ch[1]==DOWN)
      return menu->now;
      _spoke(menu->table[menu->now]->chart,wnd->left+menu->x,wnd->top,
      menu->color,menu->attr,menu->back_color,menu->back_attr);
      n=wnd->left+menu->x;
      for(s=menu->table[menu->now]->chart;
	  *s!=menu->table[menu->now]->charpoint && *s!=NULL;s++,n++);
	if(*s!=NULL)
          _cpoke(*s,n,wnd->top,menu->pcolor,menu->pattr,menu->pback_color,menu->pback_attr);
	  switch(key.ch[1])
            {
	      case PGUP   :
	      case HOME   : menu->now=0;
                            menu->x=0;
                            break;
              case PGDN   :
              case END    : for(menu->now=0,menu->x=0;menu->now<menu->count-1;
			    menu->x+=strlen(menu->table[menu->now]->chart),menu->now++);
                            break;
	      case UP     : break;
	      case LEFT   : if(menu->now==0)
			      for(menu->now=0,menu->x=0;menu->now<menu->count-1;
                                  menu->x+=strlen(menu->table[menu->now]->chart),menu->now++);
			    else
                              {
				menu->x-=strlen(menu->table[menu->now-1]->chart);
				menu->now--;
			      }
			      break;
              case DOWN   : return menu->now;
	      case RIGHT  : if(menu->now==(menu->count-1))
			      {
				menu->now=0;
				menu->x=0;
			      }
			    else
			      {
				menu->x+=strlen(menu->table[menu->now]->chart);
				menu->now++;
			      }
			    break;
	    }
	}
    }
}
/*
//&&&&&&&&&&&&&&&&&&&&&&&&&&
BUTTON *_button_create(struct element_button *table[],int pcolor,int pattr,
		   int pback_color,int pback_attr,int color,int attr,
		   int back_color,int back_attr)
{
BUTTON *button;
button=(BUTTON *)malloc(sizeof(BUTTON));
button->table=table;
button->first=0;
button->now=0;
button->color=color;
button->attr=attr;
button->back_color=back_color;
button->back_attr=back_attr;
button->pcolor=pcolor;
button->pattr=pattr;
button->pback_color=pback_color;
button->pback_attr=pback_attr;
button->count=0;
while(button->table[button->count])
button->count++;
return button;
}
//&&&&&&&&&&&&&&&&&&&&&&&&&
void _button_norule_mapping(WINDOW *wnd,BUTTON *button,int type)
{

  int i,n,j,len;
  char *s;
  for(n=button->first;n<button->count;n++)
    {
      len=strlen(button->table[n]->reverse);
      _spoke(button->table[n]->reverse,button->table[n]->x,
	     button->table[n]->y,button->color,button->attr,
	     button->back_color,button->back_attr);
      if(type!=CHN)
      {
      _cpoke('\xdc',button->table[n]->x+len,button->table[n]->y,0,0,wnd->color,wnd->attr);
      for(i=button->table[n]->x+1;i<=button->table[n]->x+len;i++)
	_cpoke('\xdf',i,button->table[n]->y+1,0,0,wnd->color,wnd->attr);
      }
      for(j=button->table[n]->x,s=button->table[n]->reverse;
	  *s!=button->table[n]->charpoint && *s!=EOS;s++,j++);
      if(*s!=NULL)
	_cpoke(*s,j,button->table[n]->y,button->pcolor,button->pattr,button->back_color,
	       button->back_attr);
     }
}
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&
int _button_no_rule(WINDOW *wnd,BUTTON *button,int type,int color,
		  int attr,int back_color,int back_attr)
{
  union KB key;
  int t,n;
  char *s;
  button->now=0;
  _button_norule_mapping(wnd,button,type);
  while (1)
    {
      _spoke(button->table[button->now]->reverse,button->table[button->now]->x,
      button->table[button->now]->y,color,attr,back_color,back_attr);
	    n=button->table[button->now]->x;
      for(s=button->table[button->now]->reverse;
	  *s!=button->table[button->now]->charpoint && *s!=NULL;s++,n++);
	if(*s!=NULL)
	  _cpoke(*s,n,button->table[button->now]->y,15,0
		 ,back_color,back_attr);
      key.i=bioskey(0);
      if(key.ch[0])
	{
	  switch(key.ch[0])
	    {
	      case CR :
			  _spoke(button->table[button->now]->reverse,
			      button->table[button->now]->x+1,
			      button->table[button->now]->y+1,
			      wnd->color,wnd->attr,
			      wnd->color,wnd->attr);
			  _spoke(button->table[button->now]->reverse,
			      button->table[button->now]->x+1,
			      button->table[button->now]->y,
			      wnd->color,wnd->attr,
			      wnd->color,wnd->attr);
      _spoke(button->table[button->now]->reverse,button->table[button->now]->x,
      button->table[button->now]->y,color,attr,back_color,back_attr);
	    n=button->table[button->now]->x;
      for(s=button->table[button->now]->reverse;
	  *s!=button->table[button->now]->charpoint && *s!=NULL;s++,n++);
	if(*s!=NULL)
	  _cpoke(*s,n,button->table[button->now]->y,15,0
		 ,back_color,back_attr);
		delay(300);
			return button->now;
	      case ESC:return(-1);
	      case TAB:_spoke(button->table[button->now]->reverse,
			      button->table[button->now]->x,
			      button->table[button->now]->y,
			      button->color,button->attr,
			      button->back_color,button->back_attr);
		       for(t=0,s=button->table[button->now]->reverse;
			   *s!=button->table[button->now]->charpoint
			   && *s!=NULL;s++,t++);
			   {
			     if(*s!=NULL)
			     _cpoke(*s,button->table[button->now]->x+t,
				    button->table[button->now]->y,
				    button->pcolor,button->pattr,
				    button->back_color,button->back_attr);
			   }
		       button->now++;
		       if(button->now>button->count-1)
			 button->now=button->first;
			 break;
	      default :
		for(t=button->first;button->table[t]->reverse!=NULL;t++)
		{
//              for(s=button->table[t]->reverse;*s!=button->table[t]->charpoint &&
//              *s!=NULL;s++)
		      if(toupper(key.ch[0])==toupper(button->table[t]->charpoint))
		      { button->now=t;return button->now; }

		}
		break;
	    }
	}
    }
}
*/
unsigned char _color_input(int x_n,int y_n,unsigned char color_now)
{
  char str[5];
  union KB key;
  int x,y,a,i,color_x;
  char s[10];
  for(y=1;y<=25;y++)
    for(x=1;x<=80;x++)
      _cpoke1(' ',x,y,15,0);
  for(a=11,i=0;a<=72;a+=4,i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,a,4,7,0,0,0);
    }
  for(i=0;i<16;i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,8,i+5,7,0,0,0);
    for(a=10,x=0;x<16;x++,a+=4)
      {
      _spoke1("AAA",a,i+5,x,i);
      }
    }
   _spoke1("input color:",20,23,15,0);
   _spoke1(" now color ",35,24,color_now>>4,color_now&0x0f);
   gotoxy(34,23);
   x=34;
   str[0]='0';
   str[1]='x';
   i=2;
while(1)
    {
    key.i=bioskey(0);
    if(key.ch[0])
      switch(key.ch[0])
	{
	case CR:
		if(i==2)
		  break;
		str[i]='\0';
//		color_x=atoi(str);
		sscanf(str,"%i",&color_x);
		gotoxy(x_n,y_n);
		return (unsigned char)color_x;
	case ESC:
		gotoxy(x_n,y_n);
		return 0x7f;
	default:
		if((key.ch[0]<=57)&&key.ch[0]>=48)
		  goto text_out;
		if((key.ch[0]<=70)&&key.ch[0]>=65)
		  goto text_out;
		if((key.ch[0]<=102)&&key.ch[0]>=97)
		  goto text_out;
		break;
	text_out:
		if(i==4)
		  {
		  x=34;i=2;
		  _cpoke1(' ',35,23,15,0);
		  }
		_cpoke1(key.ch[0],x,23,15,0);
		str[i]=key.ch[0];
		x++;
		i++;
		gotoxy(x,23);
		break;
	}
    }
}
unsigned char _color_inputm(int x_n,int y_n,unsigned char color_now)
{
  char str[5];
  union KB key;
  int x,y,a,i,color_x;
  char s[10];
  int x_c;
  int y_c;
  char buf;
  int mou;
  MOUSE mouse;
  int yy_buf,xx_buf;
  char mouse_f=1;
  Mouse_off();
  for(y=1;y<=25;y++)
    for(x=1;x<=80;x++)
      _cpoke1(' ',x,y,15,0);
  for(a=11,i=0;a<=72;a+=4,i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,a,4,7,0,0,0);
    }
  for(i=0;i<16;i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,8,i+5,7,0,0,0);
    for(a=10,x=0;x<16;x++,a+=4)
      {
      _spoke1("AAA",a,i+5,x,i);
      }
    }
   _spoke1("input color:",20,23,15,0);
   _spoke1(" now color ",35,24,color_now>>4,color_now&0x0f);
   gotoxy(34,23);
   x=34;
   str[0]='0';
   str[1]='x';
   i=2;
   Mouse_on();
while(1)
    {
    while(!bioskey(1))
      {
      if(Mouse_dat())
	{
	if(!mouse_f)
	  {
	  mouse_f=1;
	  mou=Mouse_dat3(&mouse);
	  if(mou==1)
	    {
	    yy_buf=mouse.y/8+1;
	    xx_buf=mouse.x/8+1;
	    if(yy_buf>=5&&yy_buf<=20)
	      {
	      if(xx_buf>=10&&xx_buf<=73)
		{
		if(((xx_buf-9)%4))
		  {
		  x_c=(xx_buf-9)/4;
		  y_c=yy_buf-5;
		  x_c=x_c*16;
		  gotoxy(x_n,y_n);
		  y_c=y_c+x_c;
//		  return 1;
		  return (unsigned char)y_c;
		  }
		}
	      }
	    }
	  else
	    {
	    gotoxy(x_n,y_n);
	    return 0x7f;
	    }
	  }
	}
      else
	mouse_f=0;
      }

    key.i=bioskey(0);
    if(key.ch[0])
      switch(key.ch[0])
	{
	case CR:
		if(i==2)
		  break;
		str[i]='\0';
//		color_x=atoi(str);
		sscanf(str,"%i",&color_x);
		gotoxy(x_n,y_n);
		return (unsigned char)color_x;
	case ESC:
		gotoxy(x_n,y_n);
		return 0x7f;
	default:
		if((key.ch[0]<=57)&&key.ch[0]>=48)
		  goto text_out;
		if((key.ch[0]<=70)&&key.ch[0]>=65)
		  goto text_out;
		if((key.ch[0]<=102)&&key.ch[0]>=97)
		  goto text_out;
		break;
	text_out:
		if(i==4)
		  {
		  x=34;i=2;
		  _cpoke1(' ',35,23,15,0);
		  }
		_cpoke1(key.ch[0],x,23,15,0);
		str[i]=key.ch[0];
		x++;
		i++;
		gotoxy(x,23);
		break;
	}
    }
}

int _backcolor_input(int x_n,int y_n)
{
  char str[5];
  union KB key;
  int x,y,a,i,color_x;
  char s[10];
  for(y=1;y<=25;y++)
    for(x=1;x<=80;x++)
      _cpoke1(' ',x,y,15,0);
  for(a=21,i=0;a<=50;a+=4,i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,a,4,7,0,0,0);
    }
    for(a=20,x=0;x<8;x++,a+=4)
      {
      _spoke1("AAA",a,5,x,0);
      }
   _spoke1("input backcolor:",20,23,15,0);
   gotoxy(38,23);
   x=38;
   str[0]='0';
   str[1]='x';
   i=2;
while(1)
    {
    key.i=bioskey(0);
    if(key.ch[0])
      switch(key.ch[0])
	{
	case ESC:
		gotoxy(x_n,y_n);
		return 0x7f;
	default:
		if((key.ch[0]<=55)&&key.ch[0]>=48)
		  goto text_out;
	}
    }
	text_out:
		_cpoke1(key.ch[0],x,23,15,0);
		str[i]=key.ch[0];
		x++;
		i++;
		str[i]='\0';
		sscanf(str,"%i",&color_x);
		gotoxy(x_n,y_n);
		return color_x;

}
int _forcolor_input(int x_n,int y_n)
{
  char str[5];
  char dir[100];
  union KB key;
  int x,y,a,i,color_x;
  char s[10];
  for(y=1;y<=25;y++)
    for(x=1;x<=80;x++)
      _cpoke1(' ',x,y,15,0);
  for(a=10,i=0;i<16;a+=4,i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,a,4,7,0,0,0);
    }
    for(a=9,x=0;x<16;x++,a+=4)
      {
      _spoke1("AAA",a,5,x,0);
      }
   _spoke1("input frond color:",20,23,15,0);
   gotoxy(38,23);
   x=38;
   str[0]='0';
   str[1]='x';
   i=2;
while(1)
    {
    key.i=bioskey(0);
    if(key.ch[0])
      switch(key.ch[0])
	{
	case ESC:
		gotoxy(x_n,y_n);
		return 0x7f;
	default:
		if((key.ch[0]<=55)&&(key.ch[0]>=48))
		  goto text_out1;
		if((key.ch[0]<=70)&&key.ch[0]>=65)
		  goto text_out1;
		if((key.ch[0]<=102)&&key.ch[0]>=97)
		  goto text_out1;
		x=38;i=2;
		  _cpoke1(' ',35,23,15,0);
	}
    }
text_out1:
		_cpoke1(key.ch[0],x,23,15,0);
		str[i]=key.ch[0];
		x++;
		i++;
		str[i]='\0';
		sscanf(str,"%i",&color_x);
		gotoxy(x_n,y_n);
		return color_x;
}
int _file_search(char pop[])//WINDOW *wnd,FRAME *frame,int bar,int MOUSE)
{
//  char now_file[60];
  char ooo[15];
  char buf;
  int i,j,len,rtun;
  char dir[15];
  unsigned long ppp;
  struct ffblk file;
  char all_file[100][16];
  WINDOW *wnd;
  FRAME *frame;
  MENU *menu;
   struct element far *table[100];
loop_again:
  if(findfirst("*.*",&file,0x16)!=0)
    {
    _spoke1(
    "no volume lable",1,1,15,0);
    exit(0);
    }
  buf=file.ff_attrib&0x10;
  if(buf)
    dir[0]=1;
  else
    dir[1]=0;
  strcpy(all_file[0],file.ff_name);
  j=0;
  while(findnext(&file)==0)
    {
    j++;
    buf=file.ff_attrib&0x10;
    if(buf)
      dir[j]=1;
    else
      dir[j]=0;
    strcpy(all_file[j],file.ff_name);
    }
    len=j;
    for(i=0;i<len+1;i++)
      table[i]=(struct element *)malloc(sizeof(struct element));
    for (i=0;i<len+1;i++)
      table[i]->column=0;
    table[len+1]=NULL;
    for(i=0;i<=len;i++)
    {
    if(dir[i])
      {
      table[i]->chart[0]='<';
      for(j=0;j<13&&all_file[i][j]!='\0';j++)
	table[i]->chart[j+1]=all_file[i][j];
      table[i]->chart[j+1]='>';
      j++;
      for(;j<17;j++)
	table[i]->chart[j+1]=' ';
      table[i]->chart[j+1]='\0';
      }
    else
      strcpy(table[i]->chart,all_file[i]);
    strcpy(table[i]->reverse,table[i]->chart);
    }
    wnd=_window_create(10,2,43,20,7,0);
    _window_open(wnd,NORESTORE);
    frame=_frame_create(wnd->left-1,wnd->top-1,
	  wnd->right+1,wnd->bottom+1,DD,"test ",0,0,7,0,
	  0,0,7,0);
    _ch_frame_mapping(frame);
    ppp=farcoreleft();
    ltoa(ppp,ooo,10);
    _spoke1(ooo,24,24,9,8);
    menu=_menu_create(table,0,0,0,0,1,0,7,0);
    rtun=_chmenu_unroll_page(wnd,pop,12,4,35,18,menu,NOBAR,7,1,1,0);
    rtun=-1;
    if(rtun==-1)
      {
      _window_delete(wnd);
      free(menu);
      farfree(table);
      free(frame);
      return 0;
      }
    if(rtun==-2)
      {
      _window_delete(wnd);
      free(menu);
      farfree(table);
      free(frame);
      return 1;
      }
    if((chdir(all_file[rtun]))==-1)
      {
      _window_delete(wnd);
      free(menu);
      farfree(table);
      free(frame);
      return 1;
      }
    else
      farfree(table);
      _window_delete(wnd);
      free(frame);
      free(menu);
      goto loop_again;
}

void _file_view(FILE *fp,FILE *fp_clr,int back_color)
{
  int x1,x=1,y=1;
  unsigned char buf,s,s1;
  Mouse_off();
  while((fread(&s,1,1,fp))&&(fread(&s1,1,1,fp_clr)))
    {
    if(s==26)
      {
       while(x<=80)
       {
       _cpoke1(' ',x,y,15,back_color);
       x++;
       }
       break;
      }
    if(s==0xd)
      {
      fread(&s,1,1,fp);
      fread(&s1,1,1,fp_clr);
      for(;x<=80;x++)
	_cpoke1(' ',x,y,15,back_color);
      x=1;
      y++;
      if(y>25)
	break;
      continue;
      }
    if(s==9)
      {
      x1=x;
      for(;x1<=((x/8)*8+8)&&x1<=80;x1++)
	_cpoke1(' ',x1,y,15,back_color);
	x=x1;
      continue;
      }
    if(x<=80)
      buf=s1&0x0f;
      _cpoke1(s,x,y,(int)s1/16,(int)buf);
    x++;
    }
  while(y<=25)
    {
    while(x<=80)
      {
      _cpoke1(' ',x,y,15,back_color);
      x++;
      }
    x=1;
    y++;
    }
    Mouse_on();
}
void _file_view1(FILE *fp,FILE *fp_clr,int back_color,int bar)
{
  int x1,x=1,y=1;
  unsigned char buf,s,s1;
  Mouse_off();
  while((fread(&s,1,1,fp))&&(fread(&s1,1,1,fp_clr)))
    {
    if(s==26)
      {
       while(x<=80)
       {
       if(y==bar)
	 _cpoke1(' ',x,y,14,7);
       else
       _cpoke1(' ',x,y,15,back_color);

       x++;
       }
       Mouse_on();
       break;
      }
    if(s==0xd)
      {
      fread(&s,1,1,fp);
      fread(&s1,1,1,fp_clr);
      for(;x<=80;x++)
	{
	if(y==bar)
	  _cpoke1(' ',x,y,15,4);
	else
	_cpoke1(' ',x,y,15,back_color);
	}
      x=1;
      y++;
      if(y>25)
       {
       Mouse_on();
	break;
       }
      continue;
      }
    if(s==9)
      {
      x1=x;
      for(;x1<=((x/8)*8+8)&&x1<=80;x1++)
	{
	if(y==bar)
	  _cpoke1(' ',x1,y,15,4);
	else
	  _cpoke1(' ',x1,y,15,back_color);
	}
	x=x1;
      continue;
      }
    if(x<=80)
      buf=s1&0x0f;
      {
      if(y==bar)
	_cpoke1(s,x,y,15,4);
      else
	_cpoke1(s,x,y,(int)s1/16,(int)buf);
       }
    x++;
    }
  while(y<=25)
    {
    while(x<=80)
      {
       if(y==bar)
       _cpoke1(' ',x,y,15,4);
       else
      _cpoke1(' ',x,y,15,back_color);
      x++;
      }
    x=1;
    y++;
    }
   Mouse_on();
}

char _helpwin(char *str)
{
  char back_key;
  char buffer[160];
  if(!gettext(1,25,80,25,buffer))
    {
    cputs("memory error");
    exit(1);
    }
  for(int i=1;i<=80;i++)
  _cpoke1(' ',i,25,15,2);
  _spoke1(str,1,25,15,2);
  back_key=getch();
  if(!puttext(1,25,80,25,buffer))
    {
    cputs("memery error");
    exit(1);
    }
  return back_key;
}
//
//
void input_bar(WINDOW *wnd,int *flag,char *back_name)
{
  int i,j,k;
  int x,y;
  int buf;
  union KB key;
  char color_file_name[20];
  char cat[20];
  FILE *fp;
input_1_begin:
    _cursor(15,14);
    _spoke1("input file: (            )  ",wnd->left,wnd->top,15,1);
    x=wnd->left+13;
    y=wnd->top;
    gotoxy(x,y);
    i=0;
    while(1)
      {
      key.i=bioskey(0);
      if(key.ch[0])
	{
	switch(key.ch[0])
	  {
	  case CR:
		  color_file_name[i]='\0';
		  buf=strlen(color_file_name);
		  if(buf==0||buf>12)
		    goto input_1_begin;
		  strcpy(cat,color_file_name);
		  strcat(cat,".txt");
		  if((fp=fopen(cat,"rb+"))!=NULL)
		    {
		    fclose(fp);
		    *flag=0;
		    strcpy(back_name,color_file_name);
		   _cursor(-1,1);
		    return ;
		    }
		  else
		    {
		    fclose(fp);
		    *flag=1;
		    strcpy(back_name,color_file_name);
		    _cursor(-1,1);
		    return ;
		    }
	  case ESC:
		  *flag=2;
		  _cursor(-1,1);
		  return ;
	  case BS:
		  i--;
		  if(i<0)
		    i=0;
		  color_file_name[i]='\0';
		  _cpoke1(' ',wnd->left+i+13,wnd->top,15,1);
		  gotoxy(i+wnd->left+13,wnd->top);
		  break;
	  default:
		  if(i>=12)
		    break;
		  color_file_name[i]=key.ch[0];
		  _cpoke1(key.ch[0],wnd->left+i+13,wnd->top,15,1);
		  i++;
		  gotoxy(i+wnd->left+13,wnd->top);
		  break;
	  }

	}
      else
	{
	switch (key.ch[1])
	  {
	  case LEFT:
	    break;
	  case RIGHT:
	    break;
	  }
	}
      }
}

char *_file_page(FILE *fp_source,FILE *fp_work)
{
  union KB key;
  int jump,t,x,total_item=1;
  int bar,mou;
  int flag;
  int back_color;
  unsigned char s,s1;
  char now_file[66];
  char back_name[20];
  WINDOW * wnd;
  MOUSE mouse;
  fpos_t offset_s[2000];
  fpos_t offset_w[2000],offset_wend;
  fseek(fp_source,0,0);
  fseek(fp_work,0,0);
  fgetpos(fp_source,&offset_s[0]);
  fgetpos(fp_work,&offset_w[0]);
  t=0;x=1;
  bar=0;
/*
  WINDOW *wnd;
  FRAME *frame;
  MENU *menu;
  struct element *table[37];
  int i;
  for(i=0;i<37;i++)
    table[i]=(struct element *)malloc(sizeof(struct element));
  for (i=0;i<36;i++)
    table[i]->column=0;
  strcpy(table[0]->chart,"1ggggfist   ");
  strcpy(table[1]->chart,"2ggggfist");
  strcpy(table[2]->chart,"3ggggfist");
  strcpy(table[3]->chart,"4ggggfist");
  strcpy(table[4]->chart,"5ggggfist");
  strcpy(table[5]->chart,"6ggggfist");
  strcpy(table[6]->chart,"7ggggfist");
  strcpy(table[7]->chart,"8ggggfist");
  strcpy(table[8]->chart,"9ggggfist");
  strcpy(table[9]->chart,"10gggfist");
  strcpy(table[10]->chart,"11gggfist");
  strcpy(table[11]->chart,"12gggfist");
  strcpy(table[12]->chart,"13gggfist");
  strcpy(table[13]->chart,"14gggfist");
  strcpy(table[14]->chart,"15gggfist");
  strcpy(table[15]->chart,"16gggfist");
  strcpy(table[16]->chart,"17gggfist");
  strcpy(table[17]->chart,"18gggfist");
  strcpy(table[18]->chart,"19gggfist");
  strcpy(table[19]->chart,"20gggfist");
  strcpy(table[20]->chart,"21gggfist");
  strcpy(table[21]->chart,"22gggfist");
  strcpy(table[22]->chart,"23gggfist");
  strcpy(table[23]->chart,"24gggfist");
  strcpy(table[24]->chart,"25gggfist");
  strcpy(table[25]->chart,"26gggfist");
  strcpy(table[26]->chart,"27gggfist");
  strcpy(table[27]->chart,"28gggfist");
  strcpy(table[28]->chart,"29gggfist");
  strcpy(table[29]->chart,"30gggfist");
  strcpy(table[30]->chart,"31gggfist");
  strcpy(table[31]->chart,"32gggfist");
  strcpy(table[32]->chart,"33gggfist");
  strcpy(table[33]->chart,"34gggfist");
  strcpy(table[34]->chart,"35gggfist");
  strcpy(table[35]->chart,"36gggfist");
//
  strcpy(table[0]->reverse,"1ggggfist");
  strcpy(table[1]->reverse,"2ggggfist");
  strcpy(table[2]->reverse,"3ggggfist");
  strcpy(table[3]->reverse,"4ggggfist");
  strcpy(table[4]->reverse,"5ggggfist");
  strcpy(table[5]->reverse,"6ggggfist");
  strcpy(table[6]->reverse,"7ggggfist");
  strcpy(table[7]->reverse,"8ggggfist");
  strcpy(table[8]->reverse,"9ggggfist");
  strcpy(table[9]->reverse,"10gggfist");
  strcpy(table[10]->reverse,"11gggfist");
  strcpy(table[11]->reverse,"12gggfist");
  strcpy(table[12]->reverse,"13gggfist");
  strcpy(table[13]->reverse,"14gggfist");
  strcpy(table[14]->reverse,"15gggfist");
  strcpy(table[15]->reverse,"16gggfist");
  strcpy(table[16]->reverse,"17gggfist");
  strcpy(table[17]->reverse,"18gggfist");
  strcpy(table[18]->reverse,"19gggfist");
  strcpy(table[19]->reverse,"20gggfist");
  strcpy(table[20]->reverse,"21gggfist");
  strcpy(table[21]->reverse,"22gggfist");
  strcpy(table[22]->reverse,"23gggfist");
  strcpy(table[23]->reverse,"24gggfist");
  strcpy(table[24]->reverse,"25gggfist");
  strcpy(table[25]->reverse,"26gggfist");
  strcpy(table[26]->reverse,"27gggfist");
  strcpy(table[27]->reverse,"28gggfist");
  strcpy(table[28]->reverse,"29gggfist");
  strcpy(table[29]->reverse,"30gggfist");
  strcpy(table[30]->reverse,"31gggfist");
  strcpy(table[31]->reverse,"32gggfist");
  strcpy(table[32]->reverse,"33gggfist");
  strcpy(table[33]->reverse,"34gggfist");
  strcpy(table[34]->reverse,"35gggfist");
  strcpy(table[35]->reverse,"36gggfist");
  table[36]=NULL;
*/
  while((fread(&s,1,1,fp_source))&&(fread(&s1,1,1,fp_work)))
    {
    if(s==0x0d)
      {
      fread(&s,1,1,fp_source);
      fread(&s,1,1,fp_work);
      total_item++;
      if(total_item>=2000)
	{
	_helpwin("   The fill is too large");
	return NULL;
	}
      fgetpos(fp_source,&offset_s[x]);
      fgetpos(fp_work,&offset_w[x]);
      x++;
      }
    }
  fgetpos(fp_work,&offset_wend);
  fread(&s1,1,1,fp_work);
  back_color=s1;
  jump=25;
  fsetpos(fp_source,&offset_s[t]);
  fsetpos(fp_work,&offset_w[t]);
  _file_view1(fp_source,fp_work,back_color,bar);
  while(1)
    {
    while(!bioskey(1))
    {
    mou=Mouse_dat();
    if(mou!=0)
    {
      Mouse_xy(&mouse);
      bar=mouse.y/8+1;
      fsetpos(fp_source,&offset_s[t]);
      fsetpos(fp_work,&offset_w[t]);
      _file_view1(fp_source,fp_work,back_color,bar);
    }
    }
    key.i=bioskey(0);
    if(key.ch[0])
      switch(key.ch[0])
	{
	case ESC:
	return NULL;
	}
    else
      {
      switch(key.ch[1])
	{
	case PGUP:
		  if(bar>0)
		    bar=1;
		  t=t-jump+1;
		  if(t<0)
		    {
		    t=0;
		    }
		  fsetpos(fp_source,&offset_s[t]);
		  fsetpos(fp_work,&offset_w[t]);
		  _file_view1(fp_source,fp_work,back_color,bar);
		  break;
	 case PGDN:
		  if(bar>0)
		    bar=1;
		  if((t+jump-1)>=total_item)
		     break;
		   t=t+jump-1;
		   fsetpos(fp_source,&offset_s[t]);
		   fsetpos(fp_work,&offset_w[t]);
		   _file_view1(fp_source,fp_work,back_color,bar);
		   break;
	 case HOME:
		  if(bar>0)
		    bar=1;
		   t=0;
		   fsetpos(fp_source,&offset_s[t]);
		   fsetpos(fp_work,&offset_w[t]);
		   _file_view1(fp_source,fp_work,back_color,bar);
		   break;
	 case END:
		  if(bar>0)
		    bar=1;
		  t=total_item+1-jump;
		   if(t<0) t=0;
		  fsetpos(fp_source,&offset_s[t]);
		  fsetpos(fp_work,&offset_w[t]);
		  _file_view1(fp_source,fp_work,back_color,bar);
		  break;
	 case UP:
		  if(bar<=1)
		  {
		  t--;
		  if(t<0) t=0;
		  fsetpos(fp_source,&offset_s[t]);
		  fsetpos(fp_work,&offset_w[t]);
		  _file_view1(fp_source,fp_work,back_color,bar);
		  break;
		  }
		  else
		    {
		    bar--;
		    fsetpos(fp_source,&offset_s[t]);
		    fsetpos(fp_work,&offset_w[t]);
		    _file_view1(fp_source,fp_work,back_color,bar);
		    break;
		    }
	      case DOWN:
			 if(bar<=0)
			   {
			   if(t>(total_item-jump)) break;
			   if(t<0) t=0;
			   t=t++;
			   fsetpos(fp_source,&offset_s[t]);
			   fsetpos(fp_work,&offset_w[t]);
			   _file_view1(fp_source,fp_work,back_color,bar);
			   break;
			   }
			 if(bar<25)
			   {
			   if((t+bar)>=total_item)
			    break;
			   bar++;
			   fsetpos(fp_source,&offset_s[t]);
			   fsetpos(fp_work,&offset_w[t]);
			   _file_view1(fp_source,fp_work,back_color,bar);
			   break;
			   }
			 else
			   {
			   if((t+bar)>=total_item)
			     break;
			   t=t++;
			   fsetpos(fp_source,&offset_s[t]);
			   fsetpos(fp_work,&offset_w[t]);
			   _file_view1(fp_source,fp_work,back_color,bar);
			   break;
			   }
	      case F1:
			if(bar<=0)
			  bar=1;
			else
			  bar=0;
			fsetpos(fp_source,&offset_s[t]);
			fsetpos(fp_work,&offset_w[t]);
			_file_view1(fp_source,fp_work,back_color,bar);
			break;
	      case F3:

			wnd=_window_create(1,25,35,25,1,0);
			_window_open(wnd,NORESTORE);
			input_bar(wnd,&flag,back_name);
			if(!flag)
			{
			return back_name;
			}
			_window_delete(wnd);
			break;
	      case F2:
//			_file_search(now_file);
			break;
	      case LEFT:
//			from--;
//			if(from<0)
//			from=0;
//		  fsetpos(fp,&offset[t]);
//  _window_file_fixed2(wnd,fp,from,color,attr,back_color,back_attr);
			break ;
	      case RIGHT:
//			from++;
//		  fsetpos(fp,&offset[t]);
//  _window_file_fixed2(wnd,fp,from,color,attr,back_color,back_attr);
			break;
	    }
	}
    }
}
//
void _color_edit(FILE *fp_source,FILE *fp_work,FILE *fp_color,char *color_name)
{
  FILE *fp_buf;
  union KB key;
  int jump,t,p,total_item=1;
  int x=1,y=1;
  int x1,x_buf,x_buf1;
  int back_color;
  int i,j;
  int mou;
  int xx_buf,yy_buf;
  MOUSE mouse;
  char mouse_f=1;
  char color_buf;
  char save_flag=0;
  char buffer[160];
  char key_buf;
  unsigned char s,s1,buf;
  unsigned char color_set;
  fpos_t offset_s[2000];
  fpos_t offset_w[2000],offset_wend;
  fpos_t offset_wn;
  fpos_t offset_sn;
  fpos_t offset_buf,offset_buf1;
  fseek(fp_source,0,0);
  fseek(fp_work,0,0);
  fgetpos(fp_source,&offset_s[0]);
  fgetpos(fp_work,&offset_w[0]);
  fgetpos(fp_source,&offset_sn);
  fgetpos(fp_work,&offset_wn);
  fp_buf=tmpfile();
  t=0;p=1;
  color_set=0xf0;
  while((fread(&s,1,1,fp_source))&&(fread(&s1,1,1,fp_work)))
    {
    if(s==0x0d)
      {
      fread(&s,1,1,fp_source);
      fread(&s,1,1,fp_work);
      total_item++;
      if(total_item>=2000)
	{
	_helpwin("   The fill is too large");
	return;
	}
      fgetpos(fp_source,&offset_s[p]);
      fgetpos(fp_work,&offset_w[p]);
      p++;
      }
    }
  fgetpos(fp_work,&offset_wend);
  fread(&s1,1,1,fp_work);
  back_color=s1;
  jump=25;
  fsetpos(fp_source,&offset_s[t]);
  fsetpos(fp_work,&offset_w[t]);
  _file_view(fp_source,fp_work,back_color);
  gotoxy(1,1);
  while(1)
    {
    while(!bioskey(1))
      {
      if(Mouse_dat())
	{
 if(!mouse_f)
   {
	mou=Mouse_dat3(&mouse);
	if(mou==1)
	  {
	  yy_buf=mouse.y/8+1;
	  xx_buf=mouse.x/8+1;
	  if(yy_buf<=25&&xx_buf<=80)
	    {
	    if((t+yy_buf<=total_item))
	      {
	      y=yy_buf;
	      offset_sn=offset_s[t+y-1];
	      offset_wn=offset_w[t+y-1];
	      fsetpos(fp_source,&offset_s[t+y-1]);
	      fsetpos(fp_work,&offset_w[t+y-1]);
	      x=1;
	      while(x<xx_buf)
		{
		if(!fread(&s,1,1,fp_source))
		  goto mouse_end;
		fread(&s1,1,1,fp_work);
		if(s==0x0d)
		  goto mouse_end;
		if(s==9)
		  {
		  x1=(x/8)*8+9;
		  if(x1>80)
		    goto mouse_end;
		  x=x1;
		  }
		else
		  x++;
		fgetpos(fp_source,&offset_sn);
		fgetpos(fp_work,&offset_wn);
		}
mouse_end:
	      gotoxy(x,y);
	      fsetpos(fp_source,&offset_s[t]);
	      fsetpos(fp_work,&offset_w[t]);
	      _file_view(fp_source,fp_work,back_color);

	      }
	    }
	  }
	else
	  {
	  buf=_color_inputm(x,y,color_set);
	  if(buf!=0x7f)
	    color_set=buf;
	  fsetpos(fp_source,&offset_s[t]);
	  fsetpos(fp_work,&offset_w[t]);
	  _file_view(fp_source,fp_work,back_color);
	  }
	}
   mouse_f=1;
   }
      else
	mouse_f=0;
      }
    key.i=bioskey(0);
    if(key.ch[0])
      switch(key.ch[0])
	{
	case CR:
		break;
	case ESC:
		break;
	case TAB:
			 for(i=0;i<8;i++)
			 {
			 if(x>80)
			   {
			   gotoxy(80,y);
			   break;
			   }
			 fsetpos(fp_source,&offset_sn);
			 fsetpos(fp_work,&offset_wn);
			 if(!fread(&s,1,1,fp_source))
			   break;
			 fread(&s1,1,1,fp_work);
			 if(s==0x0d)
			   break;
			 if(s==9)
			   {
			   x1=(x/8)*8+9;
			   if(x1>80)
			     {
			     gotoxy(80,y);
			     break;
			     }
			   x=x1;
			   }
			 else
			  x++;
//			 gotoxy(x,y);
			 fgetpos(fp_source,&offset_sn);
			 fgetpos(fp_work,&offset_wn);
			 }
			 gotoxy(x,y);
//			 fsetpos(fp_source,&offset_s[t]);
//			 fsetpos(fp_work,&offset_w[t]);
//			 _file_view(fp_source,fp_work,back_color);
			 break;

	case BS:
			 if(x==1)
			   break;
			 color_buf=_color_peekb(x,y);
			 fsetpos(fp_source,&offset_s[t+y-1]);
			 fsetpos(fp_work,&offset_w[t+y-1]);
			 x_buf=x;
			 x=1;
			 do
			 {
			 x_buf1=x;
			 fread(&s,1,1,fp_source);
			 fread(&s1,1,1,fp_work);
			 if(s==9)
			     {
			     x1=(x/8)*8+9;
			     if(x1>80)
			       break;
			     x=x1;
			     }
			 else
			     x++;
			 }
			 while(x<x_buf);
			 fseek(fp_source,-1L,1);
			 fseek(fp_work,-1L,1);
			 fwrite(&color_buf,1,1,fp_work);
			 save_flag=1;
			 fseek(fp_work,-1L,1);
			 x=x_buf1;
			 fgetpos(fp_source,&offset_sn);
			 fgetpos(fp_work,&offset_wn);
			 gotoxy(x,y);
			 fsetpos(fp_source,&offset_s[t]);
			 fsetpos(fp_work,&offset_w[t]);
			 _file_view(fp_source,fp_work,back_color);
			 break ;

	case SPACE:
			 if(x>80)
			   break;
			 fsetpos(fp_source,&offset_sn);
			 fsetpos(fp_work,&offset_wn);
			 if(!fread(&s,1,1,fp_source))
			   break;
			 fread(&s1,1,1,fp_work);
			 if(s==0x0d)
			   break;
			 if(s==9)
			   {
			   x1=(x/8)*8+9;
			   if(x1>80)
			     break;
			   x=x1;
			   }
			 else
			  x++;
			 gotoxy(x,y);
			 fsetpos(fp_source,&offset_sn);
			 fsetpos(fp_work,&offset_wn);
			 buf=color_set;
			 fwrite(&buf,1,1,fp_work);
			 save_flag=1;
			 fread(&s,1,1,fp_source);
			 fgetpos(fp_source,&offset_sn);
			 fgetpos(fp_work,&offset_wn);
			 fsetpos(fp_source,&offset_s[t]);
			 fsetpos(fp_work,&offset_w[t]);
			 _file_view(fp_source,fp_work,back_color);
			 break;

	}
    else
      {
      switch(key.ch[1])
	{
	case F1:
		buf=_color_input(x,y,color_set);
		if(buf!=0x7f)
		color_set=buf;
		fsetpos(fp_source,&offset_s[t]);
		fsetpos(fp_work,&offset_w[t]);
		_file_view(fp_source,fp_work,back_color);
		break;
	case F2:
		if(!gettext(1,25,80,25,buffer))
		  {
		  cputs("memory error");
		  exit(1);
		  }
		for(int ij=1;ij<=80;ij++)
		_cpoke1(' ',ij,25,15,2);
		_spoke1("              saving   wait.........",1,25,15,2);
		  fseek(fp_color,0L,0);
		  fseek(fp_work,0L,0);
		  while(fread(&s1,1,1,fp_work)==1)
		    fwrite(&s1,1,1,fp_color);
		  if((freopen(color_name,"rb+",fp_color))==NULL)
		    _helpwin( "   unable save this file");
		   save_flag=0;
		  if(!puttext(1,25,80,25,buffer))
		  {
		  cputs("memery error");
		  exit(1);
		  }
		  break;
	case F3:
		buf=_backcolor_input(x,y);
		if(buf!=0x7f)
		{
		back_color=buf;
		s1=(unsigned char)back_color;
		fsetpos(fp_work,&offset_wend);
		fwrite(&s1,1,1,fp_work);
		save_flag=1;
		}
		fsetpos(fp_source,&offset_s[t]);
		fsetpos(fp_work,&offset_w[t]);
		_file_view(fp_source,fp_work,back_color);
		break;
	case F4:
		if(!save_flag)
		  return;
		do
		{
		key_buf=_helpwin("  you did not save, save it ? ( Y,N )");
		if((key_buf=='n')||(key_buf=='N'))
		  return;
		if((key_buf=='y')||(key_buf=='Y'))
		  {
		  fseek(fp_color,0L,0);
		  fseek(fp_work,0L,0);
		  while(fread(&s1,1,1,fp_work)==1)
		    fwrite(&s1,1,1,fp_color);
		  if((freopen(color_name,"rb+",fp_color))==NULL)
		    _helpwin( "   unable save this file");
		  return;
		  }
		}while(key_buf!=ESC);
		break;
	case F5:
		s=_color_input(x,y,color_set);
		if(s!=0x7f)
		{
		  fseek(fp_source,0L,0);
		  fseek(fp_work,0L,0);
		  while(fread(&buf,1,1,fp_source)==1)
		    {
		    fwrite(&s,1,1,fp_work);
		    }
		save_flag=1;
		}
		fsetpos(fp_source,&offset_s[t]);
		fsetpos(fp_work,&offset_w[t]);
		_file_view(fp_source,fp_work,back_color);
		break;
	case F6:
		buf=_forcolor_input(x,y);
		if(buf!=0x7f)
		{
		for(i=20;i<60;i++)
		  for(j=10;j<13;j++)
		_cpoke1(' ',i,j,15,7);
		_spoke1("  wait....",21,11,15,7);
		buf=buf<<4;
		buf=buf&0xf0;
		fseek(fp_buf,0L,0);
		fseek(fp_work,0L,0);
		while(fread(&s,1,1,fp_work)==1)
		  fwrite(&s,1,1,fp_buf);
		fseek(fp_source,0L,0);
		fseek(fp_work,0L,0);
		fseek(fp_buf,0L,0);
		  while(1)
		  {
		    if(!(fread(&s1,1,1,fp_buf)))
		      break;
		    s1=s1&0x0f;
		    s1=s1|buf;
		    fwrite(&s1,1,1,fp_work);
		  }
		save_flag=1;
		}
		fsetpos(fp_source,&offset_s[t]);
		fsetpos(fp_work,&offset_w[t]);
		_file_view(fp_source,fp_work,back_color);
		break;
	case F7:
		buf=_backcolor_input(x,y);
		if(buf!=0x7f)
		{
		for(i=20;i<60;i++)
		  for(j=10;j<13;j++)
		_cpoke1(' ',i,j,15,7);
		_spoke1("  wait....",21,11,15,7);
		buf=buf&0x0f;
		fseek(fp_buf,0L,0);
		fseek(fp_work,0L,0);
		while(fread(&s,1,1,fp_work)==1)
		  fwrite(&s,1,1,fp_buf);
		fseek(fp_source,0L,0);
		fseek(fp_work,0L,0);
		fseek(fp_buf,0L,0);
		  while(1)
		  {
		    if(!(fread(&s1,1,1,fp_buf)))
		      break;
		    s1=s1&0xf0;
		    s1=s1|buf;
		    fwrite(&s1,1,1,fp_work);
		  }
		save_flag=1;
		}
		fsetpos(fp_source,&offset_s[t]);
		fsetpos(fp_work,&offset_w[t]);
		_file_view(fp_source,fp_work,back_color);
		break;
	case F8:
		while(1)
		{
			 if(x>80)
			   break;
			 fsetpos(fp_source,&offset_sn);
			 fsetpos(fp_work,&offset_wn);
			 if(!fread(&s,1,1,fp_source))
			   break;
			 fread(&s1,1,1,fp_work);
			 if(s==0x0d)
			   break;
			 if(s==9)
			   {
			   x1=(x/8)*8+9;
			   if(x1>80)
			     break;
			   x=x1;
			   }
			 else
			  x++;
			 gotoxy(x,y);
			 fsetpos(fp_source,&offset_sn);
			 fsetpos(fp_work,&offset_wn);
			 buf=color_set;
			 fwrite(&buf,1,1,fp_work);
			 fread(&s,1,1,fp_source);
			 fgetpos(fp_source,&offset_sn);
			 fgetpos(fp_work,&offset_wn);
		}
			 save_flag=1;
			 fsetpos(fp_source,&offset_s[t]);
			 fsetpos(fp_work,&offset_w[t]);
			 _file_view(fp_source,fp_work,back_color);
			 goto down_jmp;
	case PGUP:
		  t=t-jump+1;
		  if(t<0)
		    {
		    t=0;
		    }
		  fsetpos(fp_source,&offset_s[t]);
		  fsetpos(fp_work,&offset_w[t]);
		  fgetpos(fp_source,&offset_sn);
		  fgetpos(fp_work,&offset_wn);
		  x=1;y=1;
		  gotoxy(x,y);
		  _file_view(fp_source,fp_work,back_color);
		  break;
	 case PGDN:
		   if((t+jump-1)>=total_item)
		     break;
		   t=t+jump-1;
		   fsetpos(fp_source,&offset_s[t]);
		   fsetpos(fp_work,&offset_w[t]);
		   fgetpos(fp_source,&offset_sn);
		   fgetpos(fp_work,&offset_wn);
		   x=1;y=1;
		   gotoxy(x,y);
		   _file_view(fp_source,fp_work,back_color);
		   break;
	 case HOME:
		   t=0;
		   fsetpos(fp_source,&offset_s[t]);
		   fsetpos(fp_work,&offset_w[t]);
		   fgetpos(fp_source,&offset_sn);
		   fgetpos(fp_work,&offset_wn);
		   x=1;y=1;
		   gotoxy(x,y);
		   _file_view(fp_source,fp_work,back_color);
		   break;
	 case END:
		  t=total_item+1-jump;
		   if(t<0) t=0;
		  fsetpos(fp_source,&offset_s[t]);
		  fsetpos(fp_work,&offset_w[t]);
		  fgetpos(fp_source,&offset_sn);
		  fgetpos(fp_work,&offset_wn);
		  x=1;y=1;
		  gotoxy(x,y);
		  _file_view(fp_source,fp_work,back_color);
		  break;
	 case UP:
		  if(y>1)
		    {
		    x=1;
		    y--;
		    offset_sn=offset_s[t+y-1];
		    offset_wn=offset_w[t+y-1];
		    gotoxy(x,y);
		    break;
		    }
		  else
		    {
		    t--;
		    if(t<0) t=0;
		    fsetpos(fp_source,&offset_s[t]);
		    fsetpos(fp_work,&offset_w[t]);
		    offset_sn=offset_s[t+y-1];
		    offset_wn=offset_w[t+y-1];
		    x=1;
		    gotoxy(x,y);
		    _file_view(fp_source,fp_work,back_color);
		    break;
		    }
	      case DOWN:
down_jmp:
			 if(y<25)
			   {
			   if((t+y)>=total_item)
			    break;
			   x=1;
			   y++;
			   offset_sn=offset_s[t+y-1];
			   offset_wn=offset_w[t+y-1];
			   gotoxy(x,y);
			   break;
			   }
			 else
			   {
			   if((t+y)>=total_item)
			     break;
			   t=t++;
			   fsetpos(fp_source,&offset_s[t]);
			   fsetpos(fp_work,&offset_w[t]);
			   offset_sn=offset_s[t+y-1];
			   offset_wn=offset_w[t+y-1];
			   x=1;
			   gotoxy(x,y);
			   _file_view(fp_source,fp_work,back_color);
			   break;
			   }
	      case LEFT:
			 if(x==1)
			   break;
			 fsetpos(fp_source,&offset_s[t+y-1]);
			 fsetpos(fp_work,&offset_w[t+y-1]);
			 x_buf=x;
			 x=1;
			 do
			 {
			 x_buf1=x;
			 fread(&s,1,1,fp_source);
			 fread(&s1,1,1,fp_work);
			 if(s==9)
			     {
			     x1=(x/8)*8+9;
			     if(x1>80)
			       break;
			     x=x1;
			     }
			 else
			     x++;
			 }
			 while(x<x_buf);
			 fseek(fp_source,-1L,1);
			 fseek(fp_work,-1L,1);
			 x=x_buf1;
			 fgetpos(fp_source,&offset_sn);
			 fgetpos(fp_work,&offset_wn);
			 gotoxy(x,y);
//			 fsetpos(fp_source,&offset_s[t]);
//			 fsetpos(fp_work,&offset_w[t]);
//			 _file_view(fp_source,fp_work,back_color);
			 break ;
	      case RIGHT:
			 if(x>80)
			   break;
			 fsetpos(fp_source,&offset_sn);
			 fsetpos(fp_work,&offset_wn);
			 if(!fread(&s,1,1,fp_source))
			   break;
			 fread(&s1,1,1,fp_work);
			 if(s==0x0d)
			   break;
			 if(s==9)
			   {
			   x1=(x/8)*8+9;
			   if(x1>80)
			     break;
			   x=x1;
			   }
			 else
			  x++;
			 gotoxy(x,y);
			 fgetpos(fp_source,&offset_sn);
			 fgetpos(fp_work,&offset_wn);
//			 fsetpos(fp_source,&offset_s[t]);
//			 fsetpos(fp_work,&offset_w[t]);
//			 _file_view(fp_source,fp_work,back_color);
			 break;
	    }
	}
    }
}































































