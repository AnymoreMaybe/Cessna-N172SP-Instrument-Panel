#include "Thread.h"//需要修改附加包含目录的内容
#include "xplaneConnect.h" //插件的头文件

//定义数据共享结构体
DashboardData sharedData;

// 数据传输变量（保持不变）
int sizepc = 1, sizeheight = 1, sizeas = 1, sizevs = 1, sizetr = 1, sizehg = 1, sizetr2 = 1, sizedf1 = 1, sizedf2 = 1, sizedr1 = 1, sizedr2 = 1, sizefu1=1, sizefu2=1,sizeeng=1;

 // 数据获取线程函数
void xplaneDataThread() {
    const char* IP = MYIP;      // X-Plane运行计算机的IP地址
    XPCSocket sock = openUDP(IP);

    // 数据传输变量
    int dataSize = 1;  // 所有数据项使用统一的大小

    // 重试连接的次数限制
    int maxRetries = 3;
    int currentRetry = 0;

    // 数据有效性检查用的临时变量
    float tempData[20] = { 0 };  // 假设我们最多有20个数据项

    for (; is_run();) {
        bool dataReadSuccess = true;

        try {
            // 尝试读取所有数据项到临时数组
            if (getDREF(sock, "sim/flightmodel/position/theta", &tempData[0], &dataSize) != 0 &&
                getDREF(sock, "sim/flightmodel/position/phi", &tempData[1], &dataSize) != 0 &&
                getDREF(sock, "sim/cockpit2/gauges/indicators/altitude_ft_pilot", &tempData[2], &dataSize) != 0 &&
                getDREF(sock, "sim/flightmodel/position/indicated_airspeed", &tempData[3], &dataSize) != 0 &&
                getDREF(sock, "sim/flightmodel/position/vh_ind_fpm", &tempData[4], &dataSize) != 0 &&
                getDREF(sock, "sim/cockpit2/gauges/indicators/turn_rate_heading_deg_pilot", &tempData[5], &dataSize) != 0 &&
                getDREF(sock, "sim/cockpit2/gauges/indicators/slip_deg", &tempData[6], &dataSize) != 0 &&
                getDREF(sock, "sim/cockpit2/gauges/indicators/heading_electric_deg_mag_pilot", &tempData[7], &dataSize) != 0 &&
                getDREF(sock, "sim/cockpit/radios/nav1_hdef_dot", &tempData[8], &dataSize) != 0 &&
                getDREF(sock, "sim/cockpit/radios/nav2_hdef_dot", &tempData[9], &dataSize) != 0 &&
                getDREF(sock, "sim/cockpit/radios/nav1_fromto", &tempData[10], &dataSize) != 0 &&
                getDREF(sock, "sim/cockpit/radios/nav2_fromto", &tempData[11], &dataSize) != 0 &&
                getDREF(sock, "sim/flightmodel/engine/ENGN_oil_temp_c", &tempData[12], &dataSize) != 0 &&
                getDREF(sock, "sim/flightmodel/engine/ENGN_oil_press_psi", &tempData[13], &dataSize) != 0 &&
                getDREF(sock, "sim/flightmodel/engine/ENGN_bat_amp", &tempData[14], &dataSize) != 0 &&
                getDREF(sock, "sim/cockpit/misc/vacuum", &tempData[15], &dataSize) != 0 &&
                getDREF(sock, "sim/flightmodel/weight/m_fuel1", &tempData[16], &dataSize) != 0 &&
                getDREF(sock, "sim/flightmodel/weight/m_fuel2", &tempData[17], &dataSize) != 0 &&
                getDREF(sock, "sim/flightmodel/engine/ENGN_FF_", &tempData[18], &dataSize) != 0) {

                // 验证所有数据是否在合理范围内
                bool allDataValid = true;
                for (int i = 0; i < 19; i++) {
                    if (!isValidFloatThread(tempData[i])) {
                        allDataValid = false;
                        break;
                    }
                }

                if (allDataValid) {
                    // 数据有效，更新共享数据结构
                    std::lock_guard<std::mutex> lock(sharedData.mtx);

                    sharedData.pitch = -tempData[0];  // 注意正负号调整
                    sharedData.roll = (-tempData[1]) * static_cast<float>(M_PI) / 180.0f;
                    sharedData.heightAM = tempData[2];
                    sharedData.airspeed = tempData[3];
                    sharedData.verticalSpeed = tempData[4];
                    sharedData.turn_rate = tempData[5];
                    sharedData.turn_rate2 = tempData[6];
                    sharedData.heading = tempData[7];
                    sharedData.vor1hdef = tempData[8];
                    sharedData.vor2hdef = tempData[9];
                    sharedData.vor1dr = tempData[10];
                    sharedData.vor2dr = tempData[11];
                    sharedData.Oilc = tempData[12];
                    sharedData.Oilp = tempData[13];
                    sharedData.I = tempData[14];
                    sharedData.pressure = tempData[15];
                    sharedData.left = tempData[16];
                    sharedData.right = tempData[17];
                    sharedData.engine = tempData[18];

                    sharedData.dataValid = true;
                    currentRetry = 0;  // 重置重试计数
                }
                else {
                    dataReadSuccess = false;
                }
            }
            else {
                dataReadSuccess = false;
            }

            if (!dataReadSuccess) {
                currentRetry++;
                if (currentRetry > maxRetries) {
                    // 尝试重新连接
                    closeUDP(sock);
                    std::this_thread::sleep_for(std::chrono::milliseconds(500));
                    sock = openUDP(IP);

                    currentRetry = 0;
                }

                // 如果数据读取失败，标记数据为无效
                std::lock_guard<std::mutex> lock(sharedData.mtx);
                sharedData.dataValid = false;
            }
        }
        catch (const std::exception& e) {
            std::cerr << "数据获取异常: " << e.what() << std::endl;

            // 发生异常时标记数据为无效
            std::lock_guard<std::mutex> lock(sharedData.mtx);
            sharedData.dataValid = false;
        }

        // 自适应休眠时间：如果数据读取成功，使用较短的间隔；否则使用较长的间隔
        std::this_thread::sleep_for(std::chrono::milliseconds(dataReadSuccess ? 20 : 100));
    }

    // 确保在退出前关闭套接字
    closeUDP(sock);
}

bool isValidFloatThread(float value) {
    return !std::isnan(value) && !std::isinf(value);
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