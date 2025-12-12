typedef struct {
         int x;
	 int y;
	 int button;
       } MOUSE;

int Mouse_reset(void);
void Mouse_on(void);
void Mouse_off(void);
void Mouse_data(MOUSE *);
void Mouse_setxy(int,int);
void Mouse_range(int,int,int,int);
void Mouse_speed(int);