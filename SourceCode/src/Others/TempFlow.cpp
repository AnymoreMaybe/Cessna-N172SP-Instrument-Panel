// Exhaust Gas Temperature and Fuel Flow  - 排气温度燃油流量表

#include "TempFlow.h"


// 基准参数
const double DIAL_RADIUS_BASE = 180.0;
const double CENTER_X_BASE = 400.0;
const double CENTER_Y_BASE = 300.0;

void drawTFF(double centerX, double centerY, double dialRadius, double engine) {

    //initgraph(800, 600);
    //setrendermode(RENDER_MANUAL);
    //setbkcolor(EGERGB(100, 100, 100));
    double current_heading = 0;
    //for (; is_run(); delay_fps(60))
    //{
        //cleardevice();
    settextjustify(LEFT_TEXT, TOP_TEXT);
    current_heading = updateinputFFI(current_heading);//数据变化模拟
    screwFFI(centerX, centerY, dialRadius);//螺丝
    outerCircleFFI(centerX, centerY, dialRadius);//外圈边框
    drawScaleFFI2(centerX, centerY, dialRadius);
    drawScaleFFI1(centerX, centerY, dialRadius);
    leftheadFFI(current_heading, centerX, centerY, dialRadius);
    rightheadFFI(current_heading, centerX, centerY, dialRadius,engine);

    innerCircleFFI(centerX, centerY, dialRadius);//内圈
    buttonFFI(centerX, centerY, dialRadius);//两边黑黑的半圆
    anniuFFI(centerX, centerY, dialRadius);
    drawnumbersFFI(centerX, centerY, dialRadius);//字母



    //    getch();
    //}
    //closegraph();
    //return 0;

}

// 模拟数据输入
double updateinputFFI(double current_heading) {
    static int direction = 1;
    current_heading += direction * 1.5;

    //if (current_heading >= 360) direction = -1;
    //if (current_heading <= 0) direction = 1;
    return current_heading;
}

void screwFFI(double centerX, double centerY, double dialRadius)
{
    // 使用float保证计算精度（根据需求可改为double）
    const float DIAL_RADIUS_F = (float)dialRadius;
    const float CENTER_X_F = (float)centerX;
    const float CENTER_Y_F = (float)centerY;

    // 参数化定义（精确到小数点后6位）
    const float SCREW_OFFSET = DIAL_RADIUS_F * 0.055555556f; // 1/18
    const float ELLIPSE_OFFSET_X = -DIAL_RADIUS_F * 0.111111111f; // -1/9
    const float ELLIPSE_OFFSET_Y = -DIAL_RADIUS_F * 0.166666667f; // -1/6
    const float ELLIPSE_SIZE = DIAL_RADIUS_F * 0.277777778f;  // 5/18
    const float RECT_OFFSET_X = DIAL_RADIUS_F * 0.222222222f;  // 2/9
    const float RECT_OFFSET_Y = DIAL_RADIUS_F * 0.333333333f;  // 1/3
    const float RECT_WIDTH = DIAL_RADIUS_F * 0.555555556f;   // 5/9
    const float RECT_HEIGHT = DIAL_RADIUS_F * 0.611111111f;  // 11/18
    const float CROSS_OFFSET1 = DIAL_RADIUS_F * 0.055555556f;  // 1/18
    const float CROSS_OFFSET2 = DIAL_RADIUS_F * 0.027777778f;  // 1/36
    const float LINE_WIDTH = DIAL_RADIUS_F * 0.016666667f;  // 1/60

    ege_enable_aa(TRUE);

    // 绘制函数（使用浮点坐标）
    auto draw_screw = [&](float cx, float cy) {
        // 精确到小数点后6位的渐变参数
        ege_setpattern_ellipsegradient(
            ege_point{ roundf(cx), roundf(cy) }, // 最终转整数
            EGEACOLOR(0xFF, BLACK),
            roundf(cx + ELLIPSE_OFFSET_X),
            roundf(cy + ELLIPSE_OFFSET_Y),
            roundf(ELLIPSE_SIZE),
            roundf(ELLIPSE_SIZE),
            EGEACOLOR(0, WHITE)
        );
        ege_fillrect(
            roundf(cx - RECT_OFFSET_X),
            roundf(cy - RECT_OFFSET_Y),
            roundf(RECT_WIDTH),
            roundf(RECT_HEIGHT)
        );

        // 灰色渐变层（精确尺寸调整）
        const float adjusted_size = ELLIPSE_SIZE - DIAL_RADIUS_F * 0.055555556f; // 替代原-10
        ege_setpattern_ellipsegradient(
            ege_point{
              roundf(cx - SCREW_OFFSET * 0.5f),
                roundf(cy - SCREW_OFFSET * 0.5f)
            },
            EGEACOLOR(0xFF, EGERGB(170, 170, 170)),
            roundf(cx + ELLIPSE_OFFSET_X),
            roundf(cy + ELLIPSE_OFFSET_Y),
            roundf(adjusted_size),
            roundf(adjusted_size),
            EGEACOLOR(0xFF, EGERGB(20, 20, 20))
        );
        ege_fillrect(
            roundf(cx - RECT_OFFSET_X),
            roundf(cy - RECT_OFFSET_Y),
            roundf(RECT_WIDTH),
            roundf(RECT_HEIGHT)
        );

        // 十字线（亚像素级精度）
        setcolor(EGERGB(30, 30, 30));
        setlinewidth(roundf(LINE_WIDTH));

        const float cross_y = cy - CROSS_OFFSET2 * 2.0f;
        ege_line(
            roundf(cx - CROSS_OFFSET1), roundf(cross_y),
            roundf(cx + CROSS_OFFSET1), roundf(cross_y)
        );

        const float cross_x = cx;
        const float cross_y_start = cy + CROSS_OFFSET2 / 4;
        const float cross_y_end = cy - CROSS_OFFSET2 * 4.0f;
        ege_line(
            roundf(cross_x), roundf(cross_y_start),
            roundf(cross_x), roundf(cross_y_end)
        );
        };

    // 计算四个螺丝中心坐标（浮点运算）
    const float screw_radius = DIAL_RADIUS_F - SCREW_OFFSET;

    // 左上
    draw_screw(
        CENTER_X_F - screw_radius,
        CENTER_Y_F - DIAL_RADIUS_F
    );

    // 右上
    draw_screw(
        CENTER_X_F + screw_radius,
        CENTER_Y_F - DIAL_RADIUS_F
    );

    // 右下
    draw_screw(
        CENTER_X_F + screw_radius,
        CENTER_Y_F + DIAL_RADIUS_F
    );

    // 左下（新增）
    draw_screw(
        CENTER_X_F - screw_radius,
        CENTER_Y_F + DIAL_RADIUS_F
    );
}

void innerCircleFFI(double centerX, double centerY, double dialRadius) {
    // 计算比例因子（基于基准值 DIAL_RADIUS=180）
    const double scale = dialRadius / 180.0; // 基准半径为180，缩放比例

    // 启用抗锯齿
    ege_enable_aa(TRUE);

    // 线宽参数化（基准线宽3，与半径比例无关）
    setlinewidth(3.0);
    setcolor(EGERGB(40, 40, 40));

    // 内圆半径（基准半径减4，按比例缩放）
    const double innerRadius = dialRadius - 4.0 * scale; // 4是基准值，转换为当前半径的比例
    ege_circle(centerX, centerY, innerRadius);

    // 左右垂直线（坐标相对于圆心，基准偏移量100和146按比例缩放）
    const double offsetX = 100.0 * scale;  // 基准X偏移100
    const double offsetY = 146.0 * scale;  // 基准Y偏移146
    ege_line(
        centerX - offsetX, centerY + offsetY,
        centerX - offsetX, centerY - offsetY
    );
    ege_line(
        centerX + offsetX, centerY + offsetY,
        centerX + offsetX, centerY - offsetY
    );
}

//圆盘外框
void outerCircleFFI(double CENTER_X, double CENTER_Y, double DIAL_RADIUS)
{
    ege_enable_aa(TRUE);  // 启用抗锯齿
    // 绘制圆环主体

        //setcolor(BLACK);//描边颜色
        //setlinewidth(15);//线条粗细
        //ege_circle(circle_x, circle_y, circle_r + circle_r / 10);//描边
    float circle_x = CENTER_X;
    float  circle_r = DIAL_RADIUS + 15 * DIAL_RADIUS / 180;
    float  circle_y = CENTER_Y;
    ege_point p5 = { circle_x - circle_r - circle_r / 10 + circle_r / 30 * 11 - circle_r / 4 * 1.4 ,circle_y - circle_r - circle_r / 10 + circle_r / 30 * 11 + circle_r / 2 * 1.5 };
    ege_setpattern_ellipsegradient(p5, EGERGB(190, 190, 190), circle_x - circle_r - circle_r / 10, circle_y - circle_r - circle_r / 10, 2 * (circle_r + circle_r / 10), 2 * (circle_r + circle_r / 10), EGERGB(30, 30, 30));
    ege_fillrect(circle_x - circle_r - circle_r / 10, circle_y - circle_r - circle_r / 10, 2 * (circle_r + circle_r / 10), 2 * (circle_r + circle_r / 10));

    //最外圈

    {
        ege_point p6 = { circle_x + circle_r + circle_r / 300 * 2 - circle_r / 30 * 10 ,circle_y - circle_r - circle_r / 300 * 2 + circle_r / 30 * 19 };
        ege_setpattern_ellipsegradient(p6, EGERGB(195, 195, 195), circle_x - circle_r - circle_r / 300 * 13, circle_y - circle_r - circle_r / 300 * 13, 2 * (circle_r + circle_r / 300 * 13), 2 * (circle_r + circle_r / 300 * 13), EGEACOLOR(0xFF, 0x373533));
        ege_fillrect(circle_x - circle_r - circle_r / 300 * 13, circle_y - circle_r - circle_r / 300 * 13, 2 * (circle_r + circle_r / 300 * 13), 2 * (circle_r + circle_r / 300 * 13));
        setlinewidth(8);//线条粗细
        setcolor(EGEACOLOR(0xFF, 0x1B1916));
        ege_circle(circle_x, circle_y, circle_r + circle_r / 25);
    }//第二圈


    setlinewidth(25);  // 设置线宽模拟圆环厚度
    setcolor(EGERGB(20, 20, 20));
    // ege_circle(CENTER_X, CENTER_Y, DIAL_RADIUS + 20);

    setlinewidth(15);  // 设置线宽模拟圆环厚度
    setcolor(EGERGB(55, 55, 55));
    //ege_circle(CENTER_X, CENTER_Y, DIAL_RADIUS + 15);


     // 绘制内部填充圆
    setfillcolor(EGERGB(65, 65, 65));
    ege_fillcircle(CENTER_X, CENTER_Y, DIAL_RADIUS - 5);
}

// 绘制左边刻度
void drawScaleFFI1(double centerX, double centerY, double dialRadius) {
    double scale = dialRadius / DIAL_RADIUS_BASE;
    setcolor(EGERGB(210, 210, 210));// 刻度颜色白
    ege_enable_aa(TRUE);  // 启用抗锯齿
    setlinewidth(2.5 * scale);// 大刻度粗5

    for (double i = 0; i < 360; i += 8.4) {
        if (i < 160 && i > 20) {
            double angle = i * M_PI / 180 - M_PI / 2;
            double r1 = (DIAL_RADIUS_BASE - 86) * scale;
            double r2;
            if ((i > 36 && i < 45) || (i > 84 && i < 94) || (i > 121 && i < 131)) {
                setlinewidth(3.5 * scale);
                r2 = (DIAL_RADIUS_BASE - 58) * scale;
            }
            else {
                setlinewidth(2.5 * scale);
                r2 = (DIAL_RADIUS_BASE - 66) * scale;
            }
            double x1 = centerX - 120 * scale + r1 * cos(angle);
            double y1 = centerY + r1 * sin(angle);
            double x2 = centerX - 120 * scale + r2 * cos(angle);
            double y2 = centerY + r2 * sin(angle);
            ege_line(x1, y1, x2, y2);
        }
    }

    setlinewidth(7 * scale);// 大刻度粗5
    setcolor(EGERGB(130, 47, 44));// 红色指针
    ege_line(centerX - 120 * scale, centerY, centerX - 80 * scale, centerY - 100 * scale);
}

// 绘制右边刻度
void drawScaleFFI2(double centerX, double centerY, double dialRadius) {
    double scale = dialRadius / DIAL_RADIUS_BASE;
    setcolor(EGERGB(210, 210, 210));// 刻度颜色白
    ege_enable_aa(TRUE);  // 启用抗锯齿
    setlinewidth(18 * scale);// 大刻度粗5
    setcolor(EGERGB(140, 179, 103));// 绿色弧线
    ege_arc(centerX + 20 * scale, centerY - 100 * scale, 200 * scale, 200 * scale, 113.714, 25.7 * 5 - 67);
    setcolor(EGERGB(210, 210, 210));// 刻度颜色白
    setlinewidth(2.5 * scale);// 大刻度粗5

    for (double i = 0; i < 360; i += 9) {
        if (i < 160 && i > 10) {
            double angle = i * M_PI / 180 + M_PI / 2 + M_PI / 180 * 5;
            double r1 = (DIAL_RADIUS_BASE - 97) * scale;
            double r2 = (DIAL_RADIUS_BASE - 70) * scale;
            double r3 = (DIAL_RADIUS_BASE - 89) * scale;
            double x1, y1, x2, y2;
            if ((i < 35 && i > 10) || (i < 125 && i > 116) || (i > 70 && i < 75)) {
                x1 = centerX + 120 * scale + r1 * cos(angle);
                y1 = centerY + r1 * sin(angle);
                x2 = centerX + 120 * scale + r2 * cos(angle);
                y2 = centerY + r2 * sin(angle);
            }
            else {
                x1 = centerX + 120 * scale + r3 * cos(angle);
                y1 = centerY + r3 * sin(angle);
                x2 = centerX + 120 * scale + r2 * cos(angle);
                y2 = centerY + r2 * sin(angle);
            }
            ege_line(x1, y1, x2, y2);
        }
    }
}

// 数字和文字
void drawnumbersFFI(double centerX, double centerY, double dialRadius) {
    double scale = dialRadius / DIAL_RADIUS_BASE;
    setcolor(EGERGB(210, 210, 210));// 刻度颜色白
    ege_enable_aa(TRUE);  // 启用抗锯齿
    setfont(32 * scale, 16 * scale, "MS UI Gothic");
    setbkmode(TRANSPARENT);// 去除文字背景色

    outtextxy(centerX + (511 - CENTER_X_BASE) * scale, centerY + (230 - CENTER_Y_BASE) * scale, "F");
    outtextxy(centerX + (511 - CENTER_X_BASE) * scale, centerY + (267 - CENTER_Y_BASE) * scale, "U");
    outtextxy(centerX + (511 - CENTER_X_BASE) * scale, centerY + (300 - CENTER_Y_BASE) * scale, "E");
    outtextxy(centerX + (511 - CENTER_X_BASE) * scale, centerY + (331 - CENTER_Y_BASE) * scale, "L");
    outtextxy(centerX + (537 - CENTER_X_BASE) * scale, centerY + (230 - CENTER_Y_BASE) * scale, "F");
    outtextxy(centerX + (537 - CENTER_X_BASE) * scale, centerY + (267 - CENTER_Y_BASE) * scale, "L");
    outtextxy(centerX + (537 - CENTER_X_BASE) * scale, centerY + (300 - CENTER_Y_BASE) * scale, "O");
    outtextxy(centerX + (537 - CENTER_X_BASE) * scale, centerY + (331 - CENTER_Y_BASE) * scale, "W");

    setfont(37 * scale, 26 * scale, "黑体");
    outtextxy(centerX + (317 - CENTER_X_BASE) * scale, centerY + (245 - CENTER_Y_BASE) * scale, "E");
    outtextxy(centerX + (317 - CENTER_X_BASE) * scale, centerY + (280 - CENTER_Y_BASE) * scale, "G");
    outtextxy(centerX + (317 - CENTER_X_BASE) * scale, centerY + (315 - CENTER_Y_BASE) * scale, "T");

    setfont(27 * scale, 13 * scale, "MS UI Gothic");
    outtextxy(centerX + (331 - CENTER_X_BASE) * scale, centerY + (406 - CENTER_Y_BASE) * scale, "25°");
    outtextxy(centerX + (373 - CENTER_X_BASE) * scale, centerY + (406 - CENTER_Y_BASE) * scale, "F");
    outtextxy(centerX + (340 - CENTER_X_BASE) * scale, centerY + (427 - CENTER_Y_BASE) * scale, "DIV");
    outtextxy(centerX + (442 - CENTER_X_BASE) * scale, centerY + (405 - CENTER_Y_BASE) * scale, "GAL");
    setlinewidth(1 * scale);
    ege_line(centerX + (440 - CENTER_X_BASE) * scale, centerY + (430 - CENTER_Y_BASE) * scale, centerX + (496 - CENTER_X_BASE) * scale, centerY + (430 - CENTER_Y_BASE) * scale);
    outtextxy(centerX + (450 - CENTER_X_BASE) * scale, centerY + (429 - CENTER_Y_BASE) * scale, "HR");

    outtextxy(centerX + (486 - CENTER_X_BASE) * scale, centerY + (367 - CENTER_Y_BASE) * scale, "0");
    outtextxy(centerX + (475 - CENTER_X_BASE) * scale, centerY + (346 - CENTER_Y_BASE) * scale, "5");
    outtextxy(centerX + (444 - CENTER_X_BASE) * scale, centerY + (303 - CENTER_Y_BASE) * scale, "10");
    outtextxy(centerX + (454 - CENTER_X_BASE) * scale, centerY + (241 - CENTER_Y_BASE) * scale, "15");
    outtextxy(centerX + (456 - CENTER_X_BASE) * scale, centerY + (161 - CENTER_Y_BASE) * scale, "19");
}

// 绘制按钮
void anniuFFI(double centerX, double centerY, double dialRadius) {
    double scale = dialRadius / DIAL_RADIUS_BASE;
    ege_enable_aa(TRUE);  // 启用抗锯齿
    setfillcolor(EGERGB(110, 110, 110));
    // 按钮投影
    double offsetX = (257 - CENTER_X_BASE) * scale;
    double offsetY = (308 - CENTER_Y_BASE) * scale;
    double radius = 20 * scale;
    for (double i = 0; i < 10 * scale; i += 0.5 * scale) {
        ege_fillcircle(centerX + offsetX + i, centerY + offsetY - i, radius);
    }
    // 按钮
    setfillcolor(EGERGB(130, 130, 130));
    ege_fillcircle(centerX + offsetX, centerY + offsetY, radius);
    setlinewidth(3 * scale);
    setcolor(EGERGB(158, 158, 158));
    ege_circle(centerX + offsetX, centerY + offsetY, radius);
}

// 两边黑黑的半圆
void buttonFFI(double centerX, double centerY, double dialRadius) {
    double scale = dialRadius / DIAL_RADIUS_BASE;
    setcolor(EGERGB(40, 40, 40));
    ege_enable_aa(TRUE);  // 启用抗锯齿
    setfillcolor(EGERGB(40, 40, 40));
    double floodX1 = (278 - CENTER_X_BASE) * scale + centerX;
    double floodY1 = (193 - CENTER_Y_BASE) * scale + centerY;
    double floodX2 = (569 - CENTER_X_BASE) * scale + centerX;
    double floodY2 = (277 - CENTER_Y_BASE) * scale + centerY;
    floodfill(floodX1, floodY1, EGERGB(40, 40, 40));
    floodfill(floodX2, floodY2, EGERGB(40, 40, 40));
}
// 左边指针（参数化版本）
void leftheadFFI(double current_heading, double centerX, double centerY, double dialRadius) {
    ege_enable_aa(TRUE);
    double CENTER_X = centerX;
    double CENTER_Y = centerY;
    double  DIAL_RADIUS = dialRadius;
    const double SCALE_MAIN_OFFSET = DIAL_RADIUS * 0.666667;  // 120/180
    const double POINTER_LENGTH = DIAL_RADIUS * 0.555556;      // 100/180
    const double POINTER_WIDTH = DIAL_RADIUS * 0.055556;       // 10/180
    const double ROOT_OFFSET = DIAL_RADIUS * 0.055556;         // 10/180
    // 参数计算
    const double baseX = CENTER_X - SCALE_MAIN_OFFSET;
    const double baseY = CENTER_Y;

    // 角度计算
    const double angle = current_heading / 10.0;
    const double radian = angle * M_PI / 180.0;

    // 方向向量
    const double dirX = cos(radian);
    const double dirY = sin(radian);
    const double perpX = -dirY;
    const double perpY = dirX;

    // 顶点坐标计算
    ege_point points[4] = {
        { // 尖端
            round(baseX + POINTER_LENGTH * dirX),
            round(baseY + POINTER_LENGTH * dirY)
        },
        { // 根部左侧
            round(baseX - POINTER_WIDTH * perpX),
            round(baseY - POINTER_WIDTH * perpY)
        },
        { // 根部中心
            round(baseX - ROOT_OFFSET * dirX),
            round(baseY - ROOT_OFFSET * dirY)
        },
        { // 根部右侧
            round(baseX + POINTER_WIDTH * perpX),
            round(baseY + POINTER_WIDTH * perpY)
        }
    };

    setfillcolor(EGERGB(210, 210, 210));
    ege_fillpoly(4, points);
}

// 右边指针（参数化版本）
void rightheadFFI(double current_heading, double centerX, double centerY, double dialRadius,double engine) {
    ege_enable_aa(TRUE);
    // 比例常数（精确到小数点后6位）
    double CENTER_X = centerX;
    double CENTER_Y = centerY;
    double  DIAL_RADIUS = dialRadius;
    const double SCALE_MAIN_OFFSET = DIAL_RADIUS * 0.666667;  // 120/180
    const double POINTER_LENGTH = DIAL_RADIUS * 0.555556;      // 100/180
    const double POINTER_WIDTH = DIAL_RADIUS * 0.055556;       // 10/180
    const double ROOT_OFFSET = DIAL_RADIUS * 0.055556;         // 10/180

    // 参数计算
    const double baseX = CENTER_X + SCALE_MAIN_OFFSET;
    const double baseY = CENTER_Y;

    // 角度计算（增加180度偏移）
    
      engine = (engine * 1311.5);//单位换算至加仑与表对应
      
          if (engine < 0) {
              engine = 0;
          }
          if (engine > 19) {
              engine = 19;
          }//加锁
      double radian;
      radian = (engine - 11.5) * 8.5 * M_PI / 180 + M_PI;

    //const double angle = (engine*1311.5)*8.5-70 - 180.0;
    //const double radian = angle * M_PI / 180.0;

    // 方向向量
    const double dirX = cos(radian);
    const double dirY = sin(radian);
    const double perpX = -dirY;
    const double perpY = dirX;

    // 顶点坐标计算
    ege_point points[4] = {
        { // 尖端
            round(baseX + POINTER_LENGTH * dirX),
            round(baseY + POINTER_LENGTH * dirY)
        },
        { // 根部左侧
            round(baseX - POINTER_WIDTH * perpX),
            round(baseY - POINTER_WIDTH * perpY)
        },
        { // 根部中心
            round(baseX - ROOT_OFFSET * dirX),
            round(baseY - ROOT_OFFSET * dirY)
        },
        { // 根部右侧
            round(baseX + POINTER_WIDTH * perpX),
            round(baseY + POINTER_WIDTH * perpY)
        }
    };

    setfillcolor(EGERGB(210, 210, 210));
    ege_fillpoly(4, points);
}

