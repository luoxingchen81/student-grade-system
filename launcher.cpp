/*
 * 学生成绩管理系统 —— 启动器 (Launcher)
 * 作用：编译运行后自动用系统默认浏览器打开在线成绩管理系统。
 * 界面与功能全部在网页端，本程序只负责启动浏览器。
 * 跨平台：Windows / macOS / Linux。
 */
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define APP_URL "https://student-grade-system-75520.app.workbuddy.host/?sharecode=NS2F2US76R"

int main(void)
{
#ifndef _WIN32
    char cmd[512];
#endif
#ifdef _WIN32
    SetConsoleOutputCP(936);
#endif
    printf("========================================\n");
    printf("    学生成绩管理系统  -  启动入口\n");
    printf("========================================\n\n");
    printf("正在启动，即将打开在线系统...\n");
    printf("地址: %s\n\n", APP_URL);
#ifdef _WIN32
    {
        long long ok = (long long)(size_t)ShellExecuteA(NULL, "open", APP_URL, NULL, NULL, SW_SHOWNORMAL);
        if (ok <= 32) {
            printf("[提示] 自动打开失败(代码 %lld)。\n", ok);
            printf("请手动复制上面的地址到浏览器访问。\n");
        } else {
            printf("[成功] 已在默认浏览器中打开系统。\n");
        }
    }
#elif defined(__APPLE__)
    snprintf(cmd, sizeof(cmd), "open \"%s\"", APP_URL);
    printf(system(cmd) == 0 ? "[成功] 已打开。\n" : "[提示] 请手动复制地址访问。\n");
#else
    snprintf(cmd, sizeof(cmd), "xdg-open \"%s\"", APP_URL);
    printf(system(cmd) == 0 ? "[成功] 已打开。\n" : "[提示] 请手动复制地址访问。\n");
#endif
    printf("\n按回车键退出本窗口...\n");
    (void)getchar();
    return 0;
}
