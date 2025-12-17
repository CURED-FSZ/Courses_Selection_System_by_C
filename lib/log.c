//
// Created by 冯帅真 on 2025/11/22.
//
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#include "log.h"

#include "cmd.h"

FILE * logFile;

static char* getTime(int level);

void init_log() {
    char* name = getTime(0);
    strcat(name,".log");
    logFile = fopen(name, "a");
    if (logFile != NULL) {
        free(name);
    }
    logger(INFO, "日志初始化完成", 0);
}

void close_log() {
    if (logFile != NULL) {
        fclose(logFile);
    }
}

void logger(const int level, const char* message, const int print) {
    const char* levelStr;
    if (level == INFO) {
        levelStr = "INFO";
    }
    else if (level == WARN) {
        levelStr = "WARN";
        set_color(YELLOW, DEFAULT);
    }
    else {
        levelStr = "ERROR";
        set_color(RED, DEFAULT);
    }

    if (logFile != NULL) {
        char * timeStr = getTime(1);

        fprintf(logFile, "[%s] [%s] %s\n", timeStr, levelStr, message);

        if (print) {
            printf("[%s] [%s] %s\n", timeStr, levelStr, message);
            getchar();
        }
        free(timeStr);
    }
    else {
        printf("Not exist.");
    }
    reset_color();
}

static char* getTime(const int level) {
    const time_t now = time(NULL);
    const struct tm* t = localtime(&now);
    if (level == 0) {
        char* timeStr = malloc(16);
        strftime(timeStr, 16, "%Y-%m-%d", t);
        return timeStr;
    }
    char* timeStr = malloc(9);
    strftime(timeStr, 9, "%H:%M:%S", t);
    return timeStr;
}