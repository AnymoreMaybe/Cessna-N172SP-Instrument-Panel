#include "Thread.h"//需要修改附加包含目录的内容
#include "xplaneConnect.h" //插件的头文件

//定义数据共享结构体
DashboardData sharedData;

// 数据传输变量（保持不变）
int sizepc = 1, sizeheight = 1, sizeas = 1, sizevs = 1, sizetr = 1, sizehg = 1, sizetr2 = 1, sizedf1 = 1, sizedf2 = 1, sizedr1 = 1, sizedr2 = 1, sizefu1=1, sizefu2=1,sizeeng=1,sizevdf=1;

// 数据获取线程函数
void xplaneDataThread() {
    //获取IP 
    const char* IP = MYIP;      //IP Address of computer running X-Plane
    XPCSocket sock = openUDP(IP);

    for (; is_run();) {
        {
            //使用 sharedData.mtx
            std::lock_guard<std::mutex> lock(sharedData.mtx);
            // 获取数据
            getDREF(sock, "sim/flightmodel/position/theta", &sharedData.pitch, &sizepc);
            getDREF(sock, "sim/flightmodel/position/phi", &sharedData.roll, &sizepc);
            getDREF(sock, "sim/cockpit2/gauges/indicators/altitude_ft_pilot", &sharedData.heightAM, &sizeheight);
            getDREF(sock, "sim/flightmodel/position/indicated_airspeed", &sharedData.airspeed, &sizeas);
            getDREF(sock, "sim/flightmodel/velocity/vh_ind", &sharedData.verticalSpeed, &sizevs);
            getDREF(sock, "sim/cockpit2/gauges/indicators/turn_rate_heading_deg_pilot", &sharedData.turn_rate, &sizetr);
            getDREF(sock, "sim/cockpit2/gauges/indicators/slip_deg", &sharedData.turn_rate2, &sizetr2);
            getDREF(sock, "sim/cockpit2/gauges/indicators/heading_electric_deg_mag_pilot", &sharedData.heading, &sizehg);
            getDREF(sock, "sim/cockpit/radios/nav1_hdef_dot", &sharedData.vor1hdef, &sizedf1);
            getDREF(sock, "sim/cockpit/radios/nav2_hdef_dot", &sharedData.vor2hdef, &sizedf2);
            getDREF(sock, "sim/cockpit/radios/nav1_fromto", &sharedData.vor1dr, &sizedr1);
            getDREF(sock, "sim/cockpit/radios/nav2_fromto", &sharedData.vor2dr, &sizedr2);
            getDREF(sock, "sim/cockpit/radios/nav2_fromto", &sharedData.vor1vdf, &sizevdf);
            getDREF(sock, "sim/flightmodel/engine/ENGN_oil_temp_c", &sharedData.Oilc, &sizedf1);//油温
            getDREF(sock, "sim/flightmodel/engine/ENGN_oil_press_psi", &sharedData.Oilp, &sizedf2);//油压
            getDREF(sock, "sim/flightmodel/engine/ENGN_bat_amp", &sharedData.I, &sizedr1);//电流
            getDREF(sock, "sim/cockpit/misc/vacuum", &sharedData.pressure, &sizedr2);//压力
            getDREF(sock, "sim/flightmodel/weight/m_fuel1", &sharedData.left, &sizefu1);//左侧燃油
            getDREF(sock, "sim/flightmodel/weight/m_fuel2", &sharedData.right, &sizefu2);//右侧燃油
            getDREF(sock, "sim/flightmodel/engine/ENGN_FF_", &sharedData.engine, &sizeeng);//右侧燃油
            sharedData.pitch = -sharedData.pitch;
            sharedData.roll = (-sharedData.roll) * static_cast<float>(M_PI) / 180.0f;
            // 离开作用域时，std::lock_guard 会自动解锁
        }
        // 适当的延时，避免过于频繁地获取数据
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}
