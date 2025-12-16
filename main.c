#include <stdio.h>

#include <based.h> // 基础数据结构
#include <cmd.h> // 控制台操作
#include <log.h> // 日志操作
#include <stdlib.h>
#include <string.h>
#include <menus.h> // 菜单显示
#include <files.h> // 文件操作

#include "pages/admin.h"
#include "pages/login.h" // 登录页面

Admin admin; // 管理员账号
List students; // 学生列表
List courses; // 课程列表
List interrelated; // 选课关系列表
Student current_login_student; // 当前登录学生

/**
 * @brief 初始化程序
 */
void init() {
    set_UTF8(); // 设置UTF-8编码
    init_log(); // 初始化日志系统
    admin = (Admin){"9527", "9527"}; // 默认管理员账号
    students = create_student_list(); // 创建学生列表
    courses = create_course_list(); // 创建课程列表
    interrelated = create_interrelated_list(); // 创建选课关系列表
    init_file(&admin, &students, &courses, &interrelated); // 初始化文件
    clean(); // 清屏
}

/**
 * @brief 退出程序
 */
void shutdown() {
    logger(INFO, "关闭程序", 0);
    write_file(&admin, &students, &courses, &interrelated); // 写入文件
    clear_list(&students); // 清空学生列表
    clear_list(&courses); // 清空课程列表
    clear_list(&interrelated); // 清空选课关系列表
    close_log(); // 关闭日志系统
}

int main(void) {
    init();
    const int is_login = login(&admin, &students, &current_login_student);
    if (!is_login) {
        shutdown();
        return 0;
    }
    if (is_login == 1) {
        // 管理员登录
        while (1) {
            clean();
            print_title();
            print_menu("管理员菜单");
            print_admin_operate();
            // 菜单选择
            char choice;
            if (get_operation_safety(&choice))
                continue;
            if (choice == '1') {
                // 课程操作
                admin_course_operate(&courses, &students, &interrelated);
            }
            else if (choice == '2') {
                // 学生操作
                admin_student_operate(&students, &courses, &interrelated);
            }
            else if (choice == '3') {
                // 设置操作
                change_admin_password(&admin);
            }
            else if (choice == '4') {
                break;
            }
            else {
                set_color(YELLOW, DEFAULT);
                puts("输入错误，请重新输入\n");
                reset_color();
            }
        }

    }
    else {
        // 学生登录
        while (1) {
            clean();
            print_title();
            print_menu("学生菜单");
            print_student_operate();
            char choice;
            if (get_operation_safety(&choice)) {
                continue;
            }
            // 菜单选择
            if (choice == '1') {
                // 选课
                clean();
                print_title();
                print_menu("学生菜单");
                print_course_selection_operate();
            }
            else if (choice == '2') {
                // 退课
                clean();
                print_title();
                print_menu("课程菜单");
                print_course_operation();
            }
            else if (choice == '3') {
                // 设置操作
                clean();
                print_title();
                print_menu("设置菜单");
                print_admin_setting_operation();
            }
            else if (choice == '4') {
                break;
            }
            else {
                set_color(YELLOW, DEFAULT);
                puts("输入错误，请重新输入\n");
            }
        }
    }
    shutdown();
    return 0;
}
