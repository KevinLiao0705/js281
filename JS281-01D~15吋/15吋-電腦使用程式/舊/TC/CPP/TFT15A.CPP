#include "fileh.h"
#include "grap.h"
void main()
{
  char* str;
  union KB key;
  svgainitg("c:\\tc\\bgi");
//***************************************************
main_ret:
  setbkcolor(BLACK);
  setcolor(0);
  setlinestyle(0,0,1);
  gline(0,0,0,479);
  gline(0,0,639,0);
  gline(639,0,639,479);
  gline(0,479,639,479);
//  setfillstyle(CLOSE_DOT_FILL,YELLOW);
  setfillstyle(SOLID_FILL,LIGHTBLUE);
  gbar(1,1,638,280);
  setfillstyle(SOLID_FILL,7);
  gbar(1,281,639,479);
  dicon_1("40.50",1);
  dicon_2("6.00",1);
  dicon_3("4.00",1);
  dicon_4("280.00",1);
  dicon_5("125.00",1);
  dicon_6("3.10",1);
  dicon_7("1.00",1);
  dicon_8("125.00",1);
  dicon_9("24.00",1);
  dicon_10("0.50",1);
  dicon_11("16.00",1);
  dicon_12("5.00",1);
  dicon_13("15.00",1);
  dicon_14("15.00",1);
  dicon_15("25.00",1);
  dicon_16("TEST",1);
  dicon_17("NEXT",1);
  diled_1();
  diled_2();
  diled_3();
  diled_4();
  diled_5();
  diled_6();
  getch();
quit:
  closegraph();
}

