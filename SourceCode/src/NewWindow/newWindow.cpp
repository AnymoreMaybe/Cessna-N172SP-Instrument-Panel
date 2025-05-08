#include "newWindow.h"


void newWindow(double x, double y, int current_offset_x, int current_offset_y, float offsetX, float offsetY, float total_scale) {

    STARTUPINFO si = { sizeof(si) };    //不需更改
    PROCESS_INFORMATION pi;             //不需更改

    // 计算各仪表的坐标和尺寸
    //lambda 函数
    auto calcInstrumentParams = [&](float base_x, float base_y, float base_size) -> std::tuple<int, int, int> {
        // 计算最终坐标
        const int final_x = current_offset_x + static_cast<int>(base_x * total_scale) - offsetX;
        const int final_y = current_offset_y + static_cast<int>(base_y * total_scale) - offsetY;
        // 计算最终尺寸
        const int final_size = static_cast<int>(base_size * total_scale);
        return { final_x, final_y, final_size };
        };

    auto [at_x, at_y, at_size] = calcInstrumentParams(1343.0f, 328.0f, 231.0f);
    if (x > at_x - at_size
        && x < at_x + at_size
        && y > at_y - at_size
        && y < at_y + at_size) {

        TCHAR szCommandLine[] = TEXT("\"..\\Bin\\x64\\Release\\AT.exe\"");
        // 创建进程
        BOOL success = CreateProcess(
            NULL,           // 应用程序名（从命令行解析）
            szCommandLine,  // 命令行参数
            NULL,           // 进程安全属性
            NULL,           // 线程安全属性
            FALSE,          // 不继承句柄
            0,              // 无特殊标志
            NULL,           // 使用父进程环境变量
            NULL,           // 使用父进程工作目录
            &si,            // 启动信息
            &pi             // 进程信息
        );

        // 关闭句柄（必须）
        // 关闭新进程的句柄，释放系统资源（整个进程）
        CloseHandle(pi.hProcess);
        // 关闭新进程主线程的句柄，释放系统资源（进程里的线程）
        CloseHandle(pi.hThread);
        //Sleep(50);
    }//姿态仪

    auto [hi_x, hi_y, hi_size] = calcInstrumentParams(1343.0f, 786.0f, 173.0f);
    if (x > hi_x - hi_size
        && x < hi_x + hi_size
        && y > hi_y - hi_size
        && y < hi_y + hi_size) {

        TCHAR szCommandLine[] = TEXT("\"..\\Bin\\x64\\Release\\HI.exe\"");
        // 创建进程
        BOOL success = CreateProcess(
            NULL,           // 应用程序名（从命令行解析）
            szCommandLine,  // 命令行参数
            NULL,           // 进程安全属性
            NULL,           // 线程安全属性
            FALSE,          // 不继承句柄
            0,              // 无特殊标志
            NULL,           // 使用父进程环境变量
            NULL,           // 使用父进程工作目录
            &si,            // 启动信息
            &pi             // 进程信息
        );

        // 关闭句柄（必须）
        // 关闭新进程的句柄，释放系统资源（整个进程）
        CloseHandle(pi.hProcess);
        // 关闭新进程主线程的句柄，释放系统资源（进程里的线程）
        CloseHandle(pi.hThread);
        //Sleep(50);
    } // 航向仪
    auto [tc_x, tc_y, tc_size] = calcInstrumentParams(915.0f, 786.0f, 171.0f);
    if (x > tc_x - tc_size
        && x < tc_x + tc_size
        && y > tc_y - tc_size
        && y < tc_y + tc_size) {

        TCHAR szCommandLine[] = TEXT("\"..\\Bin\\x64\\Release\\TC.exe\"");
        // 创建进程
        BOOL success = CreateProcess(
            NULL,           // 应用程序名（从命令行解析）
            szCommandLine,  // 命令行参数
            NULL,           // 进程安全属性
            NULL,           // 线程安全属性
            FALSE,          // 不继承句柄
            0,              // 无特殊标志
            NULL,           // 使用父进程环境变量
            NULL,           // 使用父进程工作目录
            &si,            // 启动信息
            &pi             // 进程信息
        );

        // 关闭句柄（必须）
        // 关闭新进程的句柄，释放系统资源（整个进程）
        CloseHandle(pi.hProcess);
        // 关闭新进程主线程的句柄，释放系统资源（进程里的线程）
        CloseHandle(pi.hThread);
        //Sleep(50);
    }//转弯协调仪


}