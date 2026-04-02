#include "task_simulator.h"
#include <bits/stdc++.h>

using namespace std;

struct Task_Sates{
    task_info info;
    long long last_cheakpoint_time;
    int assgined_pid;
    bool finshed;
    double get_task_source(int current_time) const{
        if(finshed)return -1e18;
        double base_source = (double)info.significance / (double)info.per_checkpoint_time;
        //significane is the importance of the task
        if(assgined_pid != -1){
            int time_past = current_time - last_cheakpoint_time;
            double progress = (double)time_past / info.per_checkpoint_time;

            if(progress > 0.8){
                base_source *= 1000.0;
            }
            base_source += progress;
        }
        return base_source;
    }
};

int N, K, M;
int current_free_gpu;
int current_free_mem;

map<int, Task_Sates> tasks;
vector<int> pid_to_task;

inline bool try_Schedule(int task_id,int pid,int now_time){
    Task_Sates &t = tasks[task_id];
    int ava_gpu = current_free_gpu;
    int ava_mem = current_free_mem;
    int old_tid =   
}

void Init(int process_cnt, int gpu_cnt, int memory_sum) {
    N = process_cnt;
    K = gpu_cnt;
    M = memory_sum;
    current_free_gpu = K;
    current_free_mem = M;
    pid_to_task.assign(N, 0);
}
void Event(int now_time, const event_info& event) {
    // todo
}