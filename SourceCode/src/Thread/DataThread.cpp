
// 全局共享数据实例的定义
//AttitudeIndicatorData sharedAttitudeIndicatorData;
//AltimeterData sharedAltimeterData;
//AirspeedIndicatorData sharedAirspeedIndicatorData;
//VerticalSpeedIndicatorData sharedVerticalSpeedIndicatorData;
//TurnCoordinatorData sharedTurnCoordinatorData;
//HeadingIndicatorData sharedHeadingIndicatorData;
//Vor1Data sharedVor1Data;
//Vor2Data sharedVor2Data;
//MouseData sharedMouseData;
//EngineData sharedEngineData;
//ElectricalData sharedElectricalData;
// 数据获取线程函数
#include "Thread.h"//需要修改附加包含目录的内容
#include "xplaneConnect.h" //插件的头文件

//定义数据共享结构体
DashboardData sharedData;

// 数据传输变量（保持不变）
int sizepc = 1, sizeheight = 1, sizeas = 1, sizevs = 1, sizetr = 1, sizehg = 1, sizetr2 = 1, sizedf1 = 1, sizedf2 = 1, sizedr1 = 1, sizedr2 = 1, sizefu1 = 1, sizefu2 = 1, sizeeng = 1;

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

// 将未完成的版本注释
//
//// 姿态仪数据更新
//void updateAttitudeIndicator() {
//    std::lock_guard<std::mutex> lock(sharedAttitudeIndicatorData.mtx);
//    getDREF(sock, "sim/flightmodel/position/theta", &sharedAttitudeIndicatorData.pitch, &sizepc);
//    getDREF(sock, "sim/flightmodel/position/phi", &sharedAttitudeIndicatorData.roll, &sizepc);
//    // 数据处理（角度转换）
//    sharedAttitudeIndicatorData.pitch = -sharedAttitudeIndicatorData.pitch;
//    sharedAttitudeIndicatorData.roll = (-sharedAttitudeIndicatorData.roll) * static_cast<float>(M_PI) / 180.0f;
//}
//
//// 高度表数据更新
//void updateAltimeter() {
//    std::lock_guard<std::mutex> lock(sharedAltimeterData.mtx);
//    getDREF(sock, "sim/cockpit2/gauges/indicators/altitude_ft_pilot", &sharedAltimeterData.heightAM, &sizeheight);
//}
//
//// 空速表数据更新
//void updateAirspeed() {
//    std::lock_guard<std::mutex> lock(sharedAirspeedIndicatorData.mtx);
//    getDREF(sock, "sim/flightmodel/position/indicated_airspeed", &sharedAirspeedIndicatorData.airspeed, &sizeas);
//}
//
//// 垂直速度表数据更新
//void updateVerticalSpeed() {
//    std::lock_guard<std::mutex> lock(sharedVerticalSpeedIndicatorData.mtx);
//    getDREF(sock, "sim/flightmodel/velocity/vh_ind", &sharedVerticalSpeedIndicatorData.verticalSpeed, &sizevs);
//}
//
//// 转弯协调仪数据更新
//void updateTurnCoordinator() {
//    std::lock_guard<std::mutex> lock(sharedTurnCoordinatorData.mtx);
//    getDREF(sock, "sim/cockpit2/gauges/indicators/turn_rate_heading_deg_pilot", &sharedTurnCoordinatorData.turn_rate, &sizetr);
//    getDREF(sock, "sim/cockpit2/gauges/indicators/slip_deg", &sharedTurnCoordinatorData.turn_rate2, &sizetr2);
//}
//
//// 航向仪数据更新
//void updateHeadingIndicator() {
//    std::lock_guard<std::mutex> lock(sharedHeadingIndicatorData.mtx);
//    getDREF(sock, "sim/flightmodel/position/true_psi", &sharedHeadingIndicatorData.heading, &sizehg);
//}
//
//// VOR1导航仪数据更新
//void updateVOR1() {
//    std::lock_guard<std::mutex> lock(sharedVor1Data.mtx);
//    getDREF(sock, "sim/cockpit/radios/nav1_hdef_dot", &sharedVor1Data.vor1hdef, &sizedf1);
//    getDREF(sock, "sim/cockpit/radios/nav1_fromto", &sharedVor1Data.vor1dr, &sizedr1);
//}
//
//// VOR2导航仪数据更新
//void updateVOR2() {
//    std::lock_guard<std::mutex> lock(sharedVor2Data.mtx);
//    getDREF(sock, "sim/cockpit/radios/nav2_hdef_dot", &sharedVor2Data.vor2hdef, &sizedf2);
//    getDREF(sock, "sim/cockpit/radios/nav2_fromto", &sharedVor2Data.vor2dr, &sizedr2);
//}
//
//// 鼠标数据更新
//void updateMouseData() {
//    std::lock_guard<std::mutex> lock(sharedMouseData.mtx);
//    sharedMouseData.msg = getmouse();
//}
//
//// 发动机数据更新（油温油压）
//void updateEngineData() {
//    std::lock_guard<std::mutex> lock(sharedEngineData.mtx);
//    getDREF(sock, "sim/flightmodel/engine/ENGN_OIL_TEMP_deg_C", &sharedEngineData.Oilc, &sizedf1);
//    getDREF(sock, "sim/flightmodel/engine/ENGN_OIL_PRESS_psi", &sharedEngineData.Oilp, &sizedf2);
//}
//
//// 电气系统数据更新
//void updateElectricalData() {
//    std::lock_guard<std::mutex> lock(sharedElectricalData.mtx);
//    getDREF(sock, "sim/cockpit2/electrical/bus_current_amps", &sharedElectricalData.I, &sizedr1);
//    getDREF(sock, "sim/cockpit2/electrical/bus_voltage", &sharedElectricalData.pressure, &sizedr2);
//}
//
//void xplaneDataThread() {
//    // 初始化socket
//    const char* IP = MYIP;
//    XPCSocket sock = openUDP(IP);
//
//    while (true) {
//        std::vector<std::thread> threads;
//
//        // 并行启动所有更新任务
//        threads.emplace_back(updateAttitudeIndicator);
//        threads.emplace_back(updateAltimeter);
//        threads.emplace_back(updateAirspeed);
//        threads.emplace_back(updateVerticalSpeed);
//        threads.emplace_back(updateTurnCoordinator);
//        threads.emplace_back(updateHeadingIndicator);
//        threads.emplace_back(updateVOR1);
//        threads.emplace_back(updateVOR2);
//        threads.emplace_back(updateMouseData);
//        threads.emplace_back(updateEngineData);
//        threads.emplace_back(updateElectricalData);
//
//        // 等待所有线程完成
//        for (auto& t : threads) t.join();
//
//        // 控制更新频率
//        std::this_thread::sleep_for(std::chrono::milliseconds(50));
//    }
//}