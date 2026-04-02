#include <bits/stdc++.h>

#include <stdio.h>
#include <stdlib.h> 

using namespace std;

void input(int id[], int score[], int *n) {
    // 输入并验证人数
    do {
        printf("请输入班级人数（1-30）：");
        scanf("%d", n);
        if (*n < 1 || *n > 30) {
            printf("人数超出范围（1-30），请重新输入！\n");
        }
    } while (*n < 1 || *n > 30);

    // 录入每个学生的学号和成绩（带成绩验证）
    printf("请依次输入%d名学生的学号和成绩（空格分隔）：\n", *n);
    for (int i = 0; i < *n; i++) {
        printf("第%d名学生（学号 成绩）：", i+1);
        scanf("%d %d", &id[i], &score[i]);
        // 验证成绩
        while (score[i] < 0 || score[i] > 100) {
            printf("成绩无效（0-100），请重新输入第%d名学生的学号和成绩：", i+1);
            scanf("%d %d", &id[i], &score[i]);
        }
    }
    printf("录入成功！\n");
}

void calcTotalAvg(int score[], int n, int *total, float *avg) {
    *total = 0;
    for (int i = 0; i < n; i++) {
        *total += score[i];
    }
    *avg = (float)*total / n; // 强制类型转换，避免整数除法
    printf("课程总分：%d\n", *total);
    printf("课程平均分：%.2f\n", *avg); // 保留2位小数
}

void sortByScore(int id[], int score[], int n) {
    // 冒泡排序：成绩降序，同步交换学号
    int tempId, tempScore;
    for (int i = 0; i < n-1; i++) { // 外层：排序轮次
        for (int j = 0; j < n-1-i; j++) { // 内层：每轮比较次数
            if (score[j] < score[j+1]) { // 前一个成绩小于后一个，交换
                // 交换成绩
                tempScore = score[j];
                score[j] = score[j+1];
                score[j+1] = tempScore;
                // 同步交换学号
                tempId = id[j];
                id[j] = id[j+1];
                id[j+1] = tempId;
            }
        }
    }
    // 输出排序后的名次表
    printf("按成绩降序排名表：\n");
    printf("排名\t学号\t成绩\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\n", i+1, id[i], score[i]);
    }
}
void sortById(int id[], int score[], int n) {
    // 冒泡排序：学号升序，同步交换成绩
    int tempId, tempScore;
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-1-i; j++) {
            if (id[j] > id[j+1]) { // 前一个学号大于后一个，交换
                // 交换学号
                tempId = id[j];
                id[j] = id[j+1];
                id[j+1] = tempId;
                // 同步交换成绩
                tempScore = score[j];
                score[j] = score[j+1];
                score[j+1] = tempScore;
            }
        }
    }
    // 输出排序后的成绩表
    printf("按学号升序成绩表：\n");
    printf("学号\t成绩\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\n", id[i], score[i]);
    }
}
int searchById(int id[], int score[], int n, int targetId, int *rank) {
    // 先按成绩降序排序（确保排名正确）
    sortByScore(id, score, n);
    // 线性查找目标学号
    for (int i = 0; i < n; i++) {
        if (id[i] == targetId) {
            *rank = i + 1; // 排名从1开始
            return score[i]; // 返回对应成绩
        }
    }
    return -1; // 未找到，返回-1（标记无效）
} 
void countGrade(int score[], int n, int count[], float rate[]) {
    // 初始化计数数组（避免残留值）
    for (int i = 0; i < 5; i++) {
        count[i] = 0;
    }
    // 统计各分数段人数
    for (int i = 0; i < n; i++) {
        if (score[i] >= 90 && score[i] <= 100) {
            count[0]++;
        } else if (score[i] >= 80 && score[i] <= 89) {
            count[1]++;
        } else if (score[i] >= 70 && score[i] <= 79) {
            count[2]++;
        } else if (score[i] >= 60 && score[i] <= 69) {
            count[3]++;
        } else {
            count[4]++;
        }
    }
    // 计算各分数段百分比
    for (int i = 0; i < 5; i++) {
        rate[i] = (float)count[i] / n * 100;
    }
    // 输出统计结果
    printf("分数段统计结果：\n"); 
    printf("等级\t分数范围\t人数\t占比（%%）\n");
    printf("优秀\t90~100\t\t%d\t%.2f\n", count[0], rate[0]);
    printf("良好\t80~89\t\t%d\t%.2f\n", count[1], rate[1]);
    printf("中等\t70~79\t\t%d\t%.2f\n", count[2], rate[2]);
    printf("及格\t60~69\t\t%d\t%.2f\n", count[3], rate[3]);
    printf("不及格\t0~59\t\t%d\t%.2f\n", count[4], rate[4]);
}

void cheak(int id[],int score[]){
    printf("请输入学号：");
    int now_id;
    scanf("%d", &now_id);
    printf("成绩是：");
    printf("%d", score[now_id]);
}

int main() {
    int id[30], score[30], n = 0;
    int choice, targetId, targetScore, targetRank;
    int total, count[5] = {0};
    float avg, rate[5];

    do {
        // 清屏（可选，使界面更清晰）
        system("cls");
        // 打印菜单
        printf("================ 学生成绩管理系统V1.0 ================\n");
        printf("1. 录入学号和成绩\n");
        printf("2. 计算总分和平均分\n");
        printf("3. 按成绩降序排出名次表\n");
        printf("4. 按学号升序排出成绩表\n");
        printf("5. 按学号查询排名及成绩\n");
        printf("6. 统计分数段人数及百分比\n");
        printf("0. 退出系统\n");
        printf("======================================================\n");
        printf("请输入您的选择（0-6）：");
        scanf("%d", &choice);

        // 选择分支（后续补充每个case的逻辑）
        switch(choice) {
            case 1: input(id, score, &n); break;
            case 2: calcTotalAvg(score, n, &total, &avg); break;
            case 3: sortByScore(id, score, n); break;
            case 4: sortById(id, score, n); break;
            case 5:cheak(id,score);
                break;
            case 6:
                countGrade(score, n, count, rate);
                break;
            case 0: printf("退出系统成功！\n"); break;
            default: printf("输入错误，请重新选择（0-6）！\n");
        }

        // 每次操作后暂停，便于查看结果（按任意键继续）
        if (choice != 0) {
            printf("\n按任意键继续...");
            getchar(); // 吸收scanf残留的换行符
            getchar(); // 等待用户按键
        }
    } while (choice != 0);

    return 0;
}