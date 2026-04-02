#ifndef TASK_SIMULATOR_H
#define TASK_SIMULATOR_H

#include <functional>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

struct task_info {
    int task_id;
    int gpu_demand;
    int memory_demand;
    int per_checkpoint_time;  // t_i
    int significance;         // W_i
};

struct event_info {
    int event_type;  // 1: checkpoint, 2: finish, 3: arrival, 4: scheduled
    int process_id;  // for type 1,2
    int task_id;     // for type 1,2
    task_info task;  // for type 3
};

// 选手需实现
void Init(int process_cnt, int gpu_cnt, int memory_sum);
void Event(int now_time, const event_info& event);

// 选手可调用（由 grader 实现）
void Schedule(int task_id, int process_id);
void Appoint(int appoint_time);

#endif  // TASK_SIMULATOR_H
