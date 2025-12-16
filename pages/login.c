//
// Created by f1779 on 2025/12/15.
//

#include "login.h"

#include <stdio.h>
#include <string.h>

#include <cmd.h>
#include <log.h>
#include <menus.h>

/**
 * @brief 密码错误
 * @param attempts 尝试次数
 */
static void passwordError(const int attempts) {
    set_color(RED, DEFAULT);
    printf("密码错误，请重新尝试(剩余次数%d)\n", 3 - attempts);
    reset_color();
    logger(INFO, "密码错误", 0);
}

/**
 * @brief 处理登录
 * @return 登录失败返回0，管理员登录成功返回1，学生登录成功返回2
 */
int login(const Admin* admin, const List* students, Student* current_login_student) {
    logger(INFO, "登录...", 0);
    int attempts = 0;
    while (attempts < 3) {
        clean();
        print_title();
        char id[15];
        char password[11];
        print_menu("登录菜单");

        printf("请输入学工号(10位以内)：");
        if (get_input_safety(id, 11))
            continue;
        printf("请输入密码(10位以内)：");
        if (get_input_safety(password, 11))
            continue;

        if (strcmp(id, admin->id) == 0) {
            if (strcmp(password, admin->password) == 0) {
                logger(INFO, "管理员登录成功", 0);
                return 1;
            }
            passwordError(attempts);
        }
        else if (is_student_id(id, students, current_login_student)) {
            if (strcmp(password, current_login_student->password) == 0) {
                char a[STU_NAME + 25];
                sprintf(a, "学生[%s]登录成功", current_login_student->name);
                logger(INFO, a, 0);
                return 2;
            }
            passwordError(attempts);
        }
        else {
            set_color(RED, DEFAULT);
            printf("账号错误，请重新尝试(剩余次数%d)\n", 3 - attempts);
            reset_color();
            logger(INFO, "账号错误", 0);
        }
        attempts++;
        getchar();
    }
    set_color(RED, DEFAULT);
    puts("剩余次数已用尽，请重新启动程序");
    reset_color();
    logger(INFO, "登录失败", 0);
    getchar();
    return 0;
}