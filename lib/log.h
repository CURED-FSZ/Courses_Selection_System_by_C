//
// Created by 冯帅真 on 2025/11/22.
//
#ifndef C_LOG_H
#define C_LOG_H

#define INFO 0
#define WARN 1
#define ERROR 2

// 打印日志
void logger(int level, const char* message, int print);

void init_log();

void close_log();

#endif //C_LOG_H