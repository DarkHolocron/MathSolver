#include <Arduino.h>
#include <Wire.h>
#define OLED_SOFT_BUFFER_64     
#include <GyverOLED.h>         
GyverOLED<SSD1306_128x64> oled; 
#include <GyverButton.h>       
GButton up(4, HIGH_PULL);       
GButton down(6, HIGH_PULL);
GButton ok(7, HIGH_PULL);
GButton back(5, HIGH_PULL);
#define ITEMS 5
#define ITEMS_LINEAR 5
#define ITEMS_QUAD 2
#define ITEMS_QUAD_1 2
#define ITEMS_QUAD_2 5
uint8_t state_all = 0;
int a = 0;
int b = 0;
int c = 0;
int k = 0;
int B = 0;
int x = 0;
int y = 0;
int x_line = 0;
int y_line = 0;
int x_x = 0;
int y_y = 0;
int num = 0;
int power = 0;
int num_sqrt = 0;
int a_quad = 0;
int b_quad = 0;
int c_quad = 0;
int quad_x = 0;
int quad_y = 0;
int a_quad_1 = 0;

byte state_linear = 0;
byte state_parallel = 0;
byte state = 0;
byte state_power = 0;
byte state_sqrt = 0;
byte state_quad = 0;

unsigned long timer_linear = 0;
unsigned long timer_power = 0;
unsigned long timer = 0;
unsigned long timer_sqrt = 0;
unsigned long timer_quad = 0;

const char *menu[ITEMS] = {
    " Quad",
    " Power",
    " Sqrt",
    " Linear",
    " Quadratic"};

const char *f_quad[ITEMS_QUAD] = {
    " y = ax^2 + bx + c",
    " y = ax^2"};

const char *linear_submenu[ITEMS_LINEAR] = {
    " Table",
    " Parallel",
    " Point check",
    " Find X",
    " Find Y"};

const char *quad_submenu_1[ITEMS_QUAD_1] = {
    " Table",
    " Vertex"};

const char *quad_submenu_2[ITEMS_QUAD_2] = {
    " Table",
    " Vertex",
    " Intersect",
    " Find x",
    " Find y"};


void draw_num(int num)  // Display a number using a large font
{
    oled.clear();
    oled.setScale(4);
    if (num < 0)
    {
        oled.setCursor(35, 2);
    }
    else
    {
        oled.setCursor(50, 2);
    }
    oled.print(num);
    oled.update();
}


void drawText(const char *text)  // Display text using a large font
{
    oled.clear();
    oled.setScale(4);
    oled.setCursor(10, 2);
    oled.print(text);
    oled.update();
}

const uint8_t no_solution[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0xe0, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0xf8, 0x3c, 0x0e, 0x06, 0x07, 0x03, 0x03, 0xc3, 0xe3, 0x73, 0x3f, 0x1e, 0x0f, 0x3f,
    0xf8, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x1f, 0xbc, 0xf0, 0xf0, 0xf8, 0xde,
    0xc7, 0xc3, 0xc1, 0xc0, 0xc0, 0xe0, 0x70, 0x3c, 0x1f, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x03, 0x03, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

// Solve quadratic equation ax^2 + bx + c = 0
// and display the discriminant and roots
void slowing(int a, int b, int c)
{
    
    float D = b * b - 4 * a * c;  // Calculate the discriminant
    oled.clear();
    oled.setScale(1);
    oled.home();
    oled.print(a);
    oled.print("^2x + ");
    oled.print(b);
    oled.print("x + ");
    oled.print(c);
    oled.setCursor(0, 2);
    oled.print("D = ");
    oled.print(b);
    oled.print("^2 - 4*");
    oled.print(a);
    oled.print("*");
    oled.print(c);
    oled.setCursor(0, 3);
    oled.print("D = ");
    oled.print(D);
    oled.update();
    if (D < 0)
    {
        oled.drawBitmap(0, 21, no_solution, 128, 64);
        oled.update();
    }
    else if (D == 0.0)
    {
        float x = (-1.0 * b) / (2.0 * a);
        oled.setCursor(0, 4);
        oled.print("x = ");
        oled.print("(");
        oled.print(-1 * b);
        oled.print(")");
        oled.print(" / ");
        oled.print(2 * a);
        oled.print(" = ");
        oled.print(x);
        oled.update();
    }
    else if (D > 0.0)
    {
        float x1 = (-1.0 * b + sqrt(D)) / (2.0 * a);
        float x2 = (-1.0 * b - sqrt(D)) / (2.0 * a);
        oled.setCursor(0, 4);
        oled.print("x1 = ");
        oled.print("(");
        oled.print(-1 * b);
        oled.print("+");
        oled.print(sqrt(D));
        oled.print(")");
        oled.print("/");
        oled.print(2 * a);
        oled.setCursor(0, 5);
        oled.print("x1 = ");
        oled.print(x1);
        oled.setCursor(0, 6);
        oled.print("x2 = ");
        oled.print("(");
        oled.print(-1 * b);
        oled.print("-");
        oled.print(sqrt(D));
        oled.print(")");
        oled.print("/");
        oled.print(2 * a);
        oled.setCursor(0, 7);
        oled.print("x2 = ");
        oled.print(x2);
        oled.update();
    }
}

void printPointer(uint8_t pointer)
{
    oled.setCursor(0, pointer);
    oled.print(">");
}

enum MainState
{
    MAIN_MENU,
    QUAD_EQUATION,
    POWER_CALC,
    SQRT_CALC,
    LINEAR_FUNC,
    QUADRATIC_FUNC
};

enum Main_Menu_Items{
    QUAD,
    POWER,
    SQRT,
    LINEAR,
    QUADRATIC
};

enum Quad_Equation{
    QUAD_EQUATION_WAIT_A_INPUT,
    QUAD_EQUATION_INPUT_A,
    QUAD_EQUATION_WAIT_B_INPUT,
    QUAD_EQUATION_INPUT_B,
    QUAD_EQUATION_WAIT_C_INPUT,
    QUAD_EQUATION_INPUT_C,
    QUAD_EQUATION_CALCULATE,
    QUAD_EQUATION_WAIT_RESTART
};

enum Power_Calc{
    POWER_WAIT_NUM_INPUT,
    POWER_INPUT_NUM,
    POWER_WAIT_POWER_INPUT,
    POWER_INPUT_POWER,
    POWER_SHOW_RESULT,
    POWER_WAIT_RESTART
};
enum SQRT_CALC{
    SQRT_CALC_WAIT_NUM_INPUT,
    SQRT_CALC_INPUT_NUM,
    SQRT_CALC_SHOW_RESULT
};

enum Linear_Func {
    LINEAR_FUNC_WAIT_K_INPUT,          
    LINEAR_FUNC_INPUT_K,               
    LINEAR_FUNC_WAIT_B_INPUT,          
    LINEAR_FUNC_INPUT_B,               
    LINEAR_FUNC_MENU,                  
    LINEAR_FUNC_WAIT_TABLE_EXIT,       
    LINEAR_FUNC_WAIT_POINT_X_INPUT,    
    LINEAR_FUNC_INPUT_POINT_X,        
    LINEAR_FUNC_WAIT_POINT_Y_INPUT,    
    LINEAR_FUNC_INPUT_POINT_Y,         
    LINEAR_FUNC_WAIT_RESULT_EXIT,      
    LINEAR_FUNC_WAIT_CHECK_X_INPUT,    
    LINEAR_FUNC_INPUT_CHECK_X,         
    LINEAR_FUNC_WAIT_CHECK_Y_INPUT,    
    LINEAR_FUNC_INPUT_CHECK_Y,         
    LINEAR_FUNC_WAIT_CHECK_EXIT,       
    LINEAR_FUNC_WAIT_Y_INPUT,          
    LINEAR_FUNC_INPUT_Y,               
    LINEAR_FUNC_WAIT_X_RESULT_EXIT,    
    LINEAR_FUNC_WAIT_X_INPUT,          
    LINEAR_FUNC_INPUT_X,               
    LINEAR_FUNC_WAIT_Y_RESULT_EXIT     
};

enum Linear_Func_Menu{
    LINEAR_FUNC_MENU_TABLE,
    LINEAR_FUNC_MENU_PARALLEL,
    LINEAR_FUNC_MENU_POINT_CHECK,
    LINEAR_FUNC_MENU_FIND_X,
    LINEAR_FUNC_MENU_FIND_Y
};

enum Quad_Func {
    QUAD_FUNC_MENU,

    // y = ax² + bx + c
    QUAD_FUNC_WAIT_A_INPUT,
    QUAD_FUNC_INPUT_A,

    QUAD_FUNC_WAIT_B_INPUT,
    QUAD_FUNC_INPUT_B,

    QUAD_FUNC_WAIT_C_INPUT,
    QUAD_FUNC_INPUT_C,

    QUAD_FUNC_MENU_1,

    QUAD_FUNC_PRINT_VERTEX_X,          //print "Vertex x"
    QUAD_FUNC_WAIT_VERTEX_X_INPUT,
    QUAD_FUNC_INPUT_VERTEX_X,

    QUAD_FUNC_WAIT_TABLE_EXIT,

    QUAD_FUNC_SHOW_VERTEX,
    QUAD_FUNC_WAIT_VERTEX_EXIT,

    // y = ax²
    QUAD_FUNC_WAIT_SIMPLE_A_INPUT,
    QUAD_FUNC_INPUT_SIMPLE_A,

    QUAD_FUNC_MENU_2,

    QUAD_FUNC_SHOW_TABLE,
    QUAD_FUNC_WAIT_TABLE_SIMPLE_EXIT,
    QUAD_FUNC_SHOW_VERTEX_SIMPLE,
    QUAD_FUNC_WAIT_VERTEX_SIMPLE_EXIT,

    QUAD_FUNC_WAIT_INTERSECT_Y_INPUT,
    QUAD_FUNC_INPUT_INTERSECT_Y,
    QUAD_FUNC_PRINT_INTERSECT_Y,
    QUAD_FUNC_WAIT_INTERSECT_EXIT,

    QUAD_FUNC_WAIT_Y_INPUT,
    QUAD_FUNC_INPUT_Y,
    QUAD_FUNC_WAIT_X_RESULT_EXIT,

    QUAD_FUNC_WAIT_X_INPUT,
    QUAD_FUNC_INPUT_X,
    QUAD_FUNC_WAIT_Y_RESULT_EXIT
};

enum QuadFuncType {
    QUAD_FUNC_FULL,      // y = ax^2 + bx + c
    QUAD_FUNC_SIMPLE     // y = ax^2
};

enum QuadFuncMenu1 {
    QUAD_FUNC_MENU1_TABLE,
    QUAD_FUNC_MENU1_VERTEX
};

enum QuadFuncMenu2 {
    QUAD_FUNC_MENU2_TABLE,
    QUAD_FUNC_MENU2_VERTEX,
    QUAD_FUNC_MENU2_INTERSECT,
    QUAD_FUNC_MENU2_FIND_X,
    QUAD_FUNC_MENU2_FIND_Y
};

void setup()
{
    Wire.setSDA(8);
    Wire.setSCL(9);
    Wire.begin();
    oled.init();
    oled.clear();
    oled.home();
    oled.update();
    oled.setScale(1);
    Wire.setClock(800000L); 
    oled.setContrast(255);
    up.setTimeout(500);     
    up.setStepTimeout(150); 

    down.setTimeout(500);
    down.setStepTimeout(150);

}

void loop()
{
    static int8_t pointer = 0;
    static int8_t pointer_linear = 0;
    static int8_t pointer_quad = 0;
    static int8_t pointer_quad_sub = 0;
    static int8_t pointer_quad_sub_1 = 0;

    up.tick();
    down.tick();
    ok.tick();
    back.tick();

    bool upClick = up.isClick();
    bool upStep = up.isStep();
    bool downClick = down.isClick();
    bool downStep = down.isStep();
    bool okClick = ok.isClick();
    bool backClick = back.isClick();
    if (backClick){

    state_all = MAIN_MENU;

    a = 0;
    b = 0;
    c = 0;

    k = 0;
    B = 0;

    x = 0;
    y = 0;

    x_line = 0;
    y_line = 0;

    x_x = 0;
    y_y = 0;

    num = 0;
    power = 0;
    num_sqrt = 0;

    a_quad = 0;
    b_quad = 0;
    c_quad = 0;

    quad_x = 0;
    quad_y = 0;
    a_quad_1 = 0;

    state_linear = LINEAR_FUNC_WAIT_K_INPUT;
    state_parallel = 0; 

    state = QUAD_EQUATION_WAIT_A_INPUT;
    state_power = POWER_WAIT_NUM_INPUT;
    state_sqrt = SQRT_CALC_WAIT_NUM_INPUT;
    state_quad = QUAD_FUNC_MENU;

    oled.clear();
    oled.home();
    oled.setScale(1);
    oled.update();

    return;
}
    switch (state_all)
    {

    case MAIN_MENU:
        if (upClick)
        {
            pointer--;

            if (pointer < 0)
            {
                pointer = ITEMS - 1;
            }
        }
        if (downClick)
        {
            pointer++;
            if (pointer > ITEMS - 1)
            {
                pointer = 0;
            }
        }

        oled.clear(); 
        oled.home();  

        for (uint8_t i = 0; i < ITEMS; i++)
        {
            oled.setCursor(1, i);
            oled.print(menu[i]);
        }
        printPointer(pointer);
        oled.update();
        if (okClick)
        {
            switch (pointer)
            {
            case QUAD:
                state_all = QUAD_EQUATION;
                timer = millis();
                oled.clear();
                oled.home();
                oled.setScale(4);
                drawText("Set a");
                break;
            case POWER:
                state_all = POWER_CALC;
                timer_power = millis();
                oled.clear();
                oled.setScale(3);
                oled.setCursor(0, 2);
                oled.print("Set num");
                oled.update();
                break;
            case SQRT:
                state_all = SQRT_CALC;
                timer_sqrt = millis();
                oled.clear();
                oled.setScale(3);
                oled.setCursor(0, 2);
                oled.print("Set num");
                oled.update();
                break;
            case LINEAR:
                timer_linear = millis();
                state_all = LINEAR_FUNC;
                drawText("Set k");
                break;
            case QUADRATIC:
                timer_quad = millis();
                state_all = QUADRATIC_FUNC;
                break;
            }
        }
        break;
    case QUAD_EQUATION:
        switch (state)
        {
        case QUAD_EQUATION_WAIT_A_INPUT:
            if (millis() - timer > 1500)
            {
                timer = millis();
                state = QUAD_EQUATION_INPUT_A;
                draw_num(a);
            }
            break;
        case QUAD_EQUATION_INPUT_A:
            if (upClick)
            {
                a++;
                draw_num(a);
            }
            if (upStep)
            {
                a += 5;
                draw_num(a);
            }
            if (downClick)
            {
                a--;
                draw_num(a);
            }
            if (downStep)
            {
                a -= 5;
                draw_num(a);
            }
            if (okClick)
            {
                state = QUAD_EQUATION_WAIT_B_INPUT;
                timer = millis();
                drawText("Set b");
            }
            break;
        case QUAD_EQUATION_WAIT_B_INPUT:
            if (millis() - timer > 1500)
            {
                timer = millis();
                state = QUAD_EQUATION_INPUT_B;
                draw_num(b);
            }
            break;
        case QUAD_EQUATION_INPUT_B:
            if (upClick)
            {
                b++;
                draw_num(b);
            }
            if (upStep)
            {
                b += 5;
                draw_num(b);
            }
            if (downClick)
            {
                b--;
                draw_num(b);
            }
            if (downStep)
            {
                b -= 5;
                draw_num(b);
            }
            if (okClick)
            {
                state = QUAD_EQUATION_WAIT_C_INPUT;
                timer = millis();
                drawText("Set c");
            }
            break;
        case QUAD_EQUATION_WAIT_C_INPUT:
            if (millis() - timer > 1500)
            {
                timer = millis();
                state = QUAD_EQUATION_INPUT_C;
                draw_num(c);
            }
            break;
        case QUAD_EQUATION_INPUT_C:
            if (upClick)
            {
                c++;
                draw_num(c);
            }
            if (upStep)
            {
                c += 5;
                draw_num(c);
            }
            if (downClick)
            {
                c--;
                draw_num(c);
            }
            if (downStep)
            {
                c -= 5;
                draw_num(c);
            }
            if (okClick)
            {
                state = QUAD_EQUATION_CALCULATE;
                timer = millis();
            }
            break;
        case QUAD_EQUATION_CALCULATE:
            slowing(a, b, c);
            state = QUAD_EQUATION_WAIT_RESTART;
            break;
        case QUAD_EQUATION_WAIT_RESTART:
            if (okClick)
            {
                a = 0;
                b = 0;
                c = 0;
                state = QUAD_EQUATION_WAIT_A_INPUT;
                timer = millis();
                oled.setScale(4);
                drawText("Set a");
            }
            break;
        }
        break;

    case POWER_CALC:
        switch (state_power)
        {
        case POWER_WAIT_NUM_INPUT:
            if (millis() - timer_power > 1500)
            {
                timer_power = millis();
                oled.clear();
                oled.setScale(4);
                oled.setCursor(50, 2);
                oled.print(num);
                oled.update();
                state_power = POWER_INPUT_NUM;
                break;
            }
        case POWER_INPUT_NUM:
            if (upClick)
            {
                num++;
                draw_num(num);
            }
            if (upStep)
            {
                num += 5;
                draw_num(num);
            }
            if (downClick)
            {
                num--;
                draw_num(num);
            }
            if (downStep)
            {
                num -= 5;
                draw_num(num);
            }
            if (okClick)
            {
                state_power = POWER_WAIT_POWER_INPUT;
                oled.clear();
                oled.setScale(2);
                oled.setCursor(11, 3);
                oled.print("Set power");
                oled.update();
                timer_power = millis();
            }
            break;
        case POWER_WAIT_POWER_INPUT:
            if (millis() - timer_power > 1500)
            {

                timer_power = millis();
                oled.clear();
                oled.setScale(4);
                oled.setCursor(50, 2);
                oled.print(power);
                oled.update();
                state_power = POWER_INPUT_POWER;
            }
            break;
        case POWER_INPUT_POWER:
            if (upClick)
            {
                power++;
                draw_num(power);
            }
            if (upStep)
            {
                power += 5;
                draw_num(power);

            }
            if (downClick)
            {
                power--;
                draw_num(power);
                
            }
            if (downStep)
            {
                power -= 5;
                draw_num(power);
                
            }
            if (okClick)
            {
                state_power = POWER_SHOW_RESULT;
            }
            break;
        case POWER_SHOW_RESULT:
            oled.clear();
            if (power > 0)
            {
                oled.setScale(2);
            }
            else
            {
                oled.setScale(1);
            }
            oled.home();
            oled.print(num);
            oled.print("^");
            oled.print(power);
            oled.print("=");
            oled.setCursor(0, 2);
            if (power > 0)
            {
                oled.print(int(pow(num, power)));
            }
            else
            {
                oled.print(pow(num, power));
            }
            oled.update();
            state_power = POWER_WAIT_RESTART;
            break;
        case POWER_WAIT_RESTART:
            if (okClick)
            {
                state_power = 0;
                num = 0;
                power = 0;
                oled.clear();
                oled.setScale(3);
                oled.setCursor(0, 2);
                oled.print("Set num");
                oled.update();
                timer_power = millis();
            }
            break;
        }
        break;

    case SQRT_CALC:
        switch (state_sqrt)
        {
        case SQRT_CALC_WAIT_NUM_INPUT:
            if (millis() - timer_sqrt > 1500)
            {
                timer_sqrt = millis();
                oled.clear();
                oled.setScale(4);
                oled.setCursor(40, 2);
                oled.print(num_sqrt);
                oled.update();
                state_sqrt = SQRT_CALC_INPUT_NUM;
                break;
            }
        case SQRT_CALC_INPUT_NUM:
            if (upClick)
            {
                num_sqrt++;
                draw_num(num_sqrt);
            }
            if (upStep)
            {
                num_sqrt += 5;
                draw_num(num_sqrt);
            }
            if (downClick)
            {
                num_sqrt--;
                if (num_sqrt < 0)
                {
                    num_sqrt = 0;
                }
                draw_num(num_sqrt);
            }
            if (downStep)
            {
                num_sqrt -= 5;
                
                if (num_sqrt < 0)
                {
                    num_sqrt = 0;
                }
               draw_num(num_sqrt);
            }
            if (okClick)
            {
                state_sqrt = SQRT_CALC_SHOW_RESULT;
            }
            break;
        case SQRT_CALC_SHOW_RESULT:
            oled.clear();
            oled.home();
            oled.setScale(2);
            oled.print("sqrt(");
            oled.print(num_sqrt);
            oled.print(") = ");
            oled.setCursor(0, 2);
            oled.print(sqrt(float(num_sqrt)));
            oled.update();
            if (okClick)
            {
                state_sqrt = SQRT_CALC_WAIT_NUM_INPUT;
                num_sqrt = 0;
                oled.clear();
                oled.setScale(3);
                oled.setCursor(0, 2);
                oled.print("Set num");
                oled.update();
                timer_sqrt = millis();
            }
            break;
        }
        break;
    case LINEAR_FUNC:
        switch (state_linear)
        {
        case LINEAR_FUNC_WAIT_K_INPUT:
            if (millis() - timer_linear > 1500)
            {
                timer_linear = millis();
                draw_num(k);
                state_linear = LINEAR_FUNC_INPUT_K;
            }
            break;
        case LINEAR_FUNC_INPUT_K:
            if (upClick)
            {
                k++;
                draw_num(k);
            }
            if (upStep)
            {
                k += 5;
                draw_num(k);
            }
            if (downClick)
            {
                k--;
                draw_num(k);
            }
            if (downStep)
            {
                k -= 5;
                draw_num(k);
            }
            if (okClick)
            {
                state_linear = LINEAR_FUNC_WAIT_B_INPUT;
                timer_linear = millis();
                drawText("Set b");
            }
            break;
        case LINEAR_FUNC_WAIT_B_INPUT:
            if (millis() - timer_linear > 1500)
            {
                timer_linear = millis();
                draw_num(B);
                state_linear = LINEAR_FUNC_INPUT_B;
            }
            break;
        case LINEAR_FUNC_INPUT_B:
            if (upClick)
            {
                B++;
                draw_num(B);
            }
            if (upStep)
            {
                B += 5;
                draw_num(B);
            }
            if (downClick)
            {
                B--;
                draw_num(B);
            }
            if (downStep)
            {
                B -= 5;
                draw_num(B);
            }
            if (okClick)
            {
                state_linear = LINEAR_FUNC_MENU;
            }
            break;
        case LINEAR_FUNC_MENU:
            if (upClick)
            {
                pointer_linear--;

                if (pointer_linear < 0)
                {
                    pointer_linear = ITEMS_LINEAR - 1;
                }
            }
            if (downClick)
            {
                pointer_linear++;
                if (pointer_linear > ITEMS_LINEAR - 1)
                {
                    pointer_linear = 0;
                }
            }

            oled.clear();
            oled.setScale(1);
            oled.home();

            for (uint8_t o = 0; o < ITEMS_LINEAR; o++)
            {
                oled.setCursor(1, o);
                oled.print(linear_submenu[o]);
            }
            printPointer(pointer_linear);
            oled.update();
            if (okClick)
            {
                switch (pointer_linear)
                {
                case LINEAR_FUNC_MENU_TABLE:
                    oled.clear();
                    oled.setScale(1);
                    oled.home();
                    oled.print("y = ");
                    oled.print(k);
                    oled.print("x + ");
                    oled.print(B);
                    oled.setCursor(0, 1);
                    oled.print("x  1  0  -1");
                    oled.setCursor(0, 2);
                    oled.print("y  ");
                    oled.print((k * 1) + B);
                    oled.print("  ");
                    oled.print((k * 0) + B);
                    oled.print("  ");
                    oled.print((k * (-1)) + B);
                    oled.update();
                    state_linear = LINEAR_FUNC_WAIT_TABLE_EXIT;
                    timer_linear = millis();
                    break;
                case LINEAR_FUNC_MENU_PARALLEL:
                    state_linear = LINEAR_FUNC_WAIT_POINT_X_INPUT;
                    timer_linear = millis();
                    drawText("Set x");
                    break;
                case LINEAR_FUNC_MENU_POINT_CHECK:
                    state_linear = LINEAR_FUNC_WAIT_CHECK_X_INPUT;
                    timer_linear = millis();
                    drawText("Set x");
                    break;
                case LINEAR_FUNC_MENU_FIND_X:
                    state_linear = LINEAR_FUNC_WAIT_Y_INPUT;
                    timer_linear = millis();
                    drawText("Set y");
                    break;
                case LINEAR_FUNC_MENU_FIND_Y:
                    state_linear = LINEAR_FUNC_WAIT_X_INPUT;
                    timer_linear = millis();
                    drawText("Set x");
                    break;
                }
            }
            break;
        case LINEAR_FUNC_WAIT_TABLE_EXIT:
            if (okClick)
            {
                state_linear = LINEAR_FUNC_MENU;
            }
            break;
        case LINEAR_FUNC_WAIT_POINT_X_INPUT:
            if (millis() - timer_linear > 1500)
            {
                draw_num(x);
                state_linear = LINEAR_FUNC_INPUT_POINT_X;
            }
            break;
        case LINEAR_FUNC_INPUT_POINT_X:
            if (upClick)
            {
                x++;
                draw_num(x);
            }
            if (upStep)
            {
                x += 5;
                draw_num(x);
            }
            if (downClick)
            {
                x--;
                draw_num(x);
            }
            if (downStep)
            {
                x -= 5;
                draw_num(x);
            }

            if (okClick)
            {
                timer_linear = millis();
                state_linear = LINEAR_FUNC_WAIT_POINT_Y_INPUT;
                drawText("Set y");
            }
            break;
        case LINEAR_FUNC_WAIT_POINT_Y_INPUT:
            if (millis() - timer_linear > 1500)
            {
                draw_num(y);
                state_linear = LINEAR_FUNC_INPUT_POINT_Y;
            }
            break;
        case LINEAR_FUNC_INPUT_POINT_Y:
            if (upClick)
            {
                y++;
                draw_num(y);
            }
            if (upStep)
            {
                y += 5;
                draw_num(y);
            }
            if (downClick)
            {
                y--;
                draw_num(y);
            }
            if (downStep)
            {
                y -= 5;
                draw_num(y);
            }

            if (okClick)
            {
                oled.clear();
                oled.setScale(1);
                oled.home();
                oled.print("y = ");
                oled.print(k);
                oled.print("x + ");
                oled.print(B);
                oled.setCursor(0, 1);
                oled.print("b = ");
                oled.print(y);
                oled.print(" - ");
                oled.print(k * x);
                oled.setCursor(0, 2);
                oled.print("y = ");
                oled.print(k);
                oled.print("x +");
                oled.print(y - k * x);
                oled.update();
                state_linear = LINEAR_FUNC_WAIT_RESULT_EXIT;
            }
            break;
        case LINEAR_FUNC_WAIT_RESULT_EXIT:
            if (okClick)
            {
                state_linear = LINEAR_FUNC_MENU;
            }
            break;
        case LINEAR_FUNC_WAIT_CHECK_X_INPUT:
            if (millis() - timer_linear > 1500)
            {
                draw_num(x_line);
                state_linear = LINEAR_FUNC_INPUT_CHECK_X;
            }
            break;
        case LINEAR_FUNC_INPUT_CHECK_X:
            if (upClick)
            {
                x_line++;
                draw_num(x_line);
            }
            if (upStep)
            {
                x_line += 5;
                draw_num(x_line);
            }
            if (downClick)
            {
                x_line--;
                draw_num(x_line);
            }
            if (downStep)
            {
                x_line -= 5;
                draw_num(x_line);
            }

            if (okClick)
            {
                timer_linear = millis();
                state_linear = LINEAR_FUNC_WAIT_CHECK_Y_INPUT;
                drawText("Set y");
            }
            break;
        case LINEAR_FUNC_WAIT_CHECK_Y_INPUT:
            if (millis() - timer_linear > 1500)
            {
                draw_num(y_line);
                state_linear = LINEAR_FUNC_INPUT_CHECK_Y;
            }
            break;
        case LINEAR_FUNC_INPUT_CHECK_Y:
            if (upClick)
            {
                y_line++;
                draw_num(y_line);
            }
            if (upStep)
            {
                y_line += 5;
                draw_num(y_line);
            }
            if (downClick)
            {
                y_line--;
                draw_num(y_line);
            }
            if (downStep)
            {
                y_line -= 5;
                draw_num(y_line);
            }

            if (okClick)
            {
                oled.clear();
                oled.setScale(1);
                oled.home();
                oled.print("y = ");
                oled.print(k);
                oled.print("x + ");
                oled.print(B);
                oled.setCursor(0, 1);
                oled.print(y_line);
                oled.print(" = ");
                oled.print(k * x_line + B);
                if (y_line == k * x_line + B)
                {
                    oled.setCursor(0, 2);
                    oled.print("On line");
                }
                else
                {
                    oled.drawBitmap(0, 21, no_solution, 128, 64);
                }
                oled.update();
                state_linear = LINEAR_FUNC_WAIT_CHECK_EXIT;
            }
            break;
        case LINEAR_FUNC_WAIT_CHECK_EXIT:
            if (okClick)
            {
                state_linear = LINEAR_FUNC_MENU; 
            }
            break;
        case LINEAR_FUNC_WAIT_Y_INPUT:
            if (millis() - timer_linear > 1500)
            {
                draw_num(y_y);
                state_linear = LINEAR_FUNC_INPUT_Y;
            }
            break;
        case LINEAR_FUNC_INPUT_Y:
            if (upClick)
            {
                y_y++;
                draw_num(y_y);
            }
            if (upStep)
            {
                y_y += 5;
                draw_num(y_y);
            }
            if (downClick)
            {
                y_y--;
                draw_num(y_y);
            }
            if (downStep)
            {
                y_y -= 5;
                draw_num(y_y);
            }

            if (okClick)
            {
                oled.clear();
                oled.setScale(1);
                oled.home();
                oled.print(y_y);
                oled.print(" = ");
                oled.print(k);
                oled.print("x + ");
                oled.print(B);
                oled.print("x = ");
                oled.print(y_y - B);
                oled.print(" / ");
                oled.print(k);
                oled.setCursor(0, 1);
                oled.print("x = ");
                oled.print((float(y_y) - float(B)) / float(k));
                oled.update();
                state_linear = LINEAR_FUNC_WAIT_X_RESULT_EXIT;
            }
            break;
        case LINEAR_FUNC_WAIT_X_RESULT_EXIT:
            if (okClick)
            {
                x_x = 0;
                y_y = 0;
                state_linear = LINEAR_FUNC_MENU; 
            }
            break;
        case LINEAR_FUNC_WAIT_X_INPUT:
            if (millis() - timer_linear > 1500)
            {
                draw_num(x_x);
                state_linear = LINEAR_FUNC_INPUT_X;
            }
            break;
        case LINEAR_FUNC_INPUT_X:
            if (upClick)
            {
                x_x++;
                draw_num(x_x);
            }
            if (upStep)
            {
                x_x += 5;
                draw_num(x_x);
            }
            if (downClick)
            {
                x_x--;
                draw_num(x_x);
            }
            if (downStep)
            {
                x_x -= 5;
                draw_num(x_x);
            }

            if (okClick)
            {
                oled.clear();
                oled.setScale(1);
                oled.home();
                oled.print("y = ");
                oled.print(k);
                oled.print(" * ");
                oled.print(x_x);
                oled.print(" + ");
                oled.print(B);
                oled.setCursor(0, 1);
                oled.print("y = ");
                oled.print((float(x_x) * float(k)) + float(B));
                oled.update();
                state_linear = LINEAR_FUNC_WAIT_Y_RESULT_EXIT;
            }
            break;
        case LINEAR_FUNC_WAIT_Y_RESULT_EXIT:
            if (okClick)
            {
                x_x = 0;
                y_y = 0;
                state_linear = LINEAR_FUNC_MENU; 
            }
            break;
        }
        break;
    case QUADRATIC_FUNC:
        switch (state_quad)
        {

        case QUAD_FUNC_MENU:
            if (upClick)
            {
                pointer_quad--;

                if (pointer_quad < 0)
                {
                    pointer_quad = ITEMS_QUAD - 1;
                }
            }
            if (downClick)
            {
                pointer_quad++;

                if (pointer_quad > ITEMS_QUAD - 1)
                {
                    pointer_quad = 0;
                }
            }

            oled.clear();
            oled.setScale(1);
            oled.home();

            for (uint8_t v = 0; v < ITEMS_QUAD; v++)
            {
                oled.setCursor(1, v);
                oled.print(f_quad[v]);
            }
            printPointer(pointer_quad);
            oled.update();

            if (okClick)
            {
                switch (pointer_quad)
                {
                case QUAD_FUNC_FULL:
                    state_quad = QUAD_FUNC_WAIT_A_INPUT;
                    timer_quad = millis();
                    drawText("Set a");
                    break;
                case QUAD_FUNC_SIMPLE :
                    timer_quad = millis();
                    drawText("Set a");
                    state_quad = QUAD_FUNC_WAIT_SIMPLE_A_INPUT;
                    break;
                }
            }
            break;

        case QUAD_FUNC_WAIT_A_INPUT:
            if (millis() - timer_quad > 1500)
            {
                timer_quad = millis();
                state_quad = QUAD_FUNC_INPUT_A;
                draw_num(a_quad);
            }
            break;

        case QUAD_FUNC_INPUT_A:
            if (upClick)
            {
                a_quad++;
                draw_num(a_quad);
            }
            if (upStep)
            {
                a_quad += 5;
                draw_num(a_quad);
            }
            if (downClick)
            {
                a_quad--;
                draw_num(a_quad);
            }
            if (downStep)
            {
                a_quad -= 5;
                draw_num(a_quad);
            }
            if (okClick)
            {
                state_quad = QUAD_FUNC_WAIT_B_INPUT;
                timer_quad = millis();
                drawText("Set b");
            }
            break;

        case QUAD_FUNC_WAIT_B_INPUT:
            if (millis() - timer_quad > 1500)
            {
                timer_quad = millis();
                state_quad = QUAD_FUNC_INPUT_B;
                draw_num(b_quad);
            }
            break;

        case QUAD_FUNC_INPUT_B:
            if (upClick)
            {
                b_quad++;
                draw_num(b_quad);
            }
            if (upStep)
            {
                b_quad += 5;
                draw_num(b_quad);
            }
            if (downClick)
            {
                b_quad--;
                draw_num(b_quad);
            }
            if (downStep)
            {
                b_quad -= 5;
                draw_num(b_quad);
            }
            if (okClick)
            {
                state_quad = QUAD_FUNC_WAIT_C_INPUT;
                timer_quad = millis();
                drawText("Set c");
            }
            break;

        case QUAD_FUNC_WAIT_C_INPUT:
            if (millis() - timer_quad > 1500)
            {
                timer_quad = millis();
                state_quad = QUAD_FUNC_INPUT_C;
                draw_num(c_quad);
            }
            break;

        case QUAD_FUNC_INPUT_C:
            if (upClick)
            {
                c_quad++;
                draw_num(c_quad);
            }
            if (upStep)
            {
                c_quad += 5;
                draw_num(c_quad);
            }
            if (downClick)
            {
                c_quad--;
                draw_num(c_quad);
            }
            if (downStep)
            {
                c_quad -= 5;
                draw_num(c_quad);
            }
            if (okClick)
            {
                state_quad = QUAD_FUNC_MENU_1;
                timer_quad = millis();
            }
            break;

        case QUAD_FUNC_MENU_1:
            if (upClick)
            {
                pointer_quad_sub--;

                if (pointer_quad_sub < 0)
                {
                    pointer_quad_sub = ITEMS_QUAD_1 - 1;
                }
            }
            if (downClick)
            {
                pointer_quad_sub++;
                if (pointer_quad_sub > ITEMS_QUAD_1 - 1)
                {
                    pointer_quad_sub = 0;
                }
            }

            oled.clear();
            oled.setScale(1);
            oled.home();

            for (uint8_t v = 0; v < ITEMS_QUAD_1; v++)
            {
                oled.setCursor(1, v);
                oled.print(quad_submenu_1[v]);
            }
            printPointer(pointer_quad_sub);
            oled.update();

            if (okClick)
            {
                switch (pointer_quad_sub)
                {
                case QUAD_FUNC_MENU1_TABLE:
                    timer_quad = millis();
                    state_quad = QUAD_FUNC_PRINT_VERTEX_X;
                    break;
                case QUAD_FUNC_MENU1_VERTEX:
                    state_quad = QUAD_FUNC_SHOW_VERTEX;
                    break;
                }
            }
            break;
        case QUAD_FUNC_PRINT_VERTEX_X:
            oled.clear();
            oled.setScale(2);
            oled.setCursor(15, 3);
            oled.print("Vertex x");
            oled.update();
            state_quad = QUAD_FUNC_WAIT_VERTEX_X_INPUT;
            break;
        case QUAD_FUNC_WAIT_VERTEX_X_INPUT:
            if (millis() - timer_quad > 1500)
            {
                draw_num(quad_x);
                state_quad = QUAD_FUNC_INPUT_VERTEX_X;
            }
            break;
        case QUAD_FUNC_INPUT_VERTEX_X:
            if (upClick)
            {
                quad_x++;
                draw_num(quad_x);
            }
            if (upStep)
            {
                quad_x += 5;
                draw_num(quad_x);
            }
            if (downClick)
            {
                quad_x--;
                draw_num(quad_x);
            }
            if (downStep)
            {
                quad_x -= 5;
                draw_num(quad_x);
            }
            if (okClick)
            {
                oled.clear();
                oled.setScale(1);
                oled.home();
                oled.print("y = ");
                oled.print(a_quad);
                oled.print(" x^2 + ");
                oled.print(b_quad);
                oled.print("x + ");
                oled.print(c_quad);
                oled.setCursor(0, 2);
                oled.print("x ");
                oled.print(quad_x - 3);
                oled.print(" ");
                oled.print(quad_x - 2);
                oled.print(" ");
                oled.print(quad_x - 1);
                oled.print(" ");
                oled.print(quad_x);
                oled.print(" ");
                oled.print(quad_x + 1);
                oled.print(" ");
                oled.print(quad_x + 2);
                oled.print(" ");
                oled.print(quad_x + 3);
                oled.setCursor(0, 4);
                oled.print("y ");
                oled.print(a_quad * (quad_x - 3) * (quad_x - 3) + b_quad * (quad_x - 3) + c_quad);
                oled.print(" ");
                oled.print(a_quad * (quad_x - 2) * (quad_x - 2) + b_quad * (quad_x - 2) + c_quad);
                oled.print(" ");
                oled.print(a_quad * (quad_x - 1) * (quad_x - 1) + b_quad * (quad_x - 1) + c_quad);
                oled.print(" ");
                oled.print(a_quad * quad_x * quad_x + b_quad * quad_x + c_quad);
                oled.print(" ");
                oled.print(a_quad * (quad_x + 1) * (quad_x + 1) + b_quad * (quad_x + 1) + c_quad);
                oled.setCursor(0, 6);
                oled.print(a_quad * (quad_x + 2) * (quad_x + 2) + b_quad * (quad_x + 2) + c_quad);
                oled.print(" ");
                oled.print(a_quad * (quad_x + 3) * (quad_x + 3) + b_quad * (quad_x + 3) + c_quad);

                oled.update();
                state_quad = QUAD_FUNC_WAIT_TABLE_EXIT;
            }
            break;
       
        case QUAD_FUNC_WAIT_TABLE_EXIT:
            if (okClick)
            {
                state_quad = QUAD_FUNC_MENU_1;
                quad_x = 0;
                quad_y = 0;
            }
            break;
        case QUAD_FUNC_SHOW_VERTEX:
            oled.clear();
            oled.setScale(1);
            oled.home();
            oled.print("xv = ");
            oled.print(-1.0 * b_quad);
            oled.print(" / ");
            oled.print(2.0 * a_quad);
            oled.setCursor(0, 1);
            oled.print("xv = ");
            oled.print((-1.0 * b_quad) / (2.0 * a_quad));
            oled.setCursor(0, 3);
            oled.print("yv = ");
            oled.print(a_quad * pow((-1.0 * b_quad) / (2.0 * a_quad), 2) + b_quad * (-1.0 * b_quad) / (2.0 * a_quad) + c_quad);
            oled.update();
            state_quad = QUAD_FUNC_WAIT_VERTEX_EXIT;
            break;
        case QUAD_FUNC_WAIT_VERTEX_EXIT:
            if (okClick)
            {
                state_quad = QUAD_FUNC_MENU_1;
                quad_x = 0;
                quad_y = 0;
            }
            break;
        case QUAD_FUNC_WAIT_SIMPLE_A_INPUT:
            if (millis() - timer_quad > 1500)
            {
                draw_num(a_quad_1);
                state_quad = QUAD_FUNC_INPUT_SIMPLE_A;
            }
            break;
        case QUAD_FUNC_INPUT_SIMPLE_A:
            if (upClick)
            {
                a_quad_1++;
                draw_num(a_quad_1);
            }
            if (upStep)
            {
                a_quad_1 += 5;
                draw_num(a_quad_1);
            }
            if (downClick)
            {
                a_quad_1--;
                draw_num(a_quad_1);
            }
            if (downStep)
            {
                a_quad_1 -= 5;
                draw_num(a_quad_1);
            }
            if (okClick)
            {
                state_quad = QUAD_FUNC_MENU_2;
            }
            break;
        case QUAD_FUNC_MENU_2:
            if (upClick)
            {
                pointer_quad_sub_1--;

                if (pointer_quad_sub_1 < 0)
                {
                    pointer_quad_sub_1 = ITEMS_QUAD_2 - 1;
                }
            }
            if (downClick)
            {
                pointer_quad_sub_1++;
                if (pointer_quad_sub_1 > ITEMS_QUAD_2 - 1)
                {
                    pointer_quad_sub_1 = 0;
                }
            }

            oled.clear();
            oled.setScale(1);
            oled.home();

            for (uint8_t n = 0; n < ITEMS_QUAD_2; n++)
            {
                oled.setCursor(1, n);
                oled.print(quad_submenu_2[n]);
            }
            printPointer(pointer_quad_sub_1);
            oled.update();

            if (okClick)
            {
                switch (pointer_quad_sub_1)
                {
                case QUAD_FUNC_MENU2_TABLE:
                    timer_quad = millis();
                    state_quad = QUAD_FUNC_SHOW_TABLE;
                    break;
                case QUAD_FUNC_MENU2_VERTEX:
                    state_quad = QUAD_FUNC_SHOW_VERTEX_SIMPLE;
                    break;
                case QUAD_FUNC_MENU2_INTERSECT:
                    timer_quad = millis();
                    drawText("Set y");
                    state_quad = QUAD_FUNC_WAIT_INTERSECT_Y_INPUT;
                    break;
                case QUAD_FUNC_MENU2_FIND_X:
                    timer_quad = millis();
                    drawText("Set y");
                    state_quad = QUAD_FUNC_WAIT_Y_INPUT;
                    break;
                case QUAD_FUNC_MENU2_FIND_Y:
                    timer_quad = millis();
                    drawText("Set x");
                    state_quad = QUAD_FUNC_WAIT_X_INPUT;
                    break;
                }
            }
            break;
        case QUAD_FUNC_SHOW_TABLE:
            oled.clear();
            oled.setScale(1);
            oled.home();
            oled.print("y = ");
            oled.print(a_quad_1);
            oled.print(" x^2");
            oled.setCursor(0, 2);
            oled.print("x -3 -2 -1 0 1 2 3");
            oled.setCursor(0, 4);
            oled.print("y ");
            oled.print(a_quad_1 * (-3) * (-3));
            oled.print(" ");
            oled.print(a_quad_1 * (-2) * (-2));
            oled.print(" ");
            oled.print(a_quad_1 * (-1) * (-1));
            oled.print(" ");
            oled.print(a_quad_1 * 0 * 0);
            oled.print(" ");
            oled.print(a_quad_1 * 1 * 1);
            oled.print(" ");
            oled.print(a_quad_1 * 2 * 2);
            oled.print(" ");
            oled.print(a_quad_1 * 3 * 3);
            oled.update();
            state_quad = QUAD_FUNC_WAIT_TABLE_SIMPLE_EXIT;
            break;

        case QUAD_FUNC_WAIT_TABLE_SIMPLE_EXIT:
            if (okClick)
            {
                state_quad = QUAD_FUNC_MENU_2;
            }
            break;
        case QUAD_FUNC_SHOW_VERTEX_SIMPLE:
            oled.clear();
            oled.setScale(1);
            oled.home();
            oled.print("x = 0");
            oled.setCursor(0, 1);
            oled.print("y = 0");
            oled.setCursor(0, 2);
            oled.print("(0 , 0)");
            oled.update();
            state_quad = QUAD_FUNC_WAIT_VERTEX_SIMPLE_EXIT;
            break;
        case QUAD_FUNC_WAIT_VERTEX_SIMPLE_EXIT:
            if (okClick)
            {
                state_quad = QUAD_FUNC_MENU_2;
            }
            break;
        case QUAD_FUNC_WAIT_INTERSECT_Y_INPUT:
            if (millis() - timer_quad > 1500)
            {
                draw_num(quad_y);
                state_quad = QUAD_FUNC_INPUT_INTERSECT_Y;
            }
            break;
        case QUAD_FUNC_INPUT_INTERSECT_Y:
            if (upClick)
            {
                quad_y++;
                draw_num(quad_y);
            }
            if (upStep)
            {
                quad_y += 5;
                draw_num(quad_y);
            }
            if (downClick)
            {
                quad_y--;
                draw_num(quad_y);
            }
            if (downStep)
            {
                quad_y -= 5;
                draw_num(quad_y);
            }
            if (okClick)
            {
                timer_quad = millis();
                state_quad = QUAD_FUNC_PRINT_INTERSECT_Y;
            }
            break;

        case QUAD_FUNC_PRINT_INTERSECT_Y:
            oled.clear();
            oled.home();
            oled.setScale(1);
            if (quad_y < 0)
            {
                oled.drawBitmap(0, 21, no_solution, 128, 64);
                oled.update();
            }
            else if (quad_y == 0)
            {
                oled.print("(0 , 0)");
                oled.update();
            }
            else
            {
                oled.print("x1 = ");
                oled.print(sqrt(float(quad_y) / a_quad_1));
                oled.setCursor(0, 1);
                oled.print("x2 = ");
                oled.print(-sqrt(float(quad_y) / a_quad_1));
                oled.update();
            }
            state_quad = QUAD_FUNC_WAIT_INTERSECT_EXIT;
            break;
        case QUAD_FUNC_WAIT_INTERSECT_EXIT:
            if (okClick)
            {
                timer_quad = millis();
                state_quad = QUAD_FUNC_MENU_2;
                quad_y = 0;
                quad_x = 0;
            }
            break;
        case QUAD_FUNC_WAIT_Y_INPUT:
            if (millis() - timer_quad > 1500)
            {
                draw_num(quad_y);
                state_quad = QUAD_FUNC_INPUT_Y;
            }
            break;
        case QUAD_FUNC_INPUT_Y:
            if (upClick)
            {
                quad_y++;
                draw_num(quad_y);
            }
            if (upStep)
            {
                quad_y += 5;
                draw_num(quad_y);
            }
            if (downClick)
            {
                quad_y--;
                draw_num(quad_y);
            }
            if (downStep)
            {
                quad_y -= 5;
                draw_num(quad_y);
            }
            if (okClick)
            {
                timer_quad = millis();
                state_quad = QUAD_FUNC_WAIT_X_RESULT_EXIT;
            }
            break;

        case QUAD_FUNC_WAIT_X_RESULT_EXIT:
            oled.setScale(1);
            oled.home();
            oled.clear();
            if (a_quad_1 != 0){
                oled.print("x = sqrt(y / a)");
                oled.setCursor(0, 3);
                oled.print("x1 = ");
                oled.print(sqrt(float(quad_y) / float(a_quad_1)), 8);
                oled.setCursor(0,4);
                oled.print("x2 = ");
                oled.print(-sqrt(float(quad_y) / float(a_quad_1)), 8);
                
            }else{
                oled.print("a = 0");
                oled.drawBitmap(0, 21, no_solution, 128, 64);
                
            }
            oled.update();
            if (okClick)
            {
                quad_y = 0;
                quad_x = 0;
                state_quad = QUAD_FUNC_MENU_2;
            }
            break;
        case QUAD_FUNC_WAIT_X_INPUT:
            if (millis() - timer_quad > 1500)
            {
                draw_num(quad_x);
                state_quad = QUAD_FUNC_INPUT_X;
            }
            break;
        case QUAD_FUNC_INPUT_X:
            if (upClick)
            {
                quad_x++;
                draw_num(quad_x);
            }
            if (upStep)
            {
                quad_x += 5;
                draw_num(quad_x);
            }
            if (downClick)
            {
                quad_x--;
                draw_num(quad_x);
            }
            if (downStep)
            {
                quad_x -= 5;
                draw_num(quad_x);
            }
            if (okClick)
            {
                state_quad = QUAD_FUNC_WAIT_Y_RESULT_EXIT;
            }
            break;
        case QUAD_FUNC_WAIT_Y_RESULT_EXIT:
            oled. clear();
            oled.home();
            oled.setScale(1);
            oled.print("y = ax^2");
            oled.setCursor(0 , 2);
            oled.print("y = ");
            oled.print(a_quad_1 * quad_x * quad_x);
            oled.update();
            if (okClick)
            {
                timer_quad = millis();
                quad_y = 0;
                quad_x = 0;
                state_quad = QUAD_FUNC_MENU_2;
            }
            break;
        }
    }
}
