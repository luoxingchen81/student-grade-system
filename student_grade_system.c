/*
 * ============================================================
 *  学生成绩管理系统  Student Grade System
 *  语言：C（C99）    适合：C 语言课程设计 / 期末作业
 *  功能：添加、删除、修改、查询、排序、统计、文件存取、清空
 *  说明：文件请保存为 ANSI/GBK 编码；Windows 下已自动切换控制台编码
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_STUDENTS 100
#define COURSE_COUNT 3
#define DATA_FILE "students.txt"

/* ===================== SECTION: DATA ===================== */

/* 学生信息结构体 */
typedef struct {
    char id[20];                    /* 学号 */
    char name[30];                  /* 姓名 */
    float score[COURSE_COUNT];      /* 语文、数学、英语 */
    float total;                    /* 总分 */
    float average;                  /* 平均分 */
} Student;

/* 全局数据：用数组存储，g_count 记录当前人数 */
static Student g_students[MAX_STUDENTS];
static int g_count = 0;

static const char *COURSE_NAME[COURSE_COUNT] = {"语文", "数学", "英语"};

/* 重新计算总分和平均分 */
static void recalculate(Student *s)
{
    int i;
    s->total = 0.0f;
    for (i = 0; i < COURSE_COUNT; i++) {
        s->total += s->score[i];
    }
    s->average = s->total / COURSE_COUNT;
}

/* 按学号查找，找到返回下标，未找到返回 -1 */
static int find_by_id(const char *id)
{
    int i;
    for (i = 0; i < g_count; i++) {
        if (strcmp(g_students[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

/* ===================== SECTION: IO ===================== */

/* 清空输入缓冲区中残留的字符，防止 scanf 连读 */
static void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

/* 读取一行字符串，允许空格，自动去掉结尾换行符 */
static void read_line(const char *prompt, char *buf, size_t size)
{
    size_t len;
    printf("%s", prompt);
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        clear_input_buffer();
    }
}

/* 读取整数，输入非法返回 0 */
static int read_int(const char *prompt, int *out)
{
    printf("%s", prompt);
    if (scanf("%d", out) != 1) {
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();
    return 1;
}

/* 读取浮点数，输入非法返回 0 */
static int read_float(const char *prompt, float *out)
{
    printf("%s", prompt);
    if (scanf("%f", out) != 1) {
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();
    return 1;
}

static void pause_screen(void)
{
    printf("\n[提示] 按回车键返回主菜单...");
    (void)getchar();
}

static void print_menu(void)
{
    printf("\n========================================\n");
    printf("        学生成绩管理系统  v1.0\n");
    printf("========================================\n");
    printf("  1. 添加学生        2. 删除学生\n");
    printf("  3. 修改记录        4. 查询学生\n");
    printf("  5. 成绩排序        6. 统计分析\n");
    printf("  7. 显示所有        8. 保存数据\n");
    printf("  9. 读取数据       10. 清空数据\n");
    printf("  0. 退出系统\n");
    printf("----------------------------------------\n");
    printf("  当前人数：%d / %d\n", g_count, MAX_STUDENTS);
    printf("========================================\n");
}

static void print_one(const Student *s)
{
    printf("%-12s  %-10s  ", s->id, s->name);
    printf("%6.1f  %6.1f  %6.1f  ", s->score[0], s->score[1], s->score[2]);
    printf("%7.1f  %7.2f\n", s->total, s->average);
}

static void print_all(void)
{
    int i;
    if (g_count == 0) {
        printf("\n[提示] 暂无学生记录。\n");
        return;
    }
    printf("\n%-12s  %-10s  %6s  %6s  %6s  %7s  %7s\n",
           "学号", "姓名", COURSE_NAME[0], COURSE_NAME[1], COURSE_NAME[2], "总分", "平均分");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < g_count; i++) {
        print_one(&g_students[i]);
    }
}

/* ===================== SECTION: CRUD ===================== */

/* 1. 添加学生 */
static void add_student(void)
{
    Student s;
    int i;
    if (g_count >= MAX_STUDENTS) {
        printf("\n[错误] 人数已达上限 %d，无法添加。\n", MAX_STUDENTS);
        return;
    }
    memset(&s, 0, sizeof(s));
    read_line("\n请输入学号: ", s.id, sizeof(s.id));
    if (s.id[0] == '\0') {
        printf("[错误] 学号不能为空。\n");
        return;
    }
    if (find_by_id(s.id) >= 0) {
        printf("[错误] 该学号已存在，请勿重复添加。\n");
        return;
    }
    read_line("请输入姓名: ", s.name, sizeof(s.name));
    for (i = 0; i < COURSE_COUNT; i++) {
        char prompt[64];
        sprintf(prompt, "请输入%s成绩(0-100): ", COURSE_NAME[i]);
        if (!read_float(prompt, &s.score[i])) {
            printf("[错误] 成绩必须是数字。\n");
            return;
        }
        if (s.score[i] < 0.0f || s.score[i] > 100.0f) {
            printf("[错误] 成绩必须在 0 到 100 之间。\n");
            return;
        }
    }
    recalculate(&s);
    g_students[g_count++] = s;
    printf("[成功] 学生 %s 添加完成，总分 %.1f，平均分 %.2f。\n", s.name, s.total, s.average);
}

/* 2. 删除学生 */
static void delete_student(void)
{
    char id[20];
    int index, i;
    read_line("\n请输入要删除的学生学号: ", id, sizeof(id));
    index = find_by_id(id);
    if (index < 0) {
        printf("[错误] 未找到学号为 %s 的学生。\n", id);
        return;
    }
    printf("[确认] 即将删除：%s  %s\n", g_students[index].id, g_students[index].name);
    for (i = index; i < g_count - 1; i++) {
        g_students[i] = g_students[i + 1];
    }
    g_count--;
    printf("[成功] 删除完成，当前剩余 %d 人。\n", g_count);
}

/* 3. 修改记录（姓名可保持不变，三科成绩逐项更新） */
static void modify_student(void)
{
    char id[20];
    char new_name[30];
    int index, i;
    read_line("\n请输入要修改的学生学号: ", id, sizeof(id));
    index = find_by_id(id);
    if (index < 0) {
        printf("[错误] 未找到学号为 %s 的学生。\n", id);
        return;
    }
    printf("[信息] 当前记录如下：\n");
    print_one(&g_students[index]);

    read_line("请输入新姓名(直接回车保持原姓名): ", new_name, sizeof(new_name));
    if (new_name[0] != '\0') {
        strcpy(g_students[index].name, new_name);
    }

    for (i = 0; i < COURSE_COUNT; i++) {
        char prompt[64];
        float score;
        sprintf(prompt, "请输入新的%s成绩(0-100): ", COURSE_NAME[i]);
        if (!read_float(prompt, &score)) {
            printf("[错误] 成绩必须是数字，本次成绩修改已取消。\n");
            return;
        }
        if (score < 0.0f || score > 100.0f) {
            printf("[错误] 成绩必须在 0 到 100 之间，本次成绩修改已取消。\n");
            return;
        }
        g_students[index].score[i] = score;
    }
    recalculate(&g_students[index]);
    printf("[成功] 修改完成，新的平均分 %.2f。\n", g_students[index].average);
}

/* 4. 查询学生（学号精确 / 姓名模糊） */
static void search_student(void)
{
    char keyword[30];
    int i, found = 0;
    read_line("\n请输入学号或姓名关键字: ", keyword, sizeof(keyword));
    for (i = 0; i < g_count; i++) {
        if (strcmp(g_students[i].id, keyword) == 0 ||
            strstr(g_students[i].name, keyword) != NULL) {
            if (found == 0) {
                printf("\n%-12s  %-10s  %6s  %6s  %6s  %7s  %7s\n",
                       "学号", "姓名", COURSE_NAME[0], COURSE_NAME[1], COURSE_NAME[2], "总分", "平均分");
            }
            print_one(&g_students[i]);
            found++;
        }
    }
    if (found == 0) {
        printf("[提示] 没有找到匹配的学生。\n");
    } else {
        printf("[提示] 共找到 %d 条记录。\n", found);
    }
}

/* 按平均分从高到低排序的比较函数 */
static int compare_by_average(const void *a, const void *b)
{
    const Student *sa = (const Student *)a;
    const Student *sb = (const Student *)b;
    if (sa->average < sb->average) return 1;
    if (sa->average > sb->average) return -1;
    return 0;
}

/* 5. 成绩排序 */
static void sort_students(void)
{
    int choice;
    if (g_count == 0) {
        printf("\n[提示] 暂无学生记录。\n");
        return;
    }
    printf("\n请选择排序方式：\n  1. 按平均分从高到低\n  2. 按学号从小到大\n");
    if (!read_int("请选择: ", &choice)) {
        printf("[错误] 输入无效。\n");
        return;
    }
    if (choice == 1) {
        qsort(g_students, (size_t)g_count, sizeof(Student), compare_by_average);
        printf("[成功] 已按平均分从高到低排序。\n");
    } else if (choice == 2) {
        int i, j;
        for (i = 0; i < g_count - 1; i++) {
            for (j = i + 1; j < g_count; j++) {
                if (strcmp(g_students[i].id, g_students[j].id) > 0) {
                    Student tmp = g_students[i];
                    g_students[i] = g_students[j];
                    g_students[j] = tmp;
                }
            }
        }
        printf("[成功] 已按学号从小到大排序。\n");
    } else {
        printf("[错误] 无效的选择。\n");
        return;
    }
    print_all();
}

/* ===================== SECTION: STAT ===================== */

/* 6. 统计分析 */
static void show_statistics(void)
{
    int i, j, pass_count = 0, excellent_count = 0;
    float sum_average = 0.0f;
    float course_sum[COURSE_COUNT] = {0.0f};
    int best = 0, worst = 0;

    if (g_count == 0) {
        printf("\n[提示] 暂无学生记录。\n");
        return;
    }

    for (i = 0; i < g_count; i++) {
        sum_average += g_students[i].average;
        if (g_students[i].average >= g_students[best].average) best = i;
        if (g_students[i].average <= g_students[worst].average) worst = i;
        for (j = 0; j < COURSE_COUNT; j++) {
            course_sum[j] += g_students[i].score[j];
        }
        if (g_students[i].score[0] >= 60.0f &&
            g_students[i].score[1] >= 60.0f &&
            g_students[i].score[2] >= 60.0f) {
            pass_count++;
        }
        if (g_students[i].average >= 90.0f) excellent_count++;
    }

    printf("\n========== 统计分析报告 ==========\n");
    printf("学生总人数        : %d 人\n", g_count);
    printf("全体平均分的平均  : %.2f\n", sum_average / g_count);
    for (j = 0; j < COURSE_COUNT; j++) {
        printf("%s平均分        : %.2f\n", COURSE_NAME[j], course_sum[j] / g_count);
    }
    printf("最高平均分学生    : %s  %s  %.2f\n",
           g_students[best].id, g_students[best].name, g_students[best].average);
    printf("最低平均分学生    : %s  %s  %.2f\n",
           g_students[worst].id, g_students[worst].name, g_students[worst].average);
    printf("全科及格人数      : %d 人 (%.1f%%)\n", pass_count, pass_count * 100.0f / g_count);
    printf("优秀人数(均分>=90): %d 人 (%.1f%%)\n", excellent_count, excellent_count * 100.0f / g_count);
    printf("==================================\n");
}

/* ===================== SECTION: FILE ===================== */

/* 8. 保存数据到文本文件 */
static void save_students(void)
{
    FILE *fp = fopen(DATA_FILE, "w");
    int i;
    if (fp == NULL) {
        printf("\n[错误] 无法打开文件 %s 进行保存。\n", DATA_FILE);
        return;
    }
    fprintf(fp, "%d\n", g_count);
    for (i = 0; i < g_count; i++) {
        fprintf(fp, "%s %s %.1f %.1f %.1f\n",
                g_students[i].id, g_students[i].name,
                g_students[i].score[0], g_students[i].score[1], g_students[i].score[2]);
    }
    fclose(fp);
    printf("\n[成功] 已保存 %d 条记录到文件 %s。\n", g_count, DATA_FILE);
}

/* 9. 从文本文件读取数据 */
static void load_students(void)
{
    FILE *fp = fopen(DATA_FILE, "r");
    int saved_count, i;
    if (fp == NULL) {
        printf("[提示] 未找到历史数据文件 %s，将从空白数据开始。\n", DATA_FILE);
        return;
    }
    if (fscanf(fp, "%d", &saved_count) != 1 || saved_count < 0 || saved_count > MAX_STUDENTS) {
        printf("[错误] 数据文件格式不正确。\n");
        fclose(fp);
        return;
    }
    g_count = 0;
    for (i = 0; i < saved_count; i++) {
        Student *s = &g_students[g_count];
        if (fscanf(fp, "%19s %29s %f %f %f",
                   s->id, s->name, &s->score[0], &s->score[1], &s->score[2]) != 5) {
            break;
        }
        recalculate(s);
        g_count++;
    }
    fclose(fp);
    printf("[提示] 已从 %s 载入 %d 条记录。\n", DATA_FILE, g_count);
}

/* 10. 清空全部数据 */
static void clear_all(void)
{
    char answer[8];
    char prompt[96];
    if (g_count == 0) {
        printf("\n[提示] 当前没有数据。\n");
        return;
    }
    sprintf(prompt, "\n[警告] 将清空全部 %d 条记录，且不可恢复。确认请输入 y: ", g_count);
    read_line(prompt, answer, sizeof(answer));
    if (answer[0] == 'y' || answer[0] == 'Y') {
        g_count = 0;
        printf("[成功] 数据已清空。\n");
    } else {
        printf("[取消] 未做任何修改。\n");
    }
}

/* ===================== SECTION: MAIN ===================== */

int main(void)
{
    int choice = -1;

#ifdef _WIN32
    /* 让 Windows 控制台正确显示中文（GBK / 936） */
    SetConsoleOutputCP(936);
    SetConsoleCP(936);
#endif

    printf("正在启动学生成绩管理系统...\n");
    load_students();

    do {
        int ok;
        print_menu();
        ok = read_int("请输入选项(0-10): ", &choice);
        if (!ok) {
            printf("[错误] 请输入 0 到 10 的数字。\n");
            continue;
        }
        switch (choice) {
            case 1:  add_student();    break;
            case 2:  delete_student(); break;
            case 3:  modify_student(); break;
            case 4:  search_student(); break;
            case 5:  sort_students();  break;
            case 6:  show_statistics();break;
            case 7:  print_all();      break;
            case 8:  save_students();  break;
            case 9:  load_students();  break;
            case 10: clear_all();      break;
            case 0:  printf("\n感谢使用，再见！\n"); break;
            default: printf("[错误] 无效的选项，请输入 0 到 10。\n"); break;
        }
        if (choice != 0) {
            pause_screen();
        }
    } while (choice != 0);

    save_students();
    return 0;
}
