//
// Created by f1779 on 2025/12/16.
//

#ifndef COURSESSELECTIONSYSTEM_STUDENT_H
#define COURSESSELECTIONSYSTEM_STUDENT_H
#include <based.h>

/**
 * @brief 学生进行课程操作
 * @param current 当前学生
 * @param students 学生链表
 * @param courses 课程链表
 * @param interrelated 课程-学生关系链表
 */
void student_course_operate(Student* current, List* students, List* courses, List* interrelated);

/**
 * @brief 修改学生密码
 * @param current_login_student 当前登录学生
 * @param students 学生链表
 */
void change_student_password(Student* current_login_student, const List* students);

#endif //COURSESSELECTIONSYSTEM_STUDENT_H