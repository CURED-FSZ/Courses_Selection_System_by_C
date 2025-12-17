//
// Created by f1779 on 2025/12/15.
//

#include "menus.h"

#include <stdio.h>
#include <cmd.h>
#include <based.h>

void print_title() {
    printf("%s\n", DIVIDER);
    print_centered("选课终端", WIDTH, GREEN | INTENSITY, DEFAULT);
    printf("%s\n", DIVIDER);
}

void print_menu(const char* menu_name) {
    printf("%s\n", DIVIDER);
    set_color(BLUE | INTENSITY, DEFAULT);
    puts(menu_name);
    reset_color();
    printf("%s\n", DIVIDER);
}

// 管理员操作菜单
void print_admin_operate() {
    print_centered("1. 课程操作      2. 学生操作", WIDTH, DEFAULT, BLUE | INTENSITY);
    print_centered("3. 修改密码      4. 退出程序", WIDTH, DEFAULT, BLUE | INTENSITY);
    printf("%s\n", DIVIDER);
}

void print_course_operation() {
    print_centered("1. 列出课程      2. 添加课程", WIDTH, DEFAULT, BLUE | INTENSITY);
    print_centered("3. 删除课程      4. 返回主页", WIDTH, DEFAULT, BLUE | INTENSITY);
    printf("%s\n", DIVIDER);
}

void print_student_operation() {

    print_centered("1. 列出学生      2. 添加学生", WIDTH, DEFAULT, BLUE | INTENSITY);
    print_centered("3. 删除学生      4. 返回主页", WIDTH, DEFAULT, BLUE | INTENSITY);
    printf("%s\n", DIVIDER);
}

// 学生操作
void print_student_operate() {
    print_centered("1. 课程操作      2. 修改密码", WIDTH, DEFAULT, BLUE | INTENSITY);
    print_centered("3. 退出程序                ", WIDTH, DEFAULT, BLUE | INTENSITY);
    printf("%s\n", DIVIDER);
}

void print_course_selection_operate() {
    print_centered("1. 列出课程      2. 选择课程", WIDTH, DEFAULT, BLUE | INTENSITY);
    print_centered("3. 退选课程      4. 返回主页", WIDTH, DEFAULT, BLUE | INTENSITY);
    printf("%s\n", DIVIDER);
}