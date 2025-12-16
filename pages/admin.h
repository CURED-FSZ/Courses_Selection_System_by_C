
//
// Created by f1779 on 2025/12/16.
//

#ifndef COURSESSELECTIONSYSTEM_ADMIN_H
#define COURSESSELECTIONSYSTEM_ADMIN_H
#include <based.h>

/**
 * @brief 管理员进行课程操作
 * @param courses 课程链表
 * @param students 学生链表
 * @param interrelated 课程-学生关系链表
 */
void admin_course_operate(List* courses, List* students, List* interrelated);

/**
 * @brief 管理员进行学生操作
 * @param students 学生链表
 * @param courses 课程链表
 * @param interrelated 课程-学生关系链表
 */
void admin_student_operate(List* students, List* courses, List* interrelated);

/**
 * @brief 管理员进行设置操作
 * @param admin 管理员
 */
void change_admin_password(Admin* admin);

#endif //COURSESSELECTIONSYSTEM_ADMIN_H